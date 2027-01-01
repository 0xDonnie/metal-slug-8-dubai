"""A small painter for stage backgrounds: every shape has a colour, a height towards the viewer and, if it shines, a light.
One pass at the end turns the heights into shadows, bright edges and dark corners, so that everything in a scene is lit alike."""
import math

import numpy as np
from PIL import Image, ImageDraw, ImageFont

SS = 4                          # shapes are drawn so many times larger, for smooth edges
FONTS = "C:/Windows/Fonts/"


def rgb(value):
    if isinstance(value, str):
        value = value.lstrip("#")
        return np.array([int(value[i:i + 2], 16) / 255 for i in (0, 2, 4)], np.float32)
    return np.asarray(value, np.float32)


def mix(a, b, t):
    return rgb(a) * (1 - t) + rgb(b) * t


def blur(a, radius):
    """Three box blurs, close to a Gaussian one."""
    out = a.astype(np.float32)
    for _ in range(3):
        for axis in (0, 1):
            size = 2 * radius + 1
            pad = [(0, 0)] * out.ndim
            pad[axis] = (radius + 1, radius)
            total = np.cumsum(np.pad(out, pad, mode="edge"), axis=axis, dtype=np.float64)
            hi = np.take(total, range(size, total.shape[axis]), axis=axis)
            lo = np.take(total, range(0, total.shape[axis] - size), axis=axis)
            out = ((hi - lo) / size).astype(np.float32)
    return out


