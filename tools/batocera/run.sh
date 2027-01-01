#!/bin/bash
# Batocera mounts the .squashfs and runs this file. What the game writes goes to saves/ports: the package is read-only.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SAVES="${MSLUG_SAVES:-/userdata/saves/ports/metal-slug-8-dubai}"
mkdir -p "$SAVES" && cd "$SAVES" || exit 1

# Players 1 and 2 as Batocera has them: the command line of batocera-launch names their devices.
PADS=""
pid=$PPID
while [ -n "$pid" ] && [ "$pid" -gt 1 ] 2>/dev/null; do
    one="" two="" previous=""
    while IFS= read -r -d '' word; do
        [ "$previous" = "-p1devicepath" ] && one="$word"
        [ "$previous" = "-p2devicepath" ] && two="$word"
        previous="$word"
    done < "/proc/$pid/cmdline"
    if [ -n "$one$two" ]; then PADS="$one,$two"; break; fi
    pid="$(sed -n 's/^PPid:[[:space:]]*//p' "/proc/$pid/status")"
done

ARGS=(--roms "$HERE/ROM/mslug2.zip" --mods-dir "$HERE/mods" --mods metal-slug-8-dubai --logo "$HERE/logo.png" --missions --fullscreen)
[ -n "$PADS" ] && ARGS+=(--pads "$PADS")
echo "players: ${PADS:-in the order of the devices}"
exec "$HERE/MSlug2" "${ARGS[@]}" "$@"
