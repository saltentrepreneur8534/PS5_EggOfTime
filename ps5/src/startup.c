#include <SDL3/SDL_stdinc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "platform.h"

void ps5_crashlog_install(void);

static void set_env_both(const char *name, const char *value, int overwrite) {
    setenv(name, value, overwrite);
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), name, value, overwrite != 0);
}

static void load_env_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) return;
    char line[512];
    while (fgets(line, sizeof line, file)) {
        line[strcspn(line, "\r\n")] = 0;
        char *eq = strchr(line, '=');
        if (line[0] == '#' || !eq || eq == line) continue;
        *eq = 0;
        set_env_both(line, eq + 1, 1);
        say("env.txt: %s=%s", line, eq + 1);
    }
    fclose(file);
}

__attribute__((constructor)) static void ps5_startup(void) {
    platform_init(PS5_TITLE_NAME);
    mkdir("/data/eggoftime", 0777);
    mkdir("/data/eggoftime/rom", 0777);
    mkdir("/data/eggoftime/saves", 0777);
    mkdir("/data/eggoftime/mods", 0777);
    mkdir("/data/eggoftime/mods/lights", 0777);
    mkdir("/data/eggoftime/steam", 0777);
    ps5_crashlog_install();

    load_env_file("/app0/env.txt");
    load_env_file("/data/eggoftime/env.txt");
}
