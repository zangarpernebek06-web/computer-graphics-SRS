#!/usr/bin/env python3
"""assets/container.png және assets/container_specular.png (512x512, RGB) жасайды.

Тапсырмамен берілген container_specular.png қолда болмағандықтан, екі сурет те осы скриптпен жасалады
және бір-біріне дәл сәйкес келеді (бір маска):
  * container.png          - ағаш тақтай + болат жиек (диффузиялық карта, түс);
  * container_specular.png - жылтырлық картасы: ағаш = қара (0.1), болат = ақ (0.95).
Тек стандартты кітапхана. Іске қосу:  python3 tools/make_assets.py assets
"""
import struct
import sys
import zlib

W = H = 512
FR = 44          # ағаш раманың қалыңдығы
BAND = 16        # сыртқы болат жиек

FONT = {
    "C": ["01110", "10001", "10000", "10000", "10000", "10001", "01110"],
    "G": ["01110", "10001", "10000", "10111", "10001", "10001", "01111"],
    "1": ["00100", "01100", "00100", "00100", "00100", "00100", "01110"],
    "4": ["00010", "00110", "01010", "10010", "11111", "00010", "00010"],
    " ": ["00000"] * 7,
}


def hashn(x, y):
    """детерминді «шу» 0..1 (болаттағы сызаттар үшін)"""
    n = (x * 374761393 + y * 668265263) & 0xFFFFFFFF
    n = ((n ^ (n >> 13)) * 1274126177) & 0xFFFFFFFF
    return (n ^ (n >> 16)) / 4294967295.0


diff = [[(0, 0, 0)] * W for _ in range(H)]
spec = [[0] * W for _ in range(H)]     # 0..255 (грейскейл, бірақ RGB боп жазылады)


def put(x, y, c, s):
    if 0 <= x < W and 0 <= y < H:
        diff[y][x] = c
        spec[y][x] = s


def steel(x, y):
    """шотканған болат: көлденең сызықтар, аздап сызаттар"""
    v = 125 + int(14 * hashn(0, y // 2)) + int(10 * hashn(x // 5, y)) - 6
    return (v, v + 2, v + 8)


def wood(x, y, base, seed):
    g = (((x * 7 + seed) % 23) < 2) * -18 + ((y * 3 + seed * 5) % 11 < 1) * -10
    r, gr, b = base
    return (max(0, r + g), max(0, gr + g), max(0, b + g))


# 1) ағаш тақтайлар
for y in range(H):
    for x in range(W):
        plank = x // 64
        c = wood(x, y, (176 - plank % 2 * 14, 122 - plank % 2 * 10, 66), plank * 13)
        if x % 64 in (0, 63):
            c = (70, 42, 20)
        grain = 20 + int(10 * hashn(x // 3, y // 9))      # ағаштың жылтырлығы аз, аздап ауытқиды
        put(x, y, c, grain)

# 2) қалың ағаш рама
for y in range(H):
    for x in range(W):
        if x < FR or y < FR or x >= W - FR or y >= H - FR:
            put(x, y, (120, 78, 38), 24)

# 3) сыртқы болат жиек және ішкі болат сызық
for y in range(H):
    for x in range(W):
        edge = min(x, y, W - 1 - x, H - 1 - y)
        if edge < BAND:
            put(x, y, steel(x, y), 242)
        # ішкі панельді қоршаған болат сызық
        inner = (FR - 8 <= x < W - FR + 8 and FR - 8 <= y < H - FR + 8) and not (FR <= x < W - FR and FR <= y < H - FR)
        if inner and edge >= BAND:
            put(x, y, steel(x, y), 235)

# 4) болат диагональ белдіктер (X)
for i in range(FR, W - FR):
    for k in range(-7, 8):
        for (xx, yy) in ((i + k, i), (W - 1 - i + k, i)):
            if FR <= xx < W - FR and FR <= yy < H - FR:
                put(xx, yy, steel(xx, yy), 225)

# 5) бұрыш пластиналары + шегелер (ең жылтыр)
for cx, cy in ((0, 0), (W - 64, 0), (0, H - 64), (W - 64, H - 64)):
    for y in range(cy, cy + 64):
        for x in range(cx, cx + 64):
            put(x, y, steel(x, y), 250)
for cx, cy in ((22, 22), (W - 23, 22), (22, H - 23), (W - 23, H - 23)):
    for dy in range(-7, 8):
        for dx in range(-7, 8):
            if dx * dx + dy * dy <= 49:
                hi = dx + dy < 2
                put(cx + dx, cy + dy, (225, 225, 232) if hi else (120, 120, 130), 255)

# 6) «CG 14» жазуы (боялған, жылтырсыз)
text, scale, ox, oy = "CG 14", 7, FR + 10, FR + 10
cx0 = ox
for ch in text:
    for ry, row in enumerate(FONT[ch]):
        for rx, bit in enumerate(row):
            if bit == "1":
                for y in range(oy + ry * scale, oy + (ry + 1) * scale):
                    for x in range(cx0 + rx * scale, cx0 + (rx + 1) * scale):
                        put(x, y, (250, 235, 190), 12)
    cx0 += 6 * scale


def png(path, rows_rgb):
    raw = b"".join(b"\x00" + bytes(v for p in row for v in p) for row in rows_rgb)

    def chunk(t, d):
        c = struct.pack(">I", len(d)) + t + d
        return c + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)

    data = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))
    open(path, "wb").write(data)
    print("жазылды:", path, len(data), "байт")


out = sys.argv[1] if len(sys.argv) > 1 else "assets"
png(out + "/container.png", diff)
png(out + "/container_specular.png", [[(v, v, v) for v in row] for row in spec])
