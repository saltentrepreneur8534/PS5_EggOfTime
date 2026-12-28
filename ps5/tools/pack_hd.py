#!/usr/bin/env python3
"""Pack Chrono Trigger DS HD PNG mod trees into a 4 KiB-aligned binary hd_pack.bin.

Replicates runtime/gfx_mod.c's exact FNV-1a native-tile key hashing, layout
resolution (sheets/, frames/, screens/), and lexicographical last-writer-wins
precedence, producing a single SHA-256-verified hd_pack.bin streamed through
PS5_EggOfTime's 128 MiB Clock-LRU cache.

Usage:
  python3 ps5/tools/pack_hd.py --rom CT.nds --src ./graphics --out ./hd_pack.bin
  python3 ps5/tools/pack_hd.py --stamp-sha256 ./hd_pack.bin
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
import struct
import sys
import time
import zlib

BUTTON_ART_TILES = 0x300000
MAGICS = (b"RGCN", b"RECN", b"RLCN", b"NCG\0", b"NCL\0", b"NSC\0")
OBJ_W = ((8, 16, 32, 64), (16, 32, 32, 64), (8, 8, 16, 32))
OBJ_H = ((8, 16, 32, 64), (8, 8, 16, 32), (16, 32, 32, 64))


def le16(b, o=0): return b[o] | (b[o + 1] << 8)
def le32(b, o=0): return b[o] | (b[o + 1] << 8) | (b[o + 2] << 16) | (b[o + 3] << 24)


def tile_hash(tbytes, bpp8):
    h = (1469598103934665603 ^ bpp8) & 0xFFFFFFFFFFFFFFFF
    for b in tbytes[:64 if bpp8 else 32]:
        h = ((h ^ b) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h


def lz10(src):
    if len(src) < 4 or src[0] != 0x10:
        return None
    size = src[1] | (src[2] << 8) | (src[3] << 16)
    if not size or size > 16 * 1024 * 1024:
        return None
    out = bytearray(size)
    o, i, n = 0, 4, len(src)
    while o < size:
        if i >= n:
            return None
        fl = src[i]; i += 1
        for _ in range(8):
            if o >= size:
                break
            if fl & 0x80:
                if i + 1 >= n:
                    return None
                ln = (src[i] >> 4) + 3
                disp = (((src[i] & 15) << 8) | src[i + 1]) + 1
                i += 2
                if disp > o:
                    return None
                for _ in range(ln):
                    if o >= size:
                        break
                    out[o] = out[o - disp]; o += 1
            else:
                if i >= n:
                    return None
                out[o] = src[i]; o += 1; i += 1
            fl = (fl << 1) & 0xFF
    return bytes(out)


def is_known(d):
    return len(d) >= 16 and (d[:4] in MAGICS or d[:8] == b"\0\0\0\0FONT")


class NitroFS:
    def __init__(self, path):
        with open(path, "rb") as f:
            self.rom = f.read()
        fnt, fnt_sz = le32(self.rom, 0x40), le32(self.rom, 0x44)
        fat = le32(self.rom, 0x48)
        self.files = {}
        self._walk(fnt, fnt_sz, fat, 0xF000, "", 0)
        self.ci = {k.lower(): k for k in self.files}

    def _walk(self, fnt, fnt_sz, fat, d, prefix, depth):
        entry = fnt + (d & 0xFFF) * 8
        if depth > 16 or entry + 8 > fnt + fnt_sz:
            return
        p = fnt + le32(self.rom, entry)
        fid = le16(self.rom, entry + 4)
        while p < fnt + fnt_sz and self.rom[p]:
            ln, is_dir = self.rom[p] & 0x7F, self.rom[p] & 0x80
            name = self.rom[p + 1 : p + 1 + ln].decode("latin1")
            p += 1 + ln
            if is_dir:
                child = le16(self.rom, p); p += 2
                self._walk(fnt, fnt_sz, fat, child, prefix + name + "/", depth + 1)
            else:
                st, en = le32(self.rom, fat + fid * 8), le32(self.rom, fat + fid * 8 + 4)
                if st <= en <= len(self.rom):
                    self.files[prefix + name] = (st, en - st)
                fid += 1

    def resolve(self, path):
        return self.ci.get(path.lower())

    def raw(self, path):
        real = self.resolve(path)
        if not real:
            return None
        st, sz = self.files[real]
        return self.rom[st : st + sz]

    def open_gfx(self, path):
        d = self.raw(path)
        if not d:
            return None
        for _ in range(3):
            if is_known(d):
                return d
            u = lz10(d)
            if not u:
                break
            d = u
        return d if is_known(d) else None

    def read_palette(self, path):
        d = self.raw(path)
        if not d:
            return None
        for _ in range(2):
            if len(d) >= 8 and d[:4] in (b"RLCN", b"NCL\0"):
                break
            u = lz10(d)
            if not u:
                break
            d = u
        if len(d) >= 0x28 and d[:4] == b"RLCN" and d[0x10:0x14] == b"TTLP":
            sz, off = le32(d, 0x20), 0x18 + le32(d, 0x24)
            if off > len(d) or sz > len(d) - off:
                return None
            cnt = sz // 2
        elif len(d) >= 8 and d[:4] == b"NCL\0":
            off, cnt = 8, min(le32(d, 4), (len(d) - 8) // 2)
        elif path.lower().endswith(".bin") and 32 <= len(d) <= 1024 and (len(d) % 2 == 0):
            off, cnt = 0, len(d) // 2
        else:
            return None
        pal = [(0, 0, 0)] * 256
        for i in range(min(cnt, 256)):
            c = le16(d, off + i * 2)
            r, g, b = c & 31, (c >> 5) & 31, (c >> 10) & 31
            pal[i] = ((r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2))
        return pal

    def palette_for(self, path):
        low = path.lower()
        for suf in (".ncgr", "_ncg.bin", "_nsc.bin"):
            if low.endswith(suf):
                base = path[:-len(suf)]
                for ext in (".NCLR", "_ncl.bin", ".bin"):
                    p = self.read_palette(base + ext)
                    if p:
                        return p
                if base.lower().startswith("chara/chara_"):
                    p = self.read_palette("Chara/ObjPlt_" + base[12:] + ".NCLR")
                    if p:
                        return p
                if base.lower().startswith("worldmap/worldbg_"):
                    suf_id = base[17:]
                    for cand in (f"WorldMap/WorldBgPlt_{suf_id}_ncl.bin", f"WorldMap/WorldBgPlt_{suf_id}.bin"):
                        p = self.read_palette(cand)
                        if p:
                            return p
                if base.lower().startswith("worldmap/worldobj_"):
                    p = self.read_palette("WorldMap/WorldObjPlt_" + base[18:] + ".NCLR")
                    if p:
                        return p
                break
        ddir = path.rsplit("/", 1)[0] + "/" if "/" in path else ""
        cands = [
            q for q in self.files
            if q.lower().startswith(ddir.lower())
            and "/" not in q[len(ddir):]
            and (q.lower().endswith(".nclr") or q.lower().endswith("_ncl.bin"))
        ]
        if len(cands) == 1:
            return self.read_palette(cands[0])
        return [(0, 0, 0)] * 256


def read_tiles(d):
    if not d:
        return None
    if d[:4] == b"RGCN" and len(d) >= 0x30 and d[0x10:0x14] == b"RAHC":
        sz, off = le32(d, 0x28), 0x18 + le32(d, 0x2C)
        if off > len(d) or sz > len(d) - off:
            return None
        return d[off : off + sz], (le32(d, 0x1C) == 4)
    if d[:4] == b"NCG\0":
        cnt = le16(d, 4)
        bpp8 = bool(d[6] & 1) and cnt * 64 <= len(d) - 8
        sz = min(cnt * (64 if bpp8 else 32), len(d) - 8)
        return d[8 : 8 + sz], bpp8
    return None


def tile_px(tdata, off, bpp8, x, y):
    if bpp8:
        return tdata[off + y * 8 + x] if off + 64 <= len(tdata) else 0
    if off + 32 > len(tdata):
        return 0
    v = tdata[off + y * 4 + (x >> 1)]
    return (v >> 4) if (x & 1) else (v & 15)


def sheet_layout(tdata, bpp8):
    tb = 64 if bpp8 else 32
    cnt = len(tdata) // tb
    if not cnt:
        return None
    cols = min(cnt, 16)
    rows = (cnt + cols - 1) // cols
    places = [(i * tb, (i % cols) * 8, (i // cols) * 8, bpp8, False, False, 0) for i in range(cnt)]
    return cols * 8, rows * 8, places, True


def cell_layout(d, cell_idx):
    if not d or d[:4] != b"RECN" or len(d) < 0x24 or d[0x10:0x14] != b"KBEC":
        return None
    cells = le16(d, 0x18)
    if cell_idx >= cells:
        return None
    entry = 16 if le16(d, 0x1A) == 1 else 8
    table = 0x18 + le32(d, 0x1C)
    mapping = le32(d, 0x20)
    if table + cells * entry > len(d):
        return None
    eo = table + cell_idx * entry
    n, at = le16(d, eo), table + cells * entry + le32(d, eo + 4)
    if not n or at > len(d) or n > (len(d) - at) // 6:
        return None
    objs = []
    x0, y0, x1, y1 = 10**9, 10**9, -10**9, -10**9
    for k in range(n):
        o = at + k * 6
        a0, a1, a2 = le16(d, o), le16(d, o + 2), le16(d, o + 4)
        shape, size = a0 >> 14, a1 >> 14
        if shape == 3:
            continue
        affine = bool(a0 & 0x100)
        dbl = affine and bool(a0 & 0x200)
        ox = (a1 & 0x1FF) - (512 if (a1 & 0x100) else 0)
        oy = (a0 & 0xFF) - (256 if (a0 & 0x80) else 0)
        ow, oh = OBJ_W[shape][size], OBJ_H[shape][size]
        bw, bh = ow << (1 if dbl else 0), oh << (1 if dbl else 0)
        bpp8 = bool(a0 & 0x2000)
        hf, vf = (not affine) and bool(a1 & 0x1000), (not affine) and bool(a1 & 0x2000)
        objs.append((ox, oy, ow, oh, bw, bh, bpp8, hf, vf, a2 & 0x3FF, a2 >> 12))
        x0, y0, x1, y1 = min(x0, ox), min(y0, oy), max(x1, ox + bw), max(y1, oy + bh)
    if not objs or x0 >= x1 or x1 - x0 > 512 or y1 - y0 > 512:
        return None
    places = []
    for ox, oy, ow, oh, bw, bh, bpp8, hf, vf, tile, row in reversed(objs):
        tb = 64 if bpp8 else 32
        cols = ow // 8
        for ty in range(oh // 8):
            for tx in range(cols):
                off = ((tile << mapping) * 32 + (ty * cols + tx) * tb) if mapping < 4 else ((tile + ty * 32 + tx * (tb // 32)) * 32)
                sx = (ow - 8 - tx * 8) if hf else (tx * 8)
                sy = (oh - 8 - ty * 8) if vf else (ty * 8)
                places.append((off, ox - x0 + (bw - ow) // 2 + sx, oy - y0 + (bh - oh) // 2 + sy, bpp8, hf, vf, row))
    return x1 - x0, y1 - y0, places, False


def screen_layout(d, bpp8):
    if not d or d[:4] != b"NSC\0":
        return None
    w, h = d[8], d[9]
    entry = 1 if (d[6] & 1) else 2
    if not w or not h or w * h * entry > len(d) - 12:
        return None
    tb = 64 if bpp8 else 32
    places = []
    for i in range(w * h):
        v = le16(d, 12 + i * 2) if entry == 2 else d[12 + i]
        tile = (v & 0x3FF) if entry == 2 else v
        places.append((tile * tb, (i % w) * 8, (i // w) * 8, bpp8, entry == 2 and bool(v & 0x400), entry == 2 and bool(v & 0x800), (v >> 12) if entry == 2 else 0))
    return w * 8, h * 8, places, True


def read_png_rgba(path):
    with open(path, "rb") as f:
        raw = f.read()
    pos, idat = 8, bytearray()
    w = h = ctype = 0
    while pos < len(raw):
        ln = struct.unpack(">I", raw[pos : pos + 4])[0]
        tag = raw[pos + 4 : pos + 8]
        body = raw[pos + 8 : pos + 8 + ln]
        pos += 12 + ln
        if tag == b"IHDR":
            w, h, _, ctype = struct.unpack(">IIBB", body[:10])
        elif tag == b"IDAT":
            idat.extend(body)
        elif tag == b"IEND":
            break
    bpp = {2: 3, 6: 4}[ctype]
    stride = w * bpp
    dec = zlib.decompress(bytes(idat))
    mv = memoryview(dec)
    row_step = stride + 1
    if all(dec[y * row_step] == 0 for y in range(h)):
        if bpp == 4:
            out = bytearray(h * stride)
            for y in range(h):
                out[y * stride : (y + 1) * stride] = mv[y * row_step + 1 : (y + 1) * row_step]
            return w, h, out
        out = bytearray(w * h * 4)
        out[3::4] = b"\xff" * (w * h)
        for y in range(h):
            rsrc = mv[y * row_step + 1 : (y + 1) * row_step]
            base = y * w * 4
            out[base : base + w * 4 : 4] = rsrc[0::3]
            out[base + 1 : base + w * 4 : 4] = rsrc[1::3]
            out[base + 2 : base + w * 4 : 4] = rsrc[2::3]
        return w, h, out
    out = bytearray(h * stride)
    prev = bytearray(stride)
    p = 0
    for y in range(h):
        flt = dec[p]; p += 1
        row = bytearray(dec[p : p + stride]); p += stride
        if flt == 1:
            for i in range(bpp, stride): row[i] = (row[i] + row[i - bpp]) & 0xFF
        elif flt == 2:
            for i in range(stride): row[i] = (row[i] + prev[i]) & 0xFF
        elif flt == 3:
            for i in range(stride):
                a = row[i - bpp] if i >= bpp else 0
                row[i] = (row[i] + ((a + prev[i]) >> 1)) & 0xFF
        elif flt == 4:
            for i in range(stride):
                a = row[i - bpp] if i >= bpp else 0
                b = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                row[i] = (row[i] + pr) & 0xFF
        out[y * stride : (y + 1) * stride] = row
        prev = row
    if bpp == 4:
        return w, h, out
    rgba = bytearray(w * h * 4)
    rgba[0::4] = out[0::3]
    rgba[1::4] = out[1::3]
    rgba[2::4] = out[2::3]
    rgba[3::4] = b"\xff" * (w * h)
    return w, h, rgba


_G_FS = None
_G_SRC_ROOT = None
_G_SCALE = 4


def _init_worker(rom_path, src_root, scale):
    global _G_FS, _G_SRC_ROOT, _G_SCALE
    _G_FS = NitroFS(rom_path)
    _G_SRC_ROOT = src_root
    _G_SCALE = scale


def _process_one(rel):
    fs = _G_FS
    scale = _G_SCALE
    n = 8 * scale
    tile_bytes = n * n * 4
    full_path = os.path.join(_G_SRC_ROOT, rel)
    if rel.startswith("sheets/"):
        rom_p = rel[7:-4]
        td = read_tiles(fs.open_gfx(rom_p))
        if not td:
            return rel, [], 1
        tdata, bpp8 = td
        lay = sheet_layout(tdata, bpp8)
        pal = fs.palette_for(rom_p)
    elif rel.startswith("frames/"):
        slash = rel.rfind("/")
        cell_idx = int(rel[slash + 1 : -4])
        base = rel[7:slash]
        td = read_tiles(fs.open_gfx(base + ".NCGR"))
        d_ncer = fs.open_gfx(base + ".NCER")
        if not td or not d_ncer:
            return rel, [], 1
        tdata, _ = td
        lay = cell_layout(d_ncer, cell_idx)
        pal = fs.palette_for(base + ".NCGR")
    elif rel.startswith("screens/"):
        rom_p = rel[8:-4]
        ncg_p = rom_p[:-8] + "_ncg.bin"
        td = read_tiles(fs.open_gfx(ncg_p))
        d_nsc = fs.open_gfx(rom_p)
        if not td or not d_nsc:
            return rel, [], 1
        tdata, bpp8 = td
        lay = screen_layout(d_nsc, bpp8)
        pal = fs.palette_for(rom_p)
    else:
        return rel, [], 1

    if not lay:
        return rel, [], 1
    if pal is None:
        pal = [(((i * 73) & 255), ((i * 151) & 255), ((i * 211) & 255)) for i in range(256)]
    lw, lh, places, disjoint = lay
    pw, ph, rgba = read_png_rgba(full_path)
    if pw != lw * scale or ph != lh * scale:
        return rel, [], 1

    mv_rgba = memoryview(rgba)
    row_bytes = pw * 4
    tile_row = n * 4

    owner = None
    if not disjoint:
        owner = [-1] * (lw * lh)
        for i, (_, px0, py0, _, _, _, _) in enumerate(places):
            y0, y1 = max(py0, 0), min(py0 + 8, lh)
            x0, x1 = max(px0, 0), min(px0 + 8, lw)
            for y in range(y0, y1):
                ro = y * lw
                for x in range(x0, x1):
                    owner[ro + x] = i

    extracted = []
    skipped_empty = 0
    for i, (off, px0, py0, bpp8, hf, vf, prow) in enumerate(places):
        tb = 64 if bpp8 else 32
        if off + tb > len(tdata):
            continue
        tbytes = tdata[off : off + tb]
        if not any(tbytes):
            continue

        if disjoint and not hf and not vf and px0 >= 0 and py0 >= 0 and px0 + 8 <= lw and py0 + 8 <= lh:
            block = bytearray(tile_bytes)
            sx0 = px0 * scale * 4
            sy0 = py0 * scale
            for v in range(n):
                so = (sy0 + v) * row_bytes + sx0
                block[v * tile_row : (v + 1) * tile_row] = mv_rgba[so : so + tile_row]
            alphas = block[3::4]
            if not any(alphas):
                skipped_empty += 1
                continue
            if not set(alphas).issubset({0, 255}):
                for k in range(0, tile_bytes, 4):
                    if block[k + 3] < 128:
                        block[k] = block[k + 1] = block[k + 2] = block[k + 3] = 0
                    else:
                        block[k + 3] = 255
            extracted.append((1 if bpp8 else 0, bytes(tbytes), bytes(block)))
        else:
            if owner is not None:
                visible = False
                for k in range(64):
                    x, y = px0 + (k & 7), py0 + (k >> 3)
                    if 0 <= x < lw and 0 <= y < lh and owner[y * lw + x] == i:
                        visible = True; break
                if not visible:
                    continue
            block = bytearray(tile_bytes)
            has_opaque = False
            for v in range(n):
                py = py0 * scale + ((n - 1 - v) if vf else v)
                ny = py // scale
                in_y = (0 <= py < ph)
                dst_row = v * tile_row
                for u in range(n):
                    px = px0 * scale + ((n - 1 - u) if hf else u)
                    nx = px // scale
                    own = in_y and (0 <= px < pw) and (owner is None or owner[ny * lw + nx] == i)
                    di = dst_row + u * 4
                    if own:
                        si = py * row_bytes + px * 4
                        if rgba[si + 3] >= 128:
                            block[di] = rgba[si]; block[di + 1] = rgba[si + 1]; block[di + 2] = rgba[si + 2]; block[di + 3] = 255
                            has_opaque = True
                    else:
                        nat = tile_px(tdata, off, bpp8, u // scale, v // scale)
                        if nat:
                            ci = nat if bpp8 else (prow * 16 + nat)
                            r, g, b = pal[ci]
                            block[di] = r; block[di + 1] = g; block[di + 2] = b; block[di + 3] = 255
                            has_opaque = True
            if not has_opaque:
                skipped_empty += 1
                continue
            extracted.append((1 if bpp8 else 0, bytes(tbytes), bytes(block)))

    return rel, extracted, skipped_empty


def stamp_sha256(pack_path):
    with open(pack_path, "r+b") as f:
        hdr = f.read(64)
        if len(hdr) != 64 or hdr[:8] != b"EGGHD01\x00":
            sys.exit(f"ERROR: {pack_path} is not a valid EGGHD01 pack")
        h_pay = hashlib.sha256()
        while True:
            buf = f.read(1024 * 1024)
            if not buf:
                break
            h_pay.update(buf)
        f.seek(32)
        f.write(h_pay.digest())
    h_full = hashlib.sha256()
    with open(pack_path, "rb") as f:
        while True:
            buf = f.read(1024 * 1024)
            if not buf:
                break
            h_full.update(buf)
    full_hex = h_full.hexdigest()
    with open(pack_path + ".sha256", "w", encoding="utf-8") as f:
        f.write(f"{full_hex}  {os.path.basename(pack_path)}\n")
    print(f"Stamped {pack_path}: payload_sha256={h_pay.hexdigest()} file_sha256={full_hex}")


def main():
    ap = argparse.ArgumentParser(description="Pack HD graphics mod PNGs into PS5_EggOfTime hd_pack.bin.")
    ap.add_argument("--rom", help="Path to Chrono Trigger DS ROM (CT.nds)")
    ap.add_argument("--src", help="Path to graphics mod root containing sheets/, frames/, screens/")
    ap.add_argument("--out", help="Output hd_pack.bin path")
    ap.add_argument("--scale", type=int, default=4, help="HD tile scale (default: 4)")
    ap.add_argument("--workers", type=int, default=min(8, os.cpu_count() or 4), help="Worker process count")
    ap.add_argument("--manifest", help="Optional JSON manifest output path")
    ap.add_argument("--stamp-sha256", metavar="PACK", help="Stamp payload SHA-256 into header and write .sha256")
    args = ap.parse_args()

    if args.stamp_sha256:
        stamp_sha256(args.stamp_sha256)
        return

    if not args.rom or not args.src or not args.out:
        ap.error("--rom, --src, and --out are required unless --stamp-sha256 is used")
    if args.scale != 4:
        ap.error("PS5_EggOfTime hd_pack.bin currently expects 4x tiles (4096 bytes/tile)")

    t0 = time.time()
    tile_bytes = (8 * args.scale) ** 2 * 4
    rel_paths = []
    # Precedence (last-writer-wins): raw sheets/ first -> composed screens/ -> composed frames/
    for sub in ("sheets", "screens", "frames"):
        root_sub = os.path.join(args.src, sub)
        if not os.path.isdir(root_sub):
            continue
        sub_paths = []
        for dp, _, fns in os.walk(root_sub):
            for fn in fns:
                if fn.lower().endswith(".png"):
                    full = os.path.join(dp, fn)
                    sub_paths.append(os.path.relpath(full, args.src).replace("\\", "/"))
        sub_paths.sort()
        rel_paths.extend(sub_paths)
    if not rel_paths:
        sys.exit(f"ERROR: no PNG files found under {args.src}/{{frames,screens,sheets}}")
    print(f"Packing {len(rel_paths)} PNGs using {args.workers} worker processes...", flush=True)

    key_map = {}
    block_dedup = {}
    unique_blocks = []
    gross_tiles = 0
    skipped_empty_total = 0

    with concurrent.futures.ProcessPoolExecutor(
        max_workers=args.workers,
        initializer=_init_worker,
        initargs=(args.rom, args.src, args.scale),
    ) as ex:
        for idx, (_, extracted, skipped) in enumerate(ex.map(_process_one, rel_paths, chunksize=32), 1):
            skipped_empty_total += skipped
            for bpp8, tbytes, block in extracted:
                gross_tiles += 1
                bh = hashlib.blake2b(block, digest_size=16).digest()
                didx = block_dedup.get(bh)
                if didx is None:
                    didx = len(unique_blocks)
                    block_dedup[bh] = didx
                    unique_blocks.append(block)
                key_map[(bpp8, tbytes)] = didx
            if idx % 1000 == 0 or idx == len(rel_paths):
                print(f"  [{idx}/{len(rel_paths)}] gross={gross_tiles} unique_keys={len(key_map)} unique_blocks={len(unique_blocks)} ({time.time()-t0:.1f}s)", flush=True)

    used_old = {}
    final_blocks = []
    entries = []
    for (bpp8, tbytes), old_didx in key_map.items():
        new_didx = used_old.get(old_didx)
        if new_didx is None:
            new_didx = len(final_blocks)
            used_old[old_didx] = new_didx
            final_blocks.append(unique_blocks[old_didx])
        h = tile_hash(tbytes, bpp8)
        padded_key = tbytes + b"\x00" * (64 - len(tbytes))
        entries.append((h, padded_key, bpp8, args.scale, 0, 0, new_didx))

    count = len(entries)
    if count >= BUTTON_ART_TILES:
        sys.exit(f"ERROR: entry count {count} exceeds BUTTON_ART_TILES ({BUTTON_ART_TILES})")

    index_bytes = bytearray(count * 80)
    for i, e in enumerate(entries):
        struct.pack_into("<Q64sBBBBI", index_bytes, i * 80, *e)

    raw_data_off = 64 + len(index_bytes)
    data_offset = (raw_data_off + 4095) & ~4095
    pad_len = data_offset - raw_data_off

    sha_payload = hashlib.sha256()
    sha_payload.update(index_bytes)
    if pad_len:
        sha_payload.update(b"\x00" * pad_len)
    for blk in final_blocks:
        sha_payload.update(blk)
    payload_digest = sha_payload.digest()

    header = struct.pack("<8s6I32s", b"EGGHD01\x00", 1, count, args.scale, data_offset, tile_bytes, 0, payload_digest)
    out_dir = os.path.dirname(os.path.abspath(args.out))
    os.makedirs(out_dir, exist_ok=True)
    with open(args.out, "wb") as f:
        f.write(header)
        f.write(index_bytes)
        if pad_len:
            f.write(b"\x00" * pad_len)
        for blk in final_blocks:
            f.write(blk)

    h_full = hashlib.sha256()
    with open(args.out, "rb") as f:
        while True:
            buf = f.read(1024 * 1024)
            if not buf:
                break
            h_full.update(buf)
    full_hex = h_full.hexdigest()
    with open(args.out + ".sha256", "w", encoding="utf-8") as f:
        f.write(f"{full_hex}  {os.path.basename(args.out)}\n")

    index_ram_mb = (count * 96 + (1 << (count * 2).bit_length()) * 4) / (1024 * 1024)
    stats = {
        "pack_size_mb": round(os.path.getsize(args.out) / (1024 * 1024), 2),
        "gross_tiles_scanned": gross_tiles,
        "skipped_empty_tiles": skipped_empty_total,
        "unique_tile_keys": count,
        "unique_4k_blocks": len(final_blocks),
        "data_offset": data_offset,
        "ps5_index_ram_mb": round(index_ram_mb, 2),
        "ps5_lru_cache_mb": 128.0,
        "ps5_total_hd_ram_mb": round(index_ram_mb + 128.0, 2),
        "payload_sha256": payload_digest.hex(),
        "file_sha256": full_hex,
        "elapsed_seconds": round(time.time() - t0, 1),
    }
    if args.manifest:
        with open(args.manifest, "w", encoding="utf-8") as f:
            json.dump(stats, f, indent=2)
    print(json.dumps(stats, indent=2), flush=True)


if __name__ == "__main__":
    main()
