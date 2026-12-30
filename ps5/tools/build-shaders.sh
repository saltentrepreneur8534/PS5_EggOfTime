#!/usr/bin/env bash
# Compiles ps5/shaders into ps5/src/ps5_hd2d_spv.h (developer only; the Builder Kits ship the result).
# Needs glslc, spirv-opt and spirv-val.
set -euo pipefail
ps5=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for s in hd2d_vert.vert:vert hd2d_extract.frag:extract hd2d_kawase.frag:kawase hd2d_composite.frag:composite; do
    glslc --target-env=vulkan1.0 -O "$ps5/shaders/${s%%:*}" -o "$tmp/raw.spv"
    spirv-opt --target-env=vulkan1.0 -O "$tmp/raw.spv" -o "$tmp/${s##*:}.spv"
    spirv-val --target-env vulkan1.0 "$tmp/${s##*:}.spv"
done
python3 - "$tmp" "$ps5/src/ps5_hd2d_spv.h" <<'PY'
import struct, sys
tmp, out = sys.argv[1:]
text = ('/* Auto-generated precompiled SPIR-V for PS5_EggOfTime HD-2D Lite (tools/build-shaders.sh). */\n'
        '#pragma once\n#include <stdint.h>\n')
for name in ("vert", "extract", "kawase", "composite"):
    data = open(f"{tmp}/{name}.spv", "rb").read()
    words = struct.unpack(f"<{len(data) // 4}I", data)
    text += f"\nstatic const uint32_t hd2d_{name}_spv[{len(words)}] = {{\n"
    for i in range(0, len(words), 8):
        text += "    " + " ".join(f"0x{w:08x}u," for w in words[i:i + 8]) + "\n"
    text += "};\n"
open(out, "w", newline="\n").write(text)
PY
