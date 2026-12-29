# Mission 1 reference recording

Use `python tools/mission1_capture.py record` to start a new silent MAME recording. `--mame` and `--rompath` say where
MAME and its `roms` directory are (see [infrastructure.md](infrastructure.md)). It verifies the extracted P1/P2 and MAME program ROMs, and creates a fresh session under
`build/mission1_recordings/`. Your regular MAME configuration and save data are not used.

1. Wait for MAME to start. Press **5** to insert a coin and **1** to start player 1.
2. Choose a character and play through Mission 1. The default keyboard controls are the
   arrow keys to move, **Left Ctrl** for button A, **Left Alt** for button B, and
   **Space** for button C. Press **Tab** for MAME's input assignments if you need to
   configure a controller or change keys. Avoid changing DIP switches or emulated machine
   settings during the recording, as they can affect replay.
3. When you have finished, press **Escape** to exit MAME normally. Wait for the launcher
   to report that the recording is complete. You can insert
   more coins or continue if needed; the recording does not require a perfect run.

Each session contains MAME's `mission1.inp` input recording, `metadata.json` with program
ROM, BIOS archive and MAME hashes, and a `record/` directory. `record/frames.csv` holds
frame-numbered raw player-one, start and coin port values and a small set of player work-RAM
fields. `record/input_map.csv` maps those raw port bits to the fields reported by MAME;
it does not record your physical keyboard/controller bindings. `record/frame_*.png` contains
periodic screenshots named by trace frame, and `record/mame.log` contains diagnostics.
These are reference captures, not a complete game-state trace, and remain under ignored `build/`.
New completed recordings also store hashes of the input and frame files. Each run's
`manifest.json` records the Lua script hash and enabled instrumentation; older recordings made
before input hashing do not have an independently stored input hash.

For a silent replay after recording:

```powershell
python tools/mission1_capture.py replay --session "C:\path\to\the\session"
```

The launcher checks the MAME executable, program ROMs and BIOS archive against the recording,
uses a fresh isolated state for replay, and writes a frame-trace and screenshot-hash comparison
under the replay directory. The report distinguishes a complete recording match from a matching
but prematurely ended replay. A match is evidence for that run, not a guarantee that every future
replay is deterministic. Frame counts can differ at the moment recording or playback exits; a replay
shorter than the recorded trace is not accepted by the reference checkers. Changing MAME, BIOS,
ROMs, DIP settings or initial state can prevent a faithful replay.
`python tools/mission1_capture.py smoke` performs a short automated, silent record/replay check;
it is not a full Mission 1 playthrough.
