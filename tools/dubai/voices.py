"""The voices of the new bosses, the golden car and the drone: made by calculation here, nothing is taken from anywhere.

  python tools/dubai/voices.py <folder>     writes the WAV files there, to listen to

The numbers are sounds that the original's program never asks for but its sound driver knows; dubai_actors.cpp has the same ones (enum Voice).
"""
import sys
import wave
from pathlib import Path

import numpy as np

RATE = 22050
VOICES = {}


def voice(number, seconds, volume=90):
    def keep(make):
        VOICES[make.__name__] = (number, seconds, volume, make)
        return make
    return keep


def phase(frequency):
    return 2 * np.pi * np.cumsum(frequency) / RATE


def saw(frequency, parts=14):
    p = phase(frequency)
    return sum(np.sin(k * p) / k * (k * np.max(frequency) < RATE * 0.45) for k in range(1, parts + 1)) * 0.6


def filtered(x, low, high):
    spectrum, f = np.fft.rfft(x), np.fft.rfftfreq(len(x), 1 / RATE)
    shape = 1 / (1 + (low / np.maximum(f, 1)) ** 4) / (1 + (f / high) ** 4)
    return np.fft.irfft(spectrum * shape, len(x))


def noise(n, low, high, seed):
    x = filtered(np.random.default_rng(seed).normal(size=n), low, high)
    return x / np.abs(x).max()


def rise_fall(t, up, down):
    """From nothing to all in `up` seconds, and away in the last `down`."""
    return np.clip(t / up, 0, 1) * np.clip((t[-1] - t) / down, 0, 1)


def clang(t, tones, fade):
    """Struck metal: tones that are no multiples of each other."""
    return sum(np.sin(2 * np.pi * f * t + i) * np.exp(-t * fade * (1 + 0.35 * i)) / (1 + 0.4 * i) for i, f in enumerate(tones))


def hits(t, times, tones, fade):
    return sum(np.where(t >= at, clang(np.maximum(t - at, 0), tones, fade), 0) for at in times)


@voice(0x10A9, 1.1, 65)
def falcon(t):                                                  # a bird of prey made of steel: a cry that falls, and a rattle in it
    cry = 1500 + 1500 * np.exp(-t * 2.4) + 90 * np.sin(2 * np.pi * 31 * t)
    return (saw(cry, 5) * (0.75 + 0.25 * np.sign(np.sin(2 * np.pi * 47 * t))) + 0.35 * noise(len(t), 2500, 7000, 1)) * rise_fall(t, 0.03, 0.55)


@voice(0x10AF, 1.7, 55)
def kraken(t):                                                  # out of the deep: a groan of a hull and water
    groan = 62 + 24 * np.sin(np.pi * t / t[-1]) + 5 * np.sin(2 * np.pi * 6 * t)
    return np.tanh(2.2 * saw(groan) + 0.7 * saw(groan * 1.51, 8)) * rise_fall(t, 0.18, 0.6) + 0.4 * noise(len(t), 200, 1400, 2) * rise_fall(t, 0.5, 0.8)


@voice(0x10B1, 1.4, 55)
def serpent(t):                                                 # a train's horn of two notes, and the wheels on the rail
    horn = saw(np.full(len(t), 311.0) - 25 * t, 9) + saw(np.full(len(t), 370.0) - 30 * t, 9)
    rail = saw(2300 + 500 * np.sin(2 * np.pi * 9 * t), 2) * 0.25
    return np.tanh(0.9 * horn) * rise_fall(t, 0.05, 0.4) + rail * rise_fall(t, 0.4, 0.3)


@voice(0x10B3, 1.0)
def scorpion(t):                                                # a hiss, and claws that click
    click = hits(t, [0.0, 0.07, 0.14, 0.24, 0.31, 0.38, 0.52], (1870, 2790, 4130), 70)
    return 0.8 * noise(len(t), 3000, 8000, 3) * (0.5 + 0.5 * np.sin(2 * np.pi * 22 * t)) * rise_fall(t, 0.1, 0.5) + 0.9 * click


@voice(0x10AB, 1.5, 75)
def giant(t):                                                   # a heavy engine that starts, steam, a container that is struck
    engine = np.tanh(3 * saw(38 + 26 * np.clip(t / 0.8, 0, 1)))
    return 0.8 * engine * rise_fall(t, 0.1, 0.5) + 0.45 * noise(len(t), 1200, 6000, 4) * np.exp(-((t - 0.95) / 0.22) ** 2) + 0.8 * hits(t, [0.0, 0.42], (171, 263, 419, 688), 7)


@voice(0x10BF, 1.6)
def genie(t):                                                   # a deep laugh in five pushes, and a shimmer above it
    push = np.maximum(0, np.sin(2 * np.pi * 3.4 * t)) ** 0.7
    pitch = 118 - 26 * t + 14 * push
    throat = filtered(np.tanh(2 * saw(pitch, 18)), 300, 1100) * 1.8
    stars = sum(np.sin(2 * np.pi * f * t + 3 * np.sin(2 * np.pi * (4 + i) * t)) for i, f in enumerate((1568, 1976, 2637))) / 3
    return throat * push * rise_fall(t, 0.02, 0.3) + 0.22 * stars * rise_fall(t, 0.5, 0.7)


@voice(0x10C6, 1.2, 50)
def racer(t):                                                   # an engine that is let go twice, through the gears
    turn = np.where(t < 0.45, 85 + 330 * t / 0.45, 170 + 330 * (t - 0.45) / 0.75)
    turn = np.convolve(np.pad(turn, 200, "edge"), np.ones(401) / 401, "valid")
    return np.tanh(2.5 * (saw(turn, 16) + 0.5 * saw(turn / 2, 16))) * rise_fall(t, 0.04, 0.3) + 0.2 * noise(len(t), 1500, 6000, 5) * rise_fall(t, 0.7, 0.2)


@voice(0x10EA, 0.7, 45)
def drone(t):                                                   # rotors that lose height
    turn = 330 - 130 * t / t[-1]
    return (saw(turn, 8) + 0.8 * saw(turn * 1.06, 8)) * (0.7 + 0.3 * np.sin(2 * np.pi * 38 * t)) * rise_fall(t, 0.08, 0.3)


def samples(name):
    number, seconds, volume, make = VOICES[name]
    x = make(np.arange(int(seconds * RATE)) / RATE)
    x = filtered(x - x.mean(), 45, 9000)
    x = np.tanh(1.3 * x / np.abs(x).max())
    x[-200:] *= np.linspace(1, 0, 200)
    return np.round(x / np.abs(x).max() * 26000).astype("<i2")


def write(folder):
    """The files, and their lines for mod.txt."""
    folder, lines = Path(folder), []
    folder.mkdir(parents=True, exist_ok=True)
    for name, (number, _, volume, _) in VOICES.items():
        with wave.open(str(folder / f"voice-{name}.wav"), "wb") as f:
            f.setnchannels(1); f.setsampwidth(2); f.setframerate(RATE)
            f.writeframes(samples(name).tobytes())
        lines.append(f'sound 0x{number:X} volume {volume} = "voice-{name}.wav"')
    return lines


if __name__ == "__main__":
    print("\n".join(write(sys.argv[1])))
