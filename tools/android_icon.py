"""The Android app's launcher icon (port/android): one drawing written as
the adaptive icon's vector layers (mipmap-anydpi-v26: background,
foreground, monochrome) and drawn into the PNGs for Android 5-7.1
(mipmap-*dpi); the same rounded square is the Windows program's icon
(port/res/innerspace.ico).  Original art: a dart-shaped ship in a gold
targeting ring on deep space.  Needs Pillow.

    python3 tools/android_icon.py [preview.png]
"""
import math
import os
import sys

from PIL import Image, ImageDraw

RES = os.path.join(os.path.dirname(__file__), '..', 'port', 'android', 'app', 'src', 'main', 'res')
SIZE = 108                      # the adaptive icon's canvas, dp; 72 of it shows
SPACE, STAR = '#0B1433', '#8FA6D9'
GOLD, HULL, GLASS, FLAME = '#F2B53A', '#DCE4EE', '#4FC3F7', '#FF7A2E'
STARS = [(20, 24, 1.2), (88, 18, 1.0), (30, 86, 0.9), (84, 80, 1.3), (14, 58, 0.8), (70, 12, 0.8),
         (95, 52, 0.9), (44, 98, 1.0)]
RING_R, RING_W = 27.0, 3.5
TICKS = [(a, 22.0, 33.0) for a in (0, 90, 180, 270)]  # degrees, inner, outer radius
TICK_W = 3.0
TILT = 35.0                     # the ship flies up and to the right
SHIP = [(0, -18), (4, -5), (14, 9), (4, 6), (0, 11), (-4, 6), (-14, 9), (-4, -5)]  # nose first
COCKPIT = [(0, -10), (2, -4), (0, -2), (-2, -4)]
EXHAUST = [(-3, 8), (0, 18), (3, 8)]
ICO = os.path.join(os.path.dirname(__file__), '..', 'port', 'res', 'innerspace.ico')
ICO_SIZES = [16, 24, 32, 48, 64, 128, 256]
DENSITIES = {'mdpi': 48, 'hdpi': 72, 'xhdpi': 96, 'xxhdpi': 144, 'xxxhdpi': 192}


def turned(points):
    a = math.radians(TILT)
    c, s = math.cos(a), math.sin(a)
    return [(SIZE / 2 + x * c - y * s, SIZE / 2 + x * s + y * c) for x, y in points]


def tick_line(angle, r0, r1):
    a = math.radians(angle)
    return [(SIZE / 2 + r * math.sin(a), SIZE / 2 - r * math.cos(a)) for r in (r0, r1)]


def path(points):
    return 'M' + ' L'.join('%.2f,%.2f' % p for p in points) + ' Z'


def circle_path(cx, cy, r):
    return 'M%.2f,%.2f a%.2f,%.2f 0 1,0 %.2f,0 a%.2f,%.2f 0 1,0 %.2f,0' % (cx - r, cy, r, r, 2 * r, r, r, -2 * r)


def vector(body):
    return ('<?xml version="1.0" encoding="utf-8"?>\n'
            '<!-- tools/android_icon.py -->\n'
            '<vector xmlns:android="http://schemas.android.com/apk/res/android"\n'
            '    android:width="%ddp" android:height="%ddp"\n'
            '    android:viewportWidth="%d" android:viewportHeight="%d">\n%s</vector>\n'
            % (SIZE, SIZE, SIZE, SIZE, body))


def fill(d, color):
    return '    <path android:fillColor="%s" android:pathData="%s" />\n' % (color, d)


def stroke(d, color, width):
    return ('    <path android:strokeColor="%s" android:strokeWidth="%.1f" android:strokeLineCap="round"\n'
            '        android:pathData="%s" />\n' % (color, width, d))


def background_xml():
    return vector(fill('M0,0 H%d V%d H0 Z' % (SIZE, SIZE), SPACE)
                  + ''.join(fill(circle_path(x, y, r), STAR) for x, y, r in STARS))


