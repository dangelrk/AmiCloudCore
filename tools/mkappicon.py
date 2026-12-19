#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Ronny Krueger
"""mkappicon.py -- program icons of the PC programs (macOS, Windows, Linux).

Renders NAME.svg and writes next to it:

  NAME.icns              macOS bundle icon
  NAME.ico               Windows (16-64 as bitmaps, 256 as PNG)
  png/NAME-<size>.png    Linux (hicolor theme) and the Qt window icon

The drawing is 1024x1024 with the tile in Apple's grid (824 px at 100/100).
Windows and Linux have no such margin, there the tile is cut out. If
NAME-small.svg exists, the sizes up to 32 px come from it.

Usage (macOS only: sips, iconutil; Python with Pillow):
  mkappicon.py DIR/NAME.svg [...]

The results are checked in -- building the programs does not need this tool.
"""
import io
import os
import struct
import subprocess
import sys
import tempfile

from PIL import Image

CANVAS = 1024
TILE = (100, 100, 924, 924)
SMALL_MAX = 32
PNG_SIZES = (16, 24, 32, 48, 64, 128, 256, 512)
ICO_SIZES = (16, 20, 24, 32, 40, 48, 64, 256)


def render(svg, tmp):
    out = os.path.join(tmp, os.path.basename(svg) + ".png")
    subprocess.run(["sips", "-s", "format", "png", "-z", str(CANVAS), str(CANVAS),
                    svg, "--out", out], check=True, stdout=subprocess.DEVNULL)
    with Image.open(out) as im:
        im = im.convert("RGBA")
    if im.size != (CANVAS, CANVAS) or im.getpixel((0, 0))[3] != 0:
        sys.exit("%s: expected 1024x1024 with transparent corners" % svg)
    return im


def scaled(im, size):
    # premultiplied, otherwise the transparent surroundings bleed into the edge
    return im.convert("RGBa").resize((size, size), Image.LANCZOS).convert("RGBA")


def png_bytes(im):
    buf = io.BytesIO()
    im.save(buf, "PNG", optimize=True)
    return buf.getvalue()


def bmp_bytes(im):
    """32-bit icon bitmap: header with double height, BGRA bottom-up, mask."""
    w, h = im.size
    flip = im.transpose(Image.FLIP_TOP_BOTTOM)
    stride = (w + 31) // 32 * 4
    alpha = flip.getchannel("A").tobytes()
    mask = bytearray(stride * h)
    for i, a in enumerate(alpha):
        if a < 128:
            mask[i // w * stride + i % w // 8] |= 0x80 >> (i % w % 8)
    pixels = flip.tobytes("raw", "BGRA")
    return struct.pack("<IiiHHIIiiII", 40, w, h * 2, 1, 32, 0,
                       len(pixels) + len(mask), 0, 0, 0, 0) + pixels + bytes(mask)


def write_ico(path, images):
    head = struct.pack("<HHH", 0, 1, len(images))
    offset = len(head) + 16 * len(images)
    body = b""
    for im in images:
        size = im.size[0]
        data = png_bytes(im) if size >= 256 else bmp_bytes(im)
        head += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32,
                            len(data), offset + len(body))
        body += data
    with open(path, "wb") as f:
        f.write(head + body)


def make(svg):
    base = svg[:-len(".svg")]
    name = os.path.basename(base)
    with tempfile.TemporaryDirectory() as tmp:
        big = render(svg, tmp)
        small = render(base + "-small.svg", tmp) if os.path.exists(base + "-small.svg") else big

        iconset = os.path.join(tmp, name + ".iconset")
        os.mkdir(iconset)
        for s in (16, 32, 128, 256, 512):
            for factor, suffix in ((1, ""), (2, "@2x")):
                px = s * factor
                scaled(small if px <= SMALL_MAX else big, px).save(
                    os.path.join(iconset, "icon_%dx%d%s.png" % (s, s, suffix)))
        subprocess.run(["iconutil", "-c", "icns", iconset, "-o", base + ".icns"], check=True)

    def tile(px):
        return scaled((small if px <= SMALL_MAX else big).crop(TILE), px)

    write_ico(base + ".ico", [tile(s) for s in ICO_SIZES])
    pngdir = os.path.join(os.path.dirname(base), "png")
    os.makedirs(pngdir, exist_ok=True)
    for s in PNG_SIZES:
        with open(os.path.join(pngdir, "%s-%d.png" % (name, s)), "wb") as f:
            f.write(png_bytes(tile(s)))
    print(base + ": .icns, .ico, png/")


def main(argv):
    if len(argv) < 2 or not all(a.endswith(".svg") for a in argv[1:]):
        sys.exit(__doc__)
    for svg in argv[1:]:
        make(svg)


if __name__ == "__main__":
    main(sys.argv)
