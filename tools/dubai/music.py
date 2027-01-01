"""The songs of Metal Slug 8: Dubai. They lie in AI-songs, beside the repository or else in it, with their number first ("01 Downtown.mp3"),
or in music/ under their name here. `python tools/dubai/music.py` makes a WAV file for the mod from every one (mp3, m4a, wav, ...):
the silence at both ends goes, all get the same loudness, and it looks for two places that sound alike, so that a song can go round without a seam.
build.py then writes the `music` lines of the mod. Without a file the game's own song stays."""
import re
import subprocess
import sys
from pathlib import Path

import numpy as np
from scipy.io import wavfile

HERE = Path(__file__).resolve().parent / "music"
ROOT = Path(__file__).resolve().parents[2]
SUNO = next((p for p in (ROOT.parent / "AI-songs", ROOT / "AI-songs") if p.is_dir()), ROOT / "AI-songs")
OUT = Path(__file__).resolve().parents[2] / "build/dubai/music"
RATE = 32000                                                # enough for a game, and a third less memory
LOUDNESS = -19.0                                            # dB RMS of the loud half; the original songs leave room for the shots, too
LONGEST = 125.0
# In the order of the files' numbers, with the number that the game asks for. The game's own songs end at 0x30, those above are
# additional ones (sound_driver.cpp); 23, 29 and 2F are not used elsewhere in the seven maps.
SONGS = {"downtown": 0x21, "marina": 0x22, "jlt": 0x24, "desert": 0x25, "alquoz": 0x26, "jumeirah": 0x28, "burj": 0x27, "helipad": 0x2B,
         "falcon": 0x23, "kraken": 0x29, "serpent": 0x2F, "scorpion": 0x31, "giant": 0x32, "racer": 0x33, "genie": 0x2C, "credits": 0x2A}
ONCE = {"credits"}
# The bosses with their roles, and the original song that stays where there is no new one.
BOSSES = {"falcon": (0, 0x27), "kraken": (1, 0x28), "serpent": (2, 0x27), "scorpion": (3, 0x28), "giant": (4, 0x27), "genie": (5, 0x2C), "racer": (15, 0x27)}
KINDS = (".mp3", ".m4a", ".wav", ".flac", ".ogg", ".opus", ".aac")


def source(name):
    """The song's file. Of several with the same number the first by name counts."""
    number = list(SONGS).index(name) + 1
    mine = [p for p in sorted(HERE.glob(f"{name}.*")) if p.suffix.lower() in KINDS]
    return next(iter(mine + [p for p in files() if numbered(p) == number]), None)


def files():
    return sorted((p for p in SUNO.rglob("*") if p.suffix.lower() in KINDS), key=lambda p: (len(p.stem), p.name.lower()))


def numbered(path):
    found = re.match(r"\s*0*(\d+)(?!\d)", path.name)
    return int(found[1]) if found else 0


def read(path):
    raw = subprocess.run(["ffmpeg", "-v", "error", "-i", str(path), "-f", "f32le", "-ac", "2", "-ar", str(RATE), "-"], capture_output=True, check=True).stdout
    return np.frombuffer(raw, np.float32).reshape(-1, 2).copy()