def noise(h, w, cell, seed, stretch=1.0):
    """Smooth random values from 0 to 1; cell is the size of a blob in pixels, stretch makes it longer along x."""
    rng = np.random.default_rng(seed)
    cw = cell * stretch
    gh, gw = int(h / cell) + 3, int(w / cw) + 3
    grid = rng.random((gh, gw)).astype(np.float32)
    y, x = np.arange(h) / cell, np.arange(w) / cw
    y0, x0 = y.astype(int), x.astype(int)
    fy, fx = (y - y0)[:, None], (x - x0)[None, :]
    fy, fx = fy * fy * (3 - 2 * fy), fx * fx * (3 - 2 * fx)
    a, b = grid[y0][:, x0], grid[y0][:, x0 + 1]
    c, d = grid[y0 + 1][:, x0], grid[y0 + 1][:, x0 + 1]
    return ((a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy).astype(np.float32)


def fractal(h, w, cell, seed, octaves=4, stretch=1.0):
    total, weight, sum_ = np.zeros((h, w), np.float32), 1.0, 0.0
    for o in range(octaves):
        total += noise(h, w, max(cell / 2 ** o, 1.0), seed + 97 * o, stretch) * weight
        sum_ += weight
        weight *= 0.5
    return total / sum_


# Arabic letters for a text that no shaping engine joins: (isolated, final, initial, medial).
_ARABIC = {}
for _letter, _first, _count in (
        ("ء", 0xFE80, 1), ("آ", 0xFE81, 2), ("أ", 0xFE83, 2), ("ؤ", 0xFE85, 2), ("إ", 0xFE87, 2), ("ئ", 0xFE89, 4), ("ا", 0xFE8D, 2),
        ("ب", 0xFE8F, 4), ("ة", 0xFE93, 2), ("ت", 0xFE95, 4), ("ث", 0xFE99, 4), ("ج", 0xFE9D, 4), ("ح", 0xFEA1, 4), ("خ", 0xFEA5, 4),
        ("د", 0xFEA9, 2), ("ذ", 0xFEAB, 2), ("ر", 0xFEAD, 2), ("ز", 0xFEAF, 2), ("س", 0xFEB1, 4), ("ش", 0xFEB5, 4), ("ص", 0xFEB9, 4),
        ("ض", 0xFEBD, 4), ("ط", 0xFEC1, 4), ("ظ", 0xFEC5, 4), ("ع", 0xFEC9, 4), ("غ", 0xFECD, 4), ("ف", 0xFED1, 4), ("ق", 0xFED5, 4),
        ("ك", 0xFED9, 4), ("ل", 0xFEDD, 4), ("م", 0xFEE1, 4), ("ن", 0xFEE5, 4), ("ه", 0xFEE9, 4), ("و", 0xFEED, 2), ("ى", 0xFEEF, 2),
        ("ي", 0xFEF1, 4)):
    _ARABIC[_letter] = (_first, _count)


CLEAR = ("tahomabd.ttf", "segoeuib.ttf")                       # fonts made for single pixels


def arabic(text):
    """The letters in the forms they take side by side, in the order in which they are drawn from left to right."""
    text = text.replace("لا", "\uFEFB")
    out = []
    for i, letter in enumerate(text):
        if letter not in _ARABIC:
            joined = letter == "\uFEFB" and i > 0 and _ARABIC.get(text[i - 1], (0, 0))[1] == 4
            out.append("\uFEFC" if joined else letter)
            continue
        first, count = _ARABIC[letter]
        before = i > 0 and _ARABIC.get(text[i - 1], (0, 0))[1] == 4
        after = count == 4 and i + 1 < len(text) and (text[i + 1] in _ARABIC and _ARABIC[text[i + 1]][1] > 1 or text[i + 1] == "\uFEFB")
        out.append(chr(first + (3 if before and after else 2 if after else 1 if before and count > 1 else 0)))
    return "".join(reversed(out))


class Scene:
    def __init__(self, width, height, seed=1, opaque=False):
        self.w, self.h, self.seed = width, height, seed
        self.colour = np.zeros((height, width, 3), np.float32)
        self.depth = np.full((height, width), -1000.0 if not opaque else 0.0, np.float32)
        self.light = np.zeros((height, width, 3), np.float32)
        self.blinks = np.zeros((height, width), np.uint8)     # which of four pictures shows this light: bits 0 to 3; 0 is always
        self.solid = np.zeros((height, width), bool) | opaque
        self.raw = np.zeros((height, width), np.float32)      # how much of a pixel is a finished picture, which has its own light already
        self.rng = np.random.default_rng(seed)
        self.grain = fractal(height, width, 6, seed + 1, 3)
        self.dirt = fractal(height, width, 34, seed + 2, 4)
        self.streaks = fractal(height, width, 5, seed + 3, 3, 0.25)
        self.streaks = blur(self.streaks, 1) * 0.6 + 0.4 * np.repeat(noise(1, width, 3, seed + 5), height, 0)
        self.speck = np.random.default_rng(seed + 4).random((height, width)).astype(np.float32)

    # ---- masks ----
    def _box(self, x0, y0, x1, y1):
        x0, y0 = max(int(math.floor(x0)), 0), max(int(math.floor(y0)), 0)
        x1, y1 = min(int(math.ceil(x1)), self.w), min(int(math.ceil(y1)), self.h)
        return (x0, y0, x1, y1) if x1 > x0 and y1 > y0 else None

    def _mask(self, bounds, draw):
        box = self._box(*bounds)
        if box is None:
            return None, None
        x0, y0, x1, y1 = box
        image = Image.new("L", ((x1 - x0) * SS, (y1 - y0) * SS))
        draw(ImageDraw.Draw(image), lambda x, y: ((x - x0) * SS, (y - y0) * SS))
        a = np.asarray(image, np.float32).reshape(y1 - y0, SS, x1 - x0, SS).mean((1, 3)) / 255
        return box, a

    # ---- putting something down ----
    def put(self, box, cover, colour, depth=None, texture=None, amount=0.0, light=None, glow=1.0, blink=0, shade=None):
        """cover: 0..1 for every pixel of the box. depth: a number or an array, or None to leave the heights."""
        if box is None:
            return
        x0, y0, x1, y1 = box
        at = np.s_[y0:y1, x0:x1]
        a = cover[..., None]
        c = np.broadcast_to(rgb(colour) if not isinstance(colour, np.ndarray) else colour, (y1 - y0, x1 - x0, 3)).astype(np.float32)
        if texture is not None:
            c = c * (1 + amount * (self.texture(texture)[at][..., None] * 2 - 1))
        if shade is not None:
            c = c * shade[..., None]
        self.colour[at] = self.colour[at] * (1 - a) + c * a
        self.raw[at] *= 1 - cover
        hit = cover > 0.5
        self.solid[at] |= hit
        if depth is not None:
            self.depth[at] = np.where(hit, depth, self.depth[at])
        if light is None:
            self.light[at] *= 1 - a
        else:
            self.light[at] = self.light[at] * (1 - a) + rgb(light) * glow * a
            self.blinks[at] = np.where(hit, blink, self.blinks[at])

    def texture(self, name):
        if name == "grain":
            return self.grain * 0.6 + self.speck * 0.4
        if name == "dirt":
            return self.dirt * 0.8 + self.speck * 0.2
        if name == "streaks":
            return self.streaks
        if name == "stone":
            return self.dirt * 0.45 + self.grain * 0.4 + self.speck * 0.15
        if name == "speck":
            return self.speck
        raise KeyError(name)

    def paste(self, picture, x, base, depth=0):
        """A finished picture (colours, cover) with its left side at x, standing on row `base`. The lights of the scene only add to it."""
        colours, cover = picture
        x, y = int(x), int(base) - colours.shape[0]
        box = self._box(x, y, x + colours.shape[1], base)
        if box is None:
            return
        cut = np.s_[box[1] - y:box[3] - y, box[0] - x:box[2] - x]
        self.put(box, cover[cut], colours[cut], depth)
        at = np.s_[box[1]:box[3], box[0]:box[2]]
        self.raw[at] = np.maximum(self.raw[at], cover[cut])

    # ---- shapes ----
    def rect(self, x, y, w, h, colour, depth=None, radius=0, **more):
        def draw(d, p):
            a, b = p(x, y), p(x + w, y + h)
            d.rounded_rectangle((*a, b[0] - 1, b[1] - 1), radius * SS, fill=255) if radius else d.rectangle((*a, b[0] - 1, b[1] - 1), fill=255)
        self.put(*self._mask((x, y, x + w, y + h), draw), colour, depth, **more)

    def poly(self, points, colour, depth=None, **more):
        xs, ys = [p[0] for p in points], [p[1] for p in points]
        self.put(*self._mask((min(xs), min(ys), max(xs) + 1, max(ys) + 1), lambda d, p: d.polygon([p(*q) for q in points], fill=255)),
                 colour, depth, **more)

    def ellipse(self, cx, cy, rx, ry, colour, depth=None, **more):
        self.put(*self._mask((cx - rx, cy - ry, cx + rx + 1, cy + ry + 1), lambda d, p: d.ellipse((*p(cx - rx, cy - ry), *p(cx + rx, cy + ry)), fill=255)),
                 colour, depth, **more)

    def line(self, points, width, colour, depth=None, **more):
        xs, ys = [p[0] for p in points], [p[1] for p in points]
        m = width + 1
        self.put(*self._mask((min(xs) - m, min(ys) - m, max(xs) + m, max(ys) + m),
                             lambda d, p: d.line([p(*q) for q in points], fill=255, width=max(int(width * SS), 1), joint="curve")), colour, depth, **more)

    def fade(self, x, y, w, h, top, bottom, depth=None, **more):
        """A rectangle whose colour goes from top to bottom."""
        box = self._box(x, y, x + w, y + h)
        if box is None:
            return
        t = np.clip((np.arange(box[1], box[3]) + 0.5 - y) / h, 0, 1)[:, None, None]
        c = (rgb(top) * (1 - t) + rgb(bottom) * t) * np.ones((1, box[2] - box[0], 1), np.float32)
        self.put(box, np.ones((box[3] - box[1], box[2] - box[0]), np.float32), c.astype(np.float32), depth, **more)

    def column(self, x, y, w, h, colour, depth, bulge=None, metal=0.0, **more):
        """A standing cylinder."""
        box = self._box(x, y, x + w, y + h)
        if box is None:
            return
        t = np.clip((np.arange(box[0], box[2]) + 0.5 - x) / w * 2 - 1, -1, 1)
        round_ = np.sqrt(np.maximum(1 - t * t, 0))
        shade = 0.45 + 0.75 * np.clip(round_ * 0.75 - t * 0.55, 0, 1) + metal * np.exp(-((t + 0.45) / 0.12) ** 2)
        ones = np.ones((box[3] - box[1], 1), np.float32)
        self.put(box, np.ones((box[3] - box[1], box[2] - box[0]), np.float32), colour, ones * (depth + round_ * (bulge if bulge is not None else w / 2))[None, :],
                 shade=(ones * shade[None, :]).astype(np.float32), **more)

    def pipe(self, x, y, w, h, colour, depth, metal=0.25, **more):
        """A lying cylinder."""
        box = self._box(x, y, x + w, y + h)
        if box is None:
            return
        t = np.clip((np.arange(box[1], box[3]) + 0.5 - y) / h * 2 - 1, -1, 1)
        round_ = np.sqrt(np.maximum(1 - t * t, 0))
        shade = 0.4 + 0.8 * np.clip(round_ * 0.7 - t * 0.6, 0, 1) + metal * np.exp(-((t + 0.5) / 0.14) ** 2)
        ones = np.ones((1, box[2] - box[0]), np.float32)
        self.put(box, np.ones((box[3] - box[1], box[2] - box[0]), np.float32), colour, (depth + round_ * h / 2)[:, None] * ones,
                 shade=(shade[:, None] * ones).astype(np.float32), **more)

    def ball(self, cx, cy, r, colour, depth, metal=0.3, **more):
        box, cover = self._mask((cx - r, cy - r, cx + r + 1, cy + r + 1), lambda d, p: d.ellipse((*p(cx - r, cy - r), *p(cx + r, cy + r)), fill=255))
        if box is None:
            return
        y, x = np.mgrid[box[1]:box[3], box[0]:box[2]]
        u, v = (x + 0.5 - cx) / r, (y + 0.5 - cy) / r
        z = np.sqrt(np.maximum(1 - u * u - v * v, 0))
        shade = 0.35 + 0.85 * np.clip(z * 0.6 - u * 0.45 - v * 0.55, 0, 1) + metal * np.exp(-((u + 0.4) ** 2 + (v + 0.4) ** 2) / 0.05)
        self.put(box, cover, colour, depth + z * r, shade=shade.astype(np.float32), **more)

    def text(self, x, y, words, size, colour, font="tahomabd.ttf", anchor="lt", light=None, glow=1.0, blink=0, depth=None, spacing=0):
        """Text without smoothing first: at this size single pixels count. Returns its width."""
        if any("\u0600" <= c <= "\u06FF" for c in words):
            words, font = arabic(words), "segoeuib.ttf"          # Tahoma's dal looks like a dhal when it is this small
        if font in CLEAR:                                       # whole pixels: the dots of the letters stay apart
            face = ImageFont.truetype(FONTS + font, size)
            left, top, right, bottom = face.getbbox(words, mode="1")
            image = Image.new("1", (right - left, bottom - top))
            ImageDraw.Draw(image).text((-left, -top), words, fill=1, font=face)
            w, h = image.size
            cover = np.asarray(image, np.float32)
        else:
            face = ImageFont.truetype(FONTS + font, size * 2)
            left, top, right, bottom = face.getbbox(words)
            image = Image.new("L", (right - left + 4, bottom - top + 4))
            ImageDraw.Draw(image).text((2 - left, 2 - top), words, fill=255, font=face)
            w, h = image.width // 2, image.height // 2
            cover = np.asarray(image.resize((w, h), Image.BOX), np.float32) / 255
            cover = np.clip((cover - 0.25) * 2.0, 0, 1)
        x = int(x - (w / 2 if anchor[0] == "m" else w if anchor[0] == "r" else 0))
        y = int(y - (h / 2 if anchor[1] == "m" else 0))
        box = self._box(x, y, x + w, y + h)
        if box is not None:
            self.put(box, cover[box[1] - y:box[3] - y, box[0] - x:box[2] - x], colour, depth, light=light, glow=glow, blink=blink)
        return w

    def add_light(self, cx, cy, rx, ry, colour, strength):
        """A soft patch of light on whatever is there, such as below a lamp."""
        box = self._box(cx - rx, cy - ry, cx + rx, cy + ry)
        if box is None:
            return
        y, x = np.mgrid[box[1]:box[3], box[0]:box[2]]
        d = np.sqrt(((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2)
        a = (np.clip(1 - d, 0, 1) ** 1.6 * strength)[..., None]
        at = np.s_[box[1]:box[3], box[0]:box[2]]
        self.pools[at] += rgb(colour) * a

    @property
    def pools(self):
        if not hasattr(self, "_pools"):
            self._pools = np.zeros_like(self.colour)
        return self._pools

    # ---- the light over all of it ----
    def finish(self, key="#fff0d8", ambient="#8088a8", shadow=0.55, reach=26, slope=0.9, edge=0.28, corners=0.5, bloom=0.5, grade=None, phases=4):
        """Four pictures of the lit scene, which differ in the lights that blink, and what is not transparent."""
        depth = np.where(self.solid, self.depth, -60.0)
        dark = np.zeros((self.h, self.w), np.float32)
        for k in range(1, reach + 1):
            dx, dy = int(round(k * 0.62)), k
            above = np.full_like(depth, -1000)
            above[dy:, dx:] = depth[:self.h - dy, :self.w - dx]
            dark = np.maximum(dark, np.clip((above - k * slope - depth) / 2.0, 0, 1) * (1 - 0.55 * k / reach))
        dark = blur(dark, 1) * 0.6 + dark * 0.4
        around = blur(depth, 5)
        corner = np.clip((around - depth) / 10, 0, 1)
        up = np.zeros_like(depth); left = np.zeros_like(depth); down = np.zeros_like(depth); right = np.zeros_like(depth)
        up[1:] = depth[1:] - depth[:-1]
        left[:, 1:] = depth[:, 1:] - depth[:, :-1]
        down[:-1] = depth[:-1] - depth[1:]
        right[:, :-1] = depth[:, :-1] - depth[:, 1:]
        bright = np.clip(up, 0, 3) / 3 * 1.0 + np.clip(left, 0, 3) / 3 * 0.55
        dim = np.clip(down, 0, 3) / 3 * 0.9 + np.clip(right, 0, 3) / 3 * 0.7
        lit = (1 - dark * shadow)[..., None]
        tone = rgb(key) * lit + rgb(ambient) * (1 - lit)
        raw = self.raw[..., None]
        tone = tone * (1 - raw) + (1 - 0.45 * dark[..., None]) * raw
        corner, bright, dim = (a * (1 - 0.8 * self.raw) for a in (corner, bright, dim))
        base = self.colour * tone * (1 - corners * corner)[..., None]
        base = base * (1 + edge * bright - edge * 1.1 * dim)[..., None] + (0.05 * bright)[..., None] * rgb(key)
        pools = self.pools
        frames = []
        for phase in range(phases):
            on = (self.blinks == 0) | (self.blinks >> phase & 1).astype(bool)
            light = self.light * np.where(on, 1.0, 0.18)[..., None]
            halo = blur(light, 3) * 0.55 + blur(light, 9) * 0.6 if bloom else 0
            if phases > 1 and bloom:        # halos do not blink: only the tiles of the light itself have several pictures
                steady = self.light * np.where(self.blinks == 0, 1.0, 0.6)[..., None]
                halo = blur(steady, 3) * 0.55 + blur(steady, 9) * 0.6
            out = base * (1 + pools * 1.4) + pools * 0.12 + light + halo * bloom * (0.35 + base)
            out = out / (1 + np.maximum(out - 0.85, 0) * 0.6)
            if grade is not None:
                out = grade(out)
            frames.append(np.clip(out, 0, 1))
        return frames, self.solid.copy()


def to_image(frame, solid=None, back="#ff00ff"):
    out = frame if solid is None else np.where(solid[..., None], frame, rgb(back))
    return Image.fromarray((np.clip(out, 0, 1) * 255 + 0.5).astype(np.uint8))