def foreground_xml(one_color=None):
    c = lambda color: one_color or color
    body = stroke(circle_path(SIZE / 2, SIZE / 2, RING_R), c(GOLD), RING_W)
    body += ''.join(stroke('M%.2f,%.2f L%.2f,%.2f' % tuple(sum(tick_line(*t), ())), c(GOLD), TICK_W) for t in TICKS)
    body += fill(path(turned(EXHAUST)), c(FLAME)) + fill(path(turned(SHIP)), c(HULL))
    if not one_color:
        body += fill(path(turned(COCKPIT)), GLASS)
    return vector(body)


def draw(px):
    """The full 108-unit canvas at px pixels, drawn 4 times larger and scaled down."""
    k = px * 4 / SIZE
    im = Image.new('RGBA', (px * 4, px * 4), SPACE)
    d = ImageDraw.Draw(im)
    sc = lambda pts: [(x * k, y * k) for x, y in pts]
    for x, y, r in STARS:
        d.ellipse([(x - r) * k, (y - r) * k, (x + r) * k, (y + r) * k], fill=STAR)
    r = RING_R
    m = SIZE / 2
    d.ellipse([(m - r - RING_W / 2) * k, (m - r - RING_W / 2) * k, (m + r + RING_W / 2) * k,
               (m + r + RING_W / 2) * k], outline=GOLD, width=round(RING_W * k))
    for t in TICKS:
        a, b = sc(tick_line(*t))
        d.line([a, b], fill=GOLD, width=round(TICK_W * k))
        for p in (a, b):
            h = TICK_W * k / 2
            d.ellipse([p[0] - h, p[1] - h, p[0] + h, p[1] + h], fill=GOLD)
    for shape, color in ((EXHAUST, FLAME), (SHIP, HULL), (COCKPIT, GLASS)):
        d.polygon(sc(turned(shape)), fill=color)
    return im.resize((px, px), Image.LANCZOS)


def legacy(px):
    """Android 5-7.1: the middle 72 units on a rounded square."""
    full = draw(round(px * SIZE / 72))
    off = (full.width - px) // 2
    im = full.crop((off, off, off + px, off + px))
    mask = Image.new('L', (px * 4, px * 4), 0)
    ImageDraw.Draw(mask).rounded_rectangle([0, 0, px * 4 - 1, px * 4 - 1], radius=px * 4 * 0.18, fill=255)
    im.putalpha(mask.resize((px, px), Image.LANCZOS))
    return im


def write(rel, text):
    path_ = os.path.join(RES, rel)
    os.makedirs(os.path.dirname(path_), exist_ok=True)
    with open(path_, 'w') as f:
        f.write(text)


def main():
    write('drawable/ic_launcher_background.xml', background_xml())
    write('drawable/ic_launcher_foreground.xml', foreground_xml())
    write('drawable/ic_launcher_monochrome.xml', foreground_xml('#FFFFFFFF'))
    write('mipmap-anydpi-v26/ic_launcher.xml',
          '<?xml version="1.0" encoding="utf-8"?>\n'
          '<!-- tools/android_icon.py -->\n'
          '<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">\n'
          '    <background android:drawable="@drawable/ic_launcher_background" />\n'
          '    <foreground android:drawable="@drawable/ic_launcher_foreground" />\n'
          '    <monochrome android:drawable="@drawable/ic_launcher_monochrome" />\n'
          '</adaptive-icon>\n')
    for name, px in DENSITIES.items():
        out = os.path.join(RES, 'mipmap-' + name, 'ic_launcher.png')
        os.makedirs(os.path.dirname(out), exist_ok=True)
        legacy(px).save(out, optimize=True)
    os.makedirs(os.path.dirname(ICO), exist_ok=True)
    big = legacy(ICO_SIZES[-1])
    big.save(ICO, sizes=[(px, px) for px in ICO_SIZES], append_images=[legacy(px) for px in ICO_SIZES[:-1]])
    if len(sys.argv) > 1:
        draw(512).save(sys.argv[1])


if __name__ == '__main__':
    main()
