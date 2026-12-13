"""Build a single MFNT atlas from Noto Sans SC (OFL). Requires Pillow and fonttools."""
from pathlib import Path
import struct
import sys
from PIL import Image, ImageDraw, ImageFont
from fontTools.ttLib import TTFont


def build(source, out):
    size = 21
    face = ImageFont.truetype(source, size, layout_engine=ImageFont.Layout.BASIC)
    face.set_variation_by_axes([600])
    cmap = TTFont(source).getBestCmap()
    metrics = bytearray(96 + 14 * (0xfff0 - 31))
    metrics[:4] = b"MFNT"
    struct.pack_into("<IIII", metrics, 28, size, (len(metrics)-96)//14, 0, 96)
    glyphs = []
    for cp in sorted(cmap):
        if not 32 <= cp < 0xfff0:
            continue
        c = chr(cp)
        l, t, r, b = face.getbbox(c, anchor="ls")
        glyphs.append((b-t, r-l, cp, l, t, round(face.getlength(c))))
    atlas = Image.new("L", (4096, 4096))
    draw = ImageDraw.Draw(atlas)
    x = y = 1
    row = 0
    for h, w, cp, l, t, adv in sorted(glyphs, reverse=True):
        if x + w >= atlas.width:
            x, y, row = 1, y + row + 1, 0
        if y + h >= atlas.height:
            raise ValueError("font exceeds atlas")
        draw.text((x-l, y-t), chr(cp), font=face, anchor="ls", fill=255)
        struct.pack_into("<4HhhH", metrics, 96+14*(cp-31), x, y, w, h, l, -t, adv)
        x += w + 1
        row = max(row, h)
    out.mkdir(exist_ok=True)
    rgba = Image.new("RGBA", (atlas.width, y+row+1), "white")
    rgba.putalpha(atlas.crop((0, 0, rgba.width, rgba.height)))
    rgba.save(out / "atlas.png")
    (out / "metrics.mfnt").write_bytes(metrics)
    print(len(glyphs), rgba.size)


if __name__ == "__main__":
    build(sys.argv[1], Path(sys.argv[2]))
