"""From a drawn scene to what the cartridge knows: tiles of 16 x 16 pixels with 15 colours each, palettes and a map of cells."""
import numpy as np

BAYER = (np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]], np.float32) + 0.5) / 16 - 0.5
WEIGHT = np.sqrt(np.array([3.0, 6.0, 1.6], np.float32))       # the eye sees green best


def cut(frame):
    h, w = frame.shape[:2]
    return frame.reshape(h // 16, 16, w // 16, 16, -1).transpose(2, 0, 1, 3, 4).reshape(-1, 256, frame.shape[2] if frame.ndim > 2 else 1)


def snap(colours):
    return np.round(np.clip(colours, 0, 1) * 31) / 31


def fifteen(points, seed=0, rounds=9):
    """A palette of 15 colours for these points (already weighted)."""
    rng = np.random.default_rng(seed)
    if len(points) > 5000:
        points = points[rng.choice(len(points), 5000, replace=False)]
    centres = [points[np.argmin(points.sum(1))], points[np.argmax(points.sum(1))]]
    d = np.minimum(((points - centres[0]) ** 2).sum(1), ((points - centres[1]) ** 2).sum(1))
    while len(centres) < 15:                        # far apart, but where there is something
        i = int(np.argmax(d * (0.5 + 0.5 * rng.random(len(d)))))
        centres.append(points[i])
        d = np.minimum(d, ((points - points[i]) ** 2).sum(1))
    c = np.array(centres, np.float32)
    for _ in range(rounds):
        near = ((points[:, None] - c[None]) ** 2).sum(2).argmin(1)
        for k in range(15):
            hit = near == k
            if hit.any():
                c[k] = points[hit].mean(0)
    return c


def errors(samples, valid, palettes):
    """The error of every tile with every palette. samples: tiles x points x 3."""
    out = np.zeros((len(samples), len(palettes)), np.float32)
    for p, c in enumerate(palettes):
        for at in range(0, len(samples), 512):
            s = samples[at:at + 512]
            d = ((s * s).sum(2)[..., None] - 2 * s @ c.T + (c * c).sum(1)).min(2)
            out[at:at + 512, p] = (np.maximum(d, 0) * valid[at:at + 512]).sum(1)
    return out


def quantize(frames, solid, count, seed=1, dither=0.03, rounds=5):
    """Pictures (one, or four that take turns) -> (tiles x pictures x 256 colour numbers, palette of every tile, palettes 0..31)."""
    tiles = np.stack([cut(f) for f in frames], 1)                    # tiles, pictures, 256, 3
    mask = cut(solid[..., None].astype(np.float32))[..., 0] > 0.5
    n, pictures = tiles.shape[:2]
    weighted = tiles * WEIGHT
    rng = np.random.default_rng(seed)
    pick = rng.permutation(256)[:72]
    changes = np.abs(tiles - tiles[:, :1]).max((1, 2, 3)) > 1 / 64
    sample = weighted[:, 0][:, pick].copy()
    if pictures > 1:                                                # half of the points of a blinking tile from the other pictures
        sample[changes, 36:] = weighted[changes][:, 1:, pick[36:]].mean(1) if False else weighted[changes][:, 2][:, pick[36:]]
    valid = mask[:, pick].astype(np.float32)
    used = np.flatnonzero(mask.any(1))
    s, v = sample[used], valid[used]
    v = np.where(v.sum(1, keepdims=True) == 0, 1, v)
    order = np.argsort(s.sum(2), 1)
    features = np.take_along_axis(s, order[..., None], 1)[:, ::9].reshape(len(used), -1)
    centres = features[rng.choice(len(used), min(count, len(used)), replace=False)]
    for _ in range(12):
        d = (features ** 2).sum(1)[:, None] - 2 * features @ centres.T + (centres ** 2).sum(1)
        owner = d.argmin(1)
        for k in range(len(centres)):
            if (owner == k).any():
                centres[k] = features[owner == k].mean(0)
            else:
                centres[k] = features[d.min(1).argmax()]
    palettes = None
    for turn in range(rounds):
        palettes, worst = [], None
        for k in range(len(centres)):
            hit = owner == k
            points = s[hit][v[hit] > 0]
            if len(points) == 0:
                points = s[worst_tile][v[worst_tile] > 0] if turn else s[k % len(s)][v[k % len(s)] > 0]
            palettes.append(snap(fifteen(points, seed + k) / WEIGHT) * WEIGHT)
        e = errors(s, v, palettes)
        owner = e.argmin(1)
        worst_tile = int(e.min(1).argmax())
    chosen = np.zeros(n, int)
    chosen[used] = owner
    numbers = np.zeros((n, pictures, 256), np.uint8)
    pattern = np.tile(BAYER, (4, 4)).reshape(256)[None, None, :, None] * dither
    for k, c in enumerate(palettes):
        hit = np.flatnonzero((chosen == k) & mask.any(1))
        if len(hit):
            t = (np.clip(tiles[hit] + pattern, 0, 1) * WEIGHT)
            for at in range(0, len(hit), 256):
                u = t[at:at + 256]
                d = (u * u).sum(3)[..., None] - 2 * u @ c.T + (c * c).sum(1)
                numbers[hit[at:at + 256]] = d.argmin(3) + 1
    numbers *= mask[:, None]
    palettes = [np.round(p / WEIGHT * 31).astype(int) for p in palettes]
    error = float(np.sqrt(e.min(1).sum() / v.sum()))
    return numbers, chosen, palettes, error


class TileBank:
    """New tiles, one after another; equal ones are kept once. Blinking ones begin at a multiple of four."""
    def __init__(self, first, end):
        self.first, self.next, self.end, self.known, self.data = first, first, end, {}, {}

    def add(self, pictures):
        """pictures: 1 or 4 arrays of 256 numbers -> (code, attribute)"""
        if len(pictures) > 1 and all((p == pictures[0]).all() for p in pictures):
            pictures = pictures[:1]
        if not any(p.any() for p in pictures):
            return 0, 0
        key = b"".join(p.tobytes() for p in pictures)
        if key not in self.known:
            if len(pictures) == 4:
                self.next = (self.next + 3) & ~3
            self.known[key] = self.next
            for p in pictures:
                self.data[self.next] = p.copy()
                self.next += 1
            assert self.next <= self.end, "no tiles left"
        return self.known[key], 4 if len(pictures) == 4 else 0


def cells(bank, numbers, chosen, slots):
    """The map's longs, column by column."""
    out = []
    for pictures, palette in zip(numbers, chosen):
        code, attribute = bank.add(list(pictures))
        out.append(0 if code == 0 else (code & 0xFFFF) << 16 | slots[int(palette)] << 8 | code >> 12 & 0x30 | attribute)
    return out


def rom_tile(numbers):
    """The 128 bytes of a tile: 64 for the odd C ROM and 64 for the even one."""
    t = numbers.reshape(16, 16)
    odd, even = bytearray(64), bytearray(64)
    weights = 1 << np.arange(8)
    for half, side in ((32, t[:, :8]), (0, t[:, 8:])):
        for y in range(16):
            for plane in range(4):
                value = int(((side[y] >> plane & 1) * weights).sum())
                (odd if plane < 2 else even)[half + y * 2 + plane % 2] = value
    return bytes(odd), bytes(even)
