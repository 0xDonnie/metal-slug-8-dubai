# Metal Slug 8: Dubai

**Six missions in the Dubai of the future, with new maps, enemies, bosses, voices and songs.**

![Dubai Marina](docs/images/dubai-marina.png)

![The falcon in Downtown](docs/images/dubai-downtown.png)

![Six of the new bosses](docs/images/dubai-boss.png)

Everything needed to build it is here, except the ROM set of Metal Slug 2, which goes into `ROM/mslug2.zip`.
**How to build and play it: [docs/dubai.md](docs/dubai.md)** (in Italian).

It is built on MS2EX by Andreas711, described below.

---

# MS2EX

**Metal Slug 2, rebuilt from its own ROM as a native PC game.**

![Mission 3 in the wide picture: Marco jumps between two tanks on the train](docs/images/widescreen.png)

Welcome! MS2EX plays the arcade game *Metal Slug 2* without an emulator. Its program has been translated, routine by routine, from
the original machine code to C++, and so has the program of its sound chip. What you play is the original game: the same enemies at
the same moments, the same scores, the same music, even the same slowdown when the screen is full of explosions.

On top of that come a few things the arcade machine never had. They are all off until you want them.

- **Wide picture:** fills your whole window with more of the stage, without black bars.
- **Smooth movement** at your screen's rate, whatever it is: 60, 120, 144, 165 or 240 Hz.
- **No slowdown**, at the press of a key.
- **Two players online**, directly from one computer to the other.
- **Mods:** change values, texts, colours, pictures, sounds and rules with a text file.
- **Mission select:** start with any of the six missions.

> **You need your own copy of the game.** This repository contains no ROM files, graphics or sounds of Metal Slug 2, only the screenshots
> on this page, and we cannot help you find them.

## Screenshots

The same moment as on the arcade machine and in the wide picture (**F9**):

| Arcade | Wide |
| :---: | :---: |
| <img src="docs/images/compare-original.png" alt="Mission 1 as on the arcade machine, with black sides" width="400"> | <img src="docs/images/compare-wide.png" alt="The same moment in the wide picture, with more of the desert and the market" width="400"> |

All six missions fill the window:

| | |
| :---: | :---: |
| <img src="docs/images/mission-1.png" alt="Mission 1: the three towers fire rockets" width="400"><br>Mission 1 | <img src="docs/images/mission-2.png" alt="Mission 2: a fight at the ruins by night" width="400"><br>Mission 2 |
| <img src="docs/images/mission-3.png" alt="Mission 3: a boat under the railway bridge fires rockets" width="400"><br>Mission 3 | <img src="docs/images/mission-4.png" alt="Mission 4: an explosion in the market street" width="400"><br>Mission 4 |
| <img src="docs/images/mission-5.png" alt="Mission 5: helicopter and soldiers in the city" width="400"><br>Mission 5 | <img src="docs/images/mission-6.png" alt="Mission 6: rockets rise from the icy water" width="400"><br>Mission 6 |

The menus lie over the game, which waits behind them:

| Missions (**F2**) | Mods (**F4**) | Online (**F8**) |
| :---: | :---: | :---: |
| <img src="docs/images/menu-missions.png" alt="The mission menu over the title" width="270"> | <img src="docs/images/menu-mods.png" alt="The mod menu with double jump and Marco in purple switched on" width="270"> | <img src="docs/images/menu-online.png" alt="The online menu: host a game, join a game" width="270"> |

## Get started

