#!/usr/bin/env python3
"""Keep this PC's folders and user names out of the Builder Kits.

  kit-paths.py scrub STAGE   blank the build paths in the staged RADV archive, neutral PROVENANCE.txt
  kit-paths.py check STAGE   exit 1 and name every file that still holds a local path or user name

Our own objects are compiled with -ffile-prefix-map and need no scrubbing. RADV's archive is the
prebuilt one of PS5_Vulkan, and its paths stand in debug sections only. They are overwritten with
a neutral path of the same length, so no offset, no code and no loaded data changes.

SPDX-License-Identifier: GPL-3.0-or-later
"""
import getpass
import hashlib
import io
import os
import re
import struct
import sys
import zipfile
import zlib
from pathlib import Path

RADV = Path("toolchain/vulkan/.deps/native/radv-release")
WORKSPACE = Path(__file__).resolve().parents[3]
HOMES = sorted({str(Path.home()), str(Path.home().resolve())}, key=len, reverse=True)
# Home folders of the public build machines that made the third-party tools (dsd, llvm-mingw)
PUBLIC = {"runner", "runneradmin"}
# PuTTY's author, in the plink.exe that the payload SDK brings along
PUBLIC_IN = {"toolchain/sdk/win/plink.exe": {"simon"}}


def scrub(stage):
    archive = stage / RADV / "lib/libvulkan_radeon.ps5.a"
    provenance = stage / RADV / "PROVENANCE.txt"
    data = archive.read_bytes()
    before = hashlib.sha256(data).hexdigest()
    text = provenance.read_text(encoding="utf-8")
    if f"archive sha256: {before}" not in text:
        sys.exit("kit-paths.py: the RADV archive is not the one PROVENANCE.txt describes")
    count = 0
    for home in HOMES:
        old = home.encode()
        new = b"/build".ljust(len(old), b"/")
        if len(new) != len(old):
            sys.exit(f"kit-paths.py: {home} is too short to overwrite in place")
        count += data.count(old)
        data = data.replace(old, new)
    archive.write_bytes(data)
    after = hashlib.sha256(data).hexdigest()
    text = re.sub(r"^fork: .*$", "fork: https://github.com/mihawk-99/PS5_Mesa", text, flags=re.M)
    text = text.replace(f"archive sha256: {before}",
                        f"archive sha256: {after}\n"
                        f"archive sha256 as built, before the paths in its debug information were blanked: {before}")
    provenance.write_text(text, encoding="utf-8", newline="\n")
    print(f"RADV archive: {count} build paths blanked")


def forbidden():
    """(literals in lower case, one pattern for any home folder), each for ASCII and UTF-16 text."""
    names = {str(WORKSPACE), *HOMES, *filter(None, (os.environ.get("USER"), os.environ.get("LOGNAME"))), getpass.getuser()}
    words = {n.lower() for n in names if len(n) > 4 and n not in PUBLIC and n not in ("/root",)}
    literals = [w.encode(e) for w in sorted(words) for e in ("utf-8", "utf-16-le")]
    ascii_home = rb"(?:/home/|/Users/|[A-Za-z]:[\\/]{1,2}Users[\\/]{1,2})([A-Za-z0-9][A-Za-z0-9._-]*)"
    wide_home = (rb"(?:/\x00h\x00o\x00m\x00e\x00/\x00|[\\/]\x00U\x00s\x00e\x00r\x00s\x00(?:[\\/]\x00){1,2})"
                 rb"((?:[A-Za-z0-9._-]\x00)+)")
    return literals, [re.compile(ascii_home), re.compile(wide_home)]


def unpacked(name, data):
    """The bytes themselves, then whatever is packed inside: zip members and compressed debug sections."""
    yield name, data
    if data[:4] == b"PK\x03\x04":
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            for info in z.infolist():
                yield from unpacked(f"{name}:{info.filename}", z.read(info))
    elif data[:8] == b"!<arch>\n":
        at = 8
        while at + 60 <= len(data):
            size = int(data[at + 48:at + 58])
            yield from compressed_sections(f"{name}@{at}", data[at + 60:at + 60 + size])
            at += 60 + size + (size & 1)
    else:
        yield from compressed_sections(name, data)


def compressed_sections(name, data):
    if data[:6] != b"\x7fELF\x02\x01" or len(data) < 64:
        return
    table = struct.unpack_from("<Q", data, 40)[0]
    entry, count = struct.unpack_from("<HH", data, 58)
    if not table:
        return
    if not count:
        count = struct.unpack_from("<Q", data, table + 32)[0]
    for i in range(count):
        kind, flags, _, offset, size = struct.unpack_from("<IQQQQ", data, table + i * entry + 4)
        if kind != 8 and flags & 0x800:
            if struct.unpack_from("<I", data, offset)[0] != 1:
                raise ValueError(f"{name}: a compressed section this check cannot read")
            yield f"{name} section {i}", zlib.decompress(data[offset + 24:offset + size])


def check(stage):
    literals, patterns = forbidden()
    bad = []
    files = 0
    for path in sorted(stage.rglob("*")):
        rel = path.relative_to(stage).as_posix()
        parts = [(rel + " (its name)", rel.encode())]
        if path.is_symlink():
            parts.append((rel + " (link)", os.readlink(path).encode()))
        if path.is_file():  # a link too: the ZIP stores what it points to
            files += 1
            parts.extend(unpacked(rel, path.read_bytes()))
        for name, data in parts:
            lower = data.lower()
            hits = {w.replace(b"\0", b"").decode() for w in literals if w in lower}
            for pattern in patterns:
                for m in pattern.finditer(data):
                    if m[1].replace(b"\0", b"").decode() not in PUBLIC | PUBLIC_IN.get(rel, set()):
                        hits.add(m[0].replace(b"\0", b"").decode())
            if hits:
                bad.append(f"  {name}: {', '.join(sorted(hits)[:4])}")
    if bad:
        print(f"ABORT: {len(bad)} places in the staged kit still name this PC's folders or user:", file=sys.stderr)
        print("\n".join(bad[:60]), file=sys.stderr)
        sys.exit(1)
    if not files:
        sys.exit(f"kit-paths.py: no files in {stage}")
    print(f"Path check passed: no local path or user name in {files} files.")


if __name__ == "__main__":
    if len(sys.argv) != 3 or sys.argv[1] not in ("scrub", "check") or not Path(sys.argv[2]).is_dir():
        sys.exit(__doc__)
    {"scrub": scrub, "check": check}[sys.argv[1]](Path(sys.argv[2]))
