# Metal Slug 8: Dubai

Gioco costruito sopra [MS2EX](https://github.com/Andreas711/MS2EX) (licenza MIT, di Andreas711), che traduce in C++ il programma di
Metal Slug 2. Le mappe nuove sono una mod, generata da `tools/dubai/build.py`; nemici e boss nuovi sono in `src/recomp/dubai_actors.cpp`.

## Che cosa c'e' e che cosa manca

Nel repository c'e' tutto, **tranne la ROM di Metal Slug 2**: va messa in `ROM/mslug2.zip`.

| Cartella | Contenuto |
| :--- | :--- |
| `src/`, `include/` | il programma, con i nemici e i boss di Dubai |
| `tools/dubai/` | i programmi che fanno mappe, titolo, voci, musiche e logo |
| `tools/dubai/art/` | le immagini di partenza |
| `AI-songs/` | le canzoni in MP3 |
| `mods/metal-slug-8-dubai/` | la mod gia' pronta |
| `tools/batocera/` | il pacchetto per Batocera |

In `AI-songs` sta solo una canzone per ogni luogo o boss, quella che si sente nel gioco. Le versioni scartate non vanno caricate.

## Ricompilare e giocare

Servono Windows, Visual Studio 2022 con C++, Git e Python 3.10 o piu' nuovo. La prima volta serve Internet: CMake scarica SDL3.

```
python tools/dev.py build --configure --target MSlug2
```

Se dice che non trova un file, manca `cmake` nel PATH: usare "x64 Native Tools Command Prompt for VS 2022" dal menu Start.

Poi doppio clic su `Gioca Metal Slug 8 Dubai.cmd`. La mod e' gia' pronta: non serve rifarla.

## Rifare la mod dopo una modifica

Servono anche `ffmpeg` e le librerie di `tools/dubai/requirements.txt`. Le musiche vanno fatte prima della mod, altrimenti la mod resta senza.

```
python -m pip install -r tools/dubai/requirements.txt
python tools/extract_rom.py
python tools/dubai/music.py
python tools/dubai/build.py
```

`tools/dubai/logo.py` rifa' il logo.

## Pacchetto per Batocera

Servono WSL con Ubuntu e `squashfs-tools`, e il compilatore Zig, che e' troppo grande per GitHub:

```
python -m pip install --target strumenti/zig ziglang==0.17.1
python tools/batocera/pack.py
```

Il pacchetto finisce in `pacchetti Batocera`, accanto al repository. Contiene la ROM: non va pubblicato.