1. **Download** the newest `MS2EX-…-windows-x64.zip` from the [releases page](https://github.com/Andreas711/MS2EX/releases/latest) and
   unpack it into a folder of its own.
2. **Add your game:** put your `mslug2.zip` (NGM-2410) into the folder `ROM`. It stays packed.
3. **Play:** start `MSlug2.exe`.

You need 64-bit Windows 10 or 11 (tested on 11). Nothing has to be installed. The program is not signed, so Windows may ask before it starts it for
the first time. If you would rather not run a download, [build it yourself](#build-it-yourself).

The game starts like the arcade machine, with a few seconds of hardware test. Insert a coin with **5** and press **Enter**, or press
**F2** to choose a mission right away.

## Controls

| Key | Gamepad | |
| :--- | :--- | :--- |
| Arrows | D-pad or left stick | Move and aim |
| **Z** | Left button (X) | Shoot |
| **X** | Bottom button (A) | Jump |
| **C** | Right button (B) | Throw a grenade |
| **5** | Back | Insert a coin |
| **Enter** | Start | Start |

The first gamepad is player 1, the second one player 2.

| Key | |
| :--- | :--- |
| **F2** | Choose a mission |
| **F3** | Slowdown off and on |
| **F4** | [Mods](docs/modding.md) |
| **F5** | Start again |
| **F7** | [Smooth movement](docs/smooth-display.md) |
| **F8** | [Play online](docs/online.md) |
| **F9** | [Wide picture](docs/widescreen.md) |
| **F11** | Full screen |
| **M** | Sound off and on |
| **Escape** | Quit |

Lives, difficulty, red blood, memory cards and more: see [Playing](docs/playing.md).

## How close is it to the original?

Bots have played all six missions to the ending, in MS2EX and in MAME at the same time. Every one of the more than 100,000 frames had
exactly the same memory contents on both sides. The start of the machine, the attract sequence, the pictures and the sound are
compared as well, and so is almost every single branch of the program. The wide picture, the smooth movement and the online game only
change what you see and how the controls get there, never the game. Mods can change it, as you like.

MAME is only used for these comparisons. There is no emulator inside of MS2EX.

**What to know before you play:** MS2EX has been built and tested on Windows only. The game itself does not depend on Windows, and the
rest uses SDL3, so Linux and macOS are within reach, but nobody has tried yet. Playing online has been tested over simulated bad
connections and on one computer, not yet between two homes.

## Build it yourself

You need [CMake 3.25](https://cmake.org/) or newer and [Visual Studio 2022](https://visualstudio.microsoft.com/) with *Desktop development
with C++*. The first build also downloads [SDL3](https://www.libsdl.org/), which opens the window and plays the sound.

```powershell
git clone https://github.com/Andreas711/MS2EX.git
```

```powershell
cd MS2EX
```

```powershell
cmake -B build
```

```powershell
cmake --build build --config Release --target MSlug2
```

Make a folder `ROM` in there, put your `mslug2.zip` into it, and play:

```powershell
.\build\Release\MSlug2.exe
```

The tests and tools also need [Python 3.10](https://www.python.org/) or newer, and most of them the unpacked game: `python tools/extract_rom.py`.

## Take part

Found something that differs from the arcade game? Press **F6** at that moment. It saves the picture and the state of the game under
`build/`, which makes a mistake easy to follow. These files contain parts of the game, so please describe what you saw instead of
posting them.

If you would like to work on the code:

- [Developer guide](docs/infrastructure.md): building, tests and comparisons
- [Architecture and plans](docs/runtime-plan.md): how it fits together, and what is left, such as a Raspberry Pi Pico 2
- [Rules for contributors and AI agents](AGENTS.md)
- [Notes on every translated routine](docs/reconstruction.md) and the [inventory](docs/reconstruction-progress.md)

| Folder | |
| :--- | :--- |
| `src/recomp` | The game: the translated program, free of anything that belongs to a platform |
| `src/video`, `src/audio` | The picture and the sound chip |
| `src/runtime` | Sessions, mods, smooth and wide display, online play |
| `src/platform/sdl3` | Window, sound, controls and network |
| `mods` | Example mods |
| `tools` | Tests, comparisons with MAME, mod tools |

## License

The code and documents of MS2EX are free to use, change and share under the [MIT License](LICENSE). It covers only what its contributors
have made. It gives no rights to *Metal Slug 2* itself, and it does not cover the screenshots in `docs/images`, which show the game's
graphics. SDL3, which the build downloads, has its own
[license](https://github.com/libsdl-org/SDL/blob/main/LICENSE.txt).

MS2EX is a fan project. It is not made, supported or approved by SNK. *Metal Slug* and *Neo Geo* are trademarks of SNK CORPORATION, and
the game, its graphics and its music belong to their owners. Please use only a ROM set that you are allowed to use.