def loop(s):
    """(from, to) in samples, and how alike the four seconds after both are (1 = the same)."""
    hop = 640
    mono = s.mean(1)
    n = (len(mono) - 2048) // hop
    window = np.hanning(2048)
    spectra = np.stack([np.abs(np.fft.rfft(mono[i * hop:i * hop + 2048] * window)) for i in range(n)])
    edges = np.unique(np.geomspace(3, 700, 49).astype(int))
    f = np.log1p(np.stack([spectra[:, a:b].mean(1) for a, b in zip(edges, edges[1:])], 1))
    f -= f.mean(0)
    f = (f / (f.std(0) + 1e-6)).astype(np.float32)
    span, second = 4 * RATE // hop, RATE / hop
    early = int(40 * second) + span                         # the part that repeats begins in the first 40 seconds
    best = (-1.0, 0, 0, 0.0)
    total = np.concatenate([[0.0], np.cumsum(np.einsum("ij,ij->i", f, f) / f.shape[1], dtype=np.float64)])
    size = total[span:] - total[:-span]                     # of the four seconds from every place on
    for lag in range(int(45 * second), n - span - 1):       # the part that repeats is at least 45 seconds long
        m = min(early, n - lag)
        same = np.concatenate([[0.0], np.cumsum(np.einsum("ij,ij->i", f[:m], f[lag:lag + m]) / f.shape[1])])
        scores = (same[span:] - same[:-span]) / np.sqrt(size[:m - span + 1] * size[lag:lag + m - span + 1])
        k = int(np.argmax(scores))
        value = scores[k] + 0.0006 * lag / second           # of equal ones, the longer
        if value > best[0]:
            best = (float(value), k, lag, float(scores[k]))
    _, k, lag, alike = best
    a, b = k * hop + 2 * RATE, (k + lag) * hop + 2 * RATE
    piece = mono[a:a + RATE]                                # and now to the sample
    around = mono[b - hop:b + hop + RATE]
    size = 1 << int(np.ceil(np.log2(len(around) + len(piece))))
    match = np.fft.irfft(np.fft.rfft(around, size) * np.conj(np.fft.rfft(piece, size)), size)[:2 * hop]
    b += int(np.argmax(match)) - hop
    return a, b, alike


def make(name):
    path = source(name)
    s = read(path)
    loud = np.abs(s).max(1) > 0.012
    s = s[int(np.argmax(loud)):len(s) - int(np.argmax(loud[::-1]))]
    s = s[:int(LONGEST * RATE) if name not in ONCE else None]
    power = np.concatenate([[0.0], np.cumsum((s.astype(np.float64) ** 2).mean(1))])
    level = np.sqrt((power[RATE:] - power[:-RATE])[::RATE // 4] / RATE)          # of every second
    s *= 10 ** (LOUDNESS / 20) / np.sqrt((np.sort(level)[len(level) // 2:] ** 2).mean())
    start, note = None, "once"
    if name not in ONCE:
        start, end, alike = loop(s)
        # Two places that really are the same need only a touch; where they differ the change takes two seconds.
        fade = RATE // 20 if alike > 0.9 else 2 * RATE
        t = np.linspace(0, np.pi / 2, fade)[:, None]
        s[end - fade:end] = s[end - fade:end] * np.cos(t) + s[start - fade:start] * np.sin(t)
        s = s[:end]
        start /= RATE
        note = f"loop from {start:.4f}, alike {alike:.2f}"
    s = np.tanh(s * 1.0) if np.abs(s).max() > 0.98 else s
    OUT.mkdir(parents=True, exist_ok=True)
    wavfile.write(OUT / f"{name}.wav", RATE, np.round(s * 32767).astype(np.int16))
    (OUT / f"{name}.txt").write_text("once" if start is None else f"loop from {start:.5f}", encoding="ascii")
    print(f"{name}: {len(s) / RATE:.1f} s, {note}, highest {np.abs(s).max():.2f}")


def boss_tunes():
    """The song of every role, 0 for those that are no bosses."""
    tunes = [0] * 16
    for name, (role, old) in BOSSES.items():
        tunes[role] = SONGS[name] if source(name) and (OUT / f"{name}.wav").exists() else old
    return tunes


def lines(folder):
    """The mod's lines, with the WAV files copied beside them."""
    out = []
    for name, number in SONGS.items():
        wav = OUT / f"{name}.wav"
        if source(name) is None or not wav.exists():
            continue
        (folder / f"music-{name}.wav").write_bytes(wav.read_bytes())
        out.append(f'music 0x{number:X} {(OUT / f"{name}.txt").read_text()} = "music-{name}.wav"')
    return out


if __name__ == "__main__":
    for path in files():
        if not 1 <= numbered(path) <= len(SONGS):
            print(f"no song has the number of {path.name}")
        elif source(list(SONGS)[numbered(path) - 1]) != path:
            print(f"left out, another file has its number: {path.name}")
    print("missing:", ", ".join(f"{i:02} {n}" for i, n in enumerate(SONGS, 1) if source(n) is None) or "none")
    for song in sys.argv[1:] or [n for n in SONGS if source(n)]:
        make(song)
