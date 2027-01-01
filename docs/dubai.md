# Metal Slug 8: Dubai

Gioco costruito sopra [MS2EX](https://github.com/Andreas711/MS2EX) (licenza MIT, di Andreas711), che traduce in C++ il programma di
Metal Slug 2. Le mappe nuove sono una mod, generata da `tools/dubai/build.py`; nemici e boss nuovi sono in `src/recomp/dubai_actors.cpp`.

## Che cosa manca in questo repository

Questi file restano solo sul computer, perché contengono dati del gioco, audio o immagini. Git li esclude con `.gitignore`.

| File | A che cosa serve |
| :--- | :--- |
| `ROM/mslug2.zip`, `ROM/extracted/` | il gioco originale, necessario per giocare |
| `tools/dubai/art/` | immagini di partenza delle mappe, necessarie per rigenerare la mod |
| `AI-songs/`, nella cartella sopra questa | le 16 canzoni in MP3, necessarie per la musica nuova |
| `tools/dubai/logo-0xdonnie.png` | logo iniziale, si rigenera con `tools/dubai/logo.py` |
| `mods/metal-slug-8-dubai/`, `mods/market-assault/` | mod già generate |
| `build/`, `build-linux/` | programmi compilati |

Chi scarica solo il repository può quindi compilare il programma, ma per la mod di Dubai deve rimettere al loro posto anche questi file.

## Comandi

Dalla cartella del repository, con i file qui sopra al loro posto:

```
python tools/dev.py build
python tools/dubai/build.py
```

Il programma compilato è quello indicato in `build/launch/Release/current.json`. Si avvia con
`--missions --logo tools\dubai\logo-0xdonnie.png --mods metal-slug-8-dubai`.
Il pacchetto per Batocera si crea con `python tools/batocera/pack.py`. Contiene la ROM: non va pubblicato.
