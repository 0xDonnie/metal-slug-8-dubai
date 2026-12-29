#!/usr/bin/env python3
"""Generate a standalone project progress report from the audited inventory."""
import argparse
import html
from pathlib import Path

from audit_recomp import DATA_RANGES, ROUTINES, P2_ROUTINES, P2_DATA_RANGES, M1_ROUTINES, M1_DATA_RANGES
from recomp_progress import DATA_EVIDENCE, OBSERVED, REFERENCE_ONLY, SYNTHETIC, P2_EVIDENCE, P2_DATA_EVIDENCE, M1_EVIDENCE, covered_bytes, render as validate_inventory

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build" / "progress.html"


def render():
    validate_inventory()  # Fail if a fingerprint is missing an evidence classification.
    evidence = {**dict.fromkeys(OBSERVED, "Reference-observed"),
                **dict.fromkeys(SYNTHETIC, "Static and synthetic"),
                **dict.fromkeys(REFERENCE_ONLY, "Reference only")}
    rows = []
    for name, (offset, length, digest) in sorted(ROUTINES.items(), key=lambda item: (item[1][0], item[0])):
        label = evidence[name]
        rows.append(f'<tr data-evidence="{html.escape(label)}"><td><code>{html.escape(name)}</code></td>'
                    f'<td class="mono">0x{offset:06X}–0x{offset + length - 1:06X}</td><td>{length:,}</td>'
                    f'<td><span class="evidence">{html.escape(label)}</span></td>'
                    f'<td class="hash"><code title="{digest}">{digest[:12]}…</code></td></tr>')
    data_rows = []
    for name, (offset, length, digest) in sorted(DATA_RANGES.items(), key=lambda item: (item[1][0], item[0])):
        data_rows.append(f'<tr><td><code>{html.escape(name)}</code></td>'
                         f'<td class="mono">0x{offset:06X}–0x{offset + length - 1:06X}</td><td>{length:,}</td>'
                         f'<td>{html.escape(DATA_EVIDENCE[name].replace("_", " ").title())}</td>'
                         f'<td class="hash"><code title="{digest}">{digest[:12]}…</code></td></tr>')
    p2_rows = []
    for name, (offset, length, digest) in sorted((P2_ROUTINES | P2_DATA_RANGES).items(), key=lambda item: item[1][0]):
        label = (P2_EVIDENCE | P2_DATA_EVIDENCE)[name].replace("_", " ").title()
        p2_rows.append(f'<tr><td><code>{html.escape(name)}</code></td><td class="mono">0x{offset:06X}–0x{offset+length-1:06X}</td>'
                       f'<td>{length:,}</td><td>{html.escape(label)}</td><td class="hash"><code title="{digest}">{digest[:12]}…</code></td></tr>')
    m1_rows = []
    for name, (offset, length, digest) in sorted((M1_ROUTINES | M1_DATA_RANGES).items(), key=lambda item: item[1][0]):
        label = M1_EVIDENCE[name].replace("_", " ").title()
        m1_rows.append(f'<tr><td><code>{html.escape(name)}</code></td><td class="mono">0x{offset:05X}–0x{offset+length-1:05X}</td>'
                       f'<td>{length:,}</td><td>{html.escape(label)}</td><td class="hash"><code title="{digest}">{digest[:12]}…</code></td></tr>')
    values = {
        "IMPLEMENTED": f"{len(OBSERVED | SYNTHETIC):,}", "OBSERVED": f"{len(OBSERVED):,}",
        "SYNTHETIC": f"{len(SYNTHETIC):,}", "BYTES": f"{covered_bytes(OBSERVED | SYNTHETIC):,}",
        "DATA_COUNT": f"{len(DATA_RANGES):,}", "DATA_BYTES": f"{sum(length for _, length, _ in DATA_RANGES.values()):,}",
        "REFERENCE_ONLY": f"{len(REFERENCE_ONLY):,}", "ROUTINE_ROWS": "\n".join(rows),
        "DATA_ROWS": "\n".join(data_rows), "P2_ROWS": "\n".join(p2_rows), "M1_ROWS": "\n".join(m1_rows),
    }
    result = TEMPLATE
    for key, value in values.items():
        result = result.replace("@@" + key + "@@", value)
    result = result.replace('<div class="legend">',
        '<p class="note">Grounded post-collision adjustment: 100 natural unchanged-branch calls and '
        'eight controlled cases across both adjustment directions matched silent MAME. '
        'The single-object grounded path through collision matched 97 captures, including 29 with nonzero masks '
        'where no special marker was encountered. Fourteen controlled marker-loop cases also matched, '
        'including mixed-axis movement and one horizontal backup lookup. Controlled grounded paths with two built-ins '
        'and with a selected dynamic object matched through post-collision state. The bounded entry and subsequent '
        'state matched 97 captures after the external interaction callback. A separate bounded scan handles '
        'inhibited or ineligible interactions; 100 empty-registry calls matched the original. '
        'A standalone eligible-object vertical check matched '
        'six controlled separation, overlap and parent-relative cases. Its separate horizontal entry matched '
        'seven controlled rejection and continuation cases. A separate flag-update helper matched seven controlled '
        'cases, including object-only changes. The following descriptor check matched five controlled cases. '
        'A composed eligible-object path matched six controlled cases. A bounded registry scan matched six '
        'single-object cases and one two-object case. Its composition with grounded movement matched 97 '
        'empty-registry captures and five controlled active-object cases. Memory planning plus atomic full-frame '
        'RAM commits matched five active grounded frames, the composed airborne jump-frame driver matched 157 '
        'airborne jump frames (including five landings) across three jump captures, the running-state branch '
        'dispatcher matched 247 ticks across four captures, and the surrounding state-transition handlers (animation '
        'select/init, running/jump/turn entries, turn dispatch, landing-to-idle handoff, and idle branch dispatch) '
        'matched 24 animation setups and all captured state transitions across four captures (including six landing recovery '
        'entries), while the complete 16-opcode animation bytecode VM and secondary position restore matched '
        '400 primary VM frames, 240 secondary VM frames, 512 draw positions, 19 jumps, 42 conditional branches, '
        '54 long writes, 418 gated writes, 400 clock steps, 343 consume steps, and 398 secondary position '
        'restorations across four captures, and the outer player frame continuations, secondary track/posture '
        'dispatcher, landing/idle entries, and post-frame prelude matched 247 running frames, 157 jump frames, '
        'two turn frames (including carry completion to running), six landing entries, 240 secondary track steps, '
        '54 jump secondary track ticks (18 per jump capture across the 6 observed scripts), 400 post-frame preludes, '
        'and 398 upper-body idle ticks, closing contiguous P1 0x092174..0x094099 (7,974 bytes: player query/HUD/aim/melee-eligibility/grenade-child API, weapon/ammo/grenade/food/diet/mummy-cure/invuln/victory pickup API + tables, stage-transition/weapon-ammo/slot utilities, input/airborne wrapper, full player spawn/vehicle-spawn/parachute/drop-spawn state machine, mummy transform and full mummy state machine, transform, stand-up/idle specials, idle continuation, special melee, crouch state machine, jump, and fall entry), '
        'P1 0x09409E..0x095FCB (7,982 bytes: turn, special walk, running, full death/drowning/blink/despawn state machine, '
        'vehicle ride/exit/eject-arc/leap/drop handlers, post-frame, upper posture/idle/fidget/melee/grenade/fire/special-fire/weapon/laser/HMG/sweep/aim, '
        'hit-sound dispatch, and full handgun/HMG/laser/shotgun/rocket/flame/grenade projectile spawners + muzzle tables), '
        'and P1 0x095FCE..0x097569 (5,532 bytes: special grenade spawner, eject canopy, Fio glasses physics, all four player FX actors + embedded scripts/tables completing the Player Object Module, the complete Stage Layer manager, dynamic camera scroll streamer, VRAM strip/rect clearers, and 32-column unrolled LSPC SCB4/SCB3 emitter, seamlessly joining terrain_bounds and terrain_grid_lookup), P1 0x09756E..0x097E07 (2,202 bytes: terrain shape filters, horizontal/vertical terrain shapes, surface orientation, and velocity projection), P1 0x0982E2..0x098C0F (2,350 bytes: terrain collision driver, surface point queries, multi-step floor-snap core, 8-slot dynamic terrain registry lifecycle, and dynamic lookup), P1 0x098C14..0x098C49 (interaction inhibit control), P1 0x099D74..0x09A3C9 (1,622 bytes: player collision prep/status/handoff, grounded collision, rollback, floor snap, spawn floor search, ledge/segment/wall/floor/point/dual-pass terrain probes, child placement, parent watcher, and vector-to-angle), P1 0x000800..0x000ED1 (1,746 bytes: dual-credit/soft-dip init, Neo Geo USER entry, PLAYER_START, slot transition matrix, COIN_SOUND, DEMO_END, MVS bootleg warning halt + palette/text tables, and LSPC auto-anim/overlap/sort/active-mask helpers), P1 0x000EDC..0x0038AD (10,706 continuous bytes spanning VBlank/HBlank/Timer IRQs, Fix-layer clearer, English/Japanese Soft-DIP configs + timer/credit queries, frame scheduler, VBlank game tick 0x001450, root frame actor loop, debug HUD, complete pause/single-step state machine, complete SNK developer debug pause menu + Stage Select/Test Stage/Debug DIP submenus, root actor table, core actor pool, credit HUD/BIOS check, Z80 sound queue/controls, LSPC sprite-config pool, animation VM, hit-flash/palette tint, motion nodes, offscreen culling, flip toggles, player targeting, AI front/angle/distance helpers, interaction_inhibit_jump, and debug player coords HUD + "1P2P" labels), P1 0x078B98..0x0861B5 (54,814 continuous bytes: complete Fix-layer ASCII/hex/decimal/escaped-string/printf/Japanese & accented multi-bank font engine, stacked menu UI engine — cursor arrow, 9-slice border/box & item renderers, occlusion clipper, window stack push/reset/close, frame tick animator/input dispatcher — plus 16x16 LSPC V-shrink/fade LUT, 32-bit midpoint quicksort, complete LSPC sprite render-list/layer/metasprite/sort/pre-VBlank SCB1/VBlank SCB1-4 engine & actor wrappers, and complete Neo Geo palette engine), plus P2 PRNG + atan2 0x1E0050..0x1E059F (with log/atan tables 0x1E0306..0x1E0505). '
        'Six controlled post-frame counter cases and six activation cases matched, as did six same-frame '
        'compositions. Six controlled spawn-decision cases and one allocator/child/callback handoff matched. '
        'A bounded work-RAM allocation and child-field write matched that successful original allocation; '
        'The first child-flag callback and its composition with allocation matched one captured '
        'register and byte write. The second child-motion callback matched one captured set of '
        'motion fields and its parent pointer. The bounded allocation and both callbacks, composed, '
        'matched one capture using recorded input fields. The subsequent four-row transition-table '
        'selection matched six controlled MAME cases and has synthetic tests for all 16 cells; '
        'its four bounded dispatch branches each matched a controlled case, including work-RAM application. Six controlled '
        'post-frame timer cases matched original actor fields, including work-RAM application, and six slot/status cases matched '
        'the selected addresses and resulting fields. Six controlled signed-bound cases matched '
        'the resulting actor fields and handler; two controlled transition-mask cases matched their '
        'register and actor bytes, with both helper-calling work-RAM transitions matched; six controlled external-result cases matched '
        'the following decision. '
        'Full idle/upper gameplay wiring '
        'remains open.</p><div class="legend">')
    return result


TEMPLATE = r'''<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="color-scheme" content="dark light">
<title>MS2EX · Reconstruction progress</title>
<style>
:root{--bg:#101817;--panel:#182522;--line:#34443d;--muted:#aabbb0;--ink:#eff5e9;--gold:#f3c967;--green:#a7d895;--blue:#9ccbd1;--body:#cbd7cd;--dark:#101817;font-family:Inter,Segoe UI,system-ui,sans-serif;scroll-behavior:smooth}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);line-height:1.55}a{color:var(--gold);text-decoration-thickness:1px;text-underline-offset:4px}a:hover{color:#ffe5a0}button,input,select{font:inherit}code,.mono{font-family:Consolas,monospace}code{overflow-wrap:anywhere}.wrap{width:min(1180px,calc(100% - 48px));margin:auto}.top{border-bottom:1px solid var(--line);background:#13201d}.top-inner{min-height:66px;display:flex;align-items:center;justify-content:space-between;gap:24px}.brand{font-weight:800;letter-spacing:.04em;font-size:.9rem;color:var(--ink);text-decoration:none}.brand span{color:var(--gold)}nav{display:flex;gap:22px;flex-wrap:wrap}nav a{font-size:.78rem;color:var(--muted);text-decoration:none}.hero{padding:64px 0 46px;display:grid;grid-template-columns:1.5fr 1fr;gap:55px;align-items:end}.eyebrow{text-transform:uppercase;letter-spacing:.16em;font-size:.69rem;font-weight:800;color:var(--green);margin:0 0 14px}.hero h1{font-size:clamp(2.5rem,6vw,5rem);line-height:1.02;letter-spacing:-.045em;margin:0 0 22px;max-width:12ch}.hero h1 em{color:var(--gold);font-style:normal}.lead{color:var(--body);font-size:1.05rem;max-width:62ch;margin:0}.status{border-left:3px solid var(--gold);padding:6px 0 6px 22px}.status strong{display:block;color:var(--gold);font-size:1.12rem;margin-bottom:8px}.status p{color:var(--body);margin:0;font-size:.91rem}.metrics{display:grid;grid-template-columns:repeat(4,1fr);border:1px solid var(--line);background:#15211e}.metric{padding:23px 25px;min-width:0}.metric+.metric{border-left:1px solid var(--line)}.metric strong{display:block;font-size:2rem;line-height:1.1;letter-spacing:-.04em}.metric span{display:block;color:var(--muted);font-size:.77rem;margin-top:8px}.note{color:var(--muted);font-size:.8rem;max-width:90ch;margin:15px 0 0}.section{padding:72px 0;border-bottom:1px solid var(--line)}.section-head{display:flex;justify-content:space-between;align-items:end;gap:28px;margin-bottom:25px}.section h2{font-size:clamp(1.7rem,3vw,2.5rem);letter-spacing:-.035em;line-height:1.15;margin:0}.section-head p{color:var(--muted);max-width:51ch;font-size:.9rem;margin:0}.cards{display:grid;grid-template-columns:repeat(3,1fr);gap:12px}.card{border:1px solid var(--line);background:var(--panel);padding:24px;min-width:0}.card .label{font-size:.67rem;font-weight:800;text-transform:uppercase;letter-spacing:.12em;color:var(--green)}.card.partial .label{color:var(--gold)}.card.pending .label{color:var(--blue)}.card h3{font-size:1.02rem;margin:13px 0 9px}.card p{color:var(--body);font-size:.85rem;margin:0}.card p+p{margin-top:12px}.card b{color:var(--ink)}.next-grid{display:grid;grid-template-columns:1fr 1fr;gap:28px}.next-intro{color:var(--body);max-width:53ch;margin:0}.steps{counter-reset:steps;display:grid;gap:0}.step{counter-increment:steps;position:relative;padding:0 0 23px 52px;border-left:1px solid var(--line);margin-left:15px}.step:last-child{padding-bottom:0;border-left-color:transparent}.step:before{content:counter(steps,decimal-leading-zero);position:absolute;left:-16px;top:0;background:var(--bg);color:var(--gold);font:700 .75rem Consolas,monospace;padding:4px 0}.step h3{font-size:.96rem;margin:0 0 5px}.step p{color:var(--body);font-size:.85rem;margin:0}.proof{display:grid;grid-template-columns:repeat(3,1fr);gap:12px}.proof .card strong{display:block;color:var(--gold);font-size:1.7rem;line-height:1.2}.proof .card p{margin-top:12px}.legend{display:grid;grid-template-columns:repeat(3,1fr);gap:18px;margin-top:22px}.legend h3{font-size:.85rem;margin:0 0 7px}.legend p{font-size:.8rem;color:var(--muted);margin:0}.filter{display:flex;gap:10px;align-items:end;flex-wrap:wrap;margin:22px 0}.filter label{display:grid;gap:5px;font-size:.75rem;color:var(--muted)}input,select{background:#0f1916;border:1px solid #52675a;color:var(--ink);padding:10px 12px;border-radius:2px;min-height:42px}input{width:min(350px,70vw)}.table-wrap{overflow-x:auto;border:1px solid var(--line)}table{border-collapse:collapse;width:100%;min-width:760px;text-align:left;font-size:.78rem}th{background:#22322c;color:var(--muted);font-size:.68rem;letter-spacing:.06em;text-transform:uppercase}th,td{padding:11px 13px;border-bottom:1px solid var(--line);vertical-align:top}tbody tr:last-child td{border-bottom:0}tbody tr:hover{background:#21302a}.evidence{white-space:nowrap}.hash{color:var(--muted)}details{margin-top:20px;border:1px solid var(--line);background:#15211e;padding:15px 18px}summary{cursor:pointer;font-weight:700;color:var(--ink)}details .table-wrap{margin-top:16px}.sources{display:grid;grid-template-columns:repeat(3,1fr);gap:16px}.sources a{display:block;font-weight:700}.sources p{font-size:.8rem;color:var(--muted);margin:5px 0}.footer{padding:30px 0 45px;color:var(--muted);font-size:.76rem}.footer code{color:var(--body)}[hidden]{display:none!important}@media(max-width:850px){.hero{grid-template-columns:1fr;gap:28px;padding-top:45px}.cards,.proof{grid-template-columns:repeat(2,1fr)}.metrics{grid-template-columns:repeat(2,1fr)}.metric:nth-child(3){border-left:0;border-top:1px solid var(--line)}.metric:nth-child(4){border-top:1px solid var(--line)}.section-head{display:block}.section-head p{margin-top:12px}.next-grid{grid-template-columns:1fr}.legend,.sources{grid-template-columns:1fr}.section{padding:52px 0}}@media(max-width:520px){.wrap{width:calc(100% - 30px)}.top-inner{align-items:flex-start;flex-direction:column;padding:16px 0;gap:12px}nav{gap:14px}.hero h1{font-size:2.65rem}.cards,.proof{grid-template-columns:1fr}.metric{padding:18px 15px}.metric strong{font-size:1.65rem}.section{padding:42px 0}}
</style>
</head>
<body>
<header class="top"><div class="wrap top-inner"><a class="brand" href="#top">MSLUG<span> / </span>WIN</a><nav aria-label="Report sections"><a href="#status">Status</a><a href="#next">What's next</a><a href="#evidence">Evidence</a><a href="#inventory">Inventory</a><a href="#sources">Sources</a></nav></div></header>
<main id="top" class="wrap">
<section class="hero" aria-labelledby="title"><div><p class="eyebrow">Project report · ROM-led reconstruction</p><h1 id="title">Building the game <em>back up.</em></h1><p class="lead">A native Windows reconstruction of Metal Slug 2, developed from the original ROM data and checked against the original game. This report shows what is implemented, what the evidence covers and what comes next.</p></div><aside class="status"><p class="eyebrow">Current state</p><strong>Playable development build</strong><p>The Windows build plays from the title through all six missions and the ending, with sound and with the original's slowdown.</p></aside></section>
<div class="metrics" aria-label="Audited reconstruction counts"><div class="metric"><strong>@@IMPLEMENTED@@</strong><span>fingerprinted spans with native implementations</span></div><div class="metric"><strong>@@OBSERVED@@</strong><span>spans with at least one reference comparison</span></div><div class="metric"><strong>@@SYNTHETIC@@</strong><span>spans with static and synthetic evidence only</span></div><div class="metric"><strong>@@BYTES@@</strong><span>unique P1 bytes in implemented span ranges</span></div></div>
<p class="note">These are evidence and fingerprint counts, not a percentage of the game completed or a count of fully translated instructions. Spans can overlap, contain bounded implementations or include paths still unimplemented. Observations apply only to the documented inputs and outputs. The project uses the owner's ROM and native C++ reconstruction; MAME is used externally for reference checks, with no emulator embedded in the game.</p>
<section id="status" class="section"><div class="section-head"><div><p class="eyebrow">Where things stand</p><h2>Subsystems at a glance</h2></div><p>Recorded sessions of every mission were compared with the original in MAME at every logic frame. Native play starts again from the original's state at least every 60 frames. The handoff lists the runs and what they leave out.</p></div><div class="cards">
<article class="card"><span class="label">Working · compared with MAME</span><h3>Startup &amp; credits</h3><p>Native play starts like the machine. The hardware test, the logo and the first attract loop match from power-on without setting native play back. Title, coins, credits, 1P and 2P Start, continues, game over, name entry and the return to the attract sequence match the original.</p></article>
<article class="card"><span class="label">Working · compared with MAME</span><h3>Scene &amp; sprites</h3><p>The renderer reproduces the captured pictures pixel by pixel. The random wobble of the heat shimmer depends on 68000 timing and is not reproduced.</p></article>
<article class="card"><span class="label">Working · compared with MAME</span><h3>Movement &amp; collision</h3><p>Players, vehicles, terrain and moving platforms run through the translated routines in every mission.</p></article>
<article class="card partial"><span class="label">Working · compared with MAME</span><h3>Sound</h3><p>The Z80 sound driver is translated and matches every register write of recordings that play all songs and effects. A native YM2610 turns them into sound. Automated work stays silent. Test with tools/check_sound_driver.py.</p></article>
<article class="card"><span class="label">Working</span><h3>Interactive game loop</h3><p>Logic frames take as many display periods as the original needed. In long games that the measurements had not seen, 81 to 99 % of the frames agreed. The costs are measured averages, not cycle counts.</p></article>
<article class="card"><span class="label">Working · compared with MAME</span><h3>Combat &amp; the rest of the game</h3><p>Everything the stage, camera and animation scripts reach is native, among it every enemy, boss, vehicle and ending. The later missions were drafted by a generator from the disassembly and compared state by state.</p></article>
</div></section>
<section id="next" class="section"><div class="section-head"><div><p class="eyebrow">The route forward</p><h2>What happens next</h2></div><p>These are goals, not a date estimate. Each step requires tracing the original behavior and checking the native result.</p></div><div class="next-grid"><div><p class="next-intro">The game plays through. What is left is exactness of timing, portability and the additions on top.</p></div><div class="steps"><div class="step"><h3>Exact timing</h3><p>Replace the measured averages of the slowdown model by cycle counts from the original instructions.</p></div><div class="step"><h3>Small hardware</h3><p>Remove the remaining frame-path allocations and measure the core on an RP2350.</p></div><div class="step"><h3>Other platforms</h3><p>Build with GCC and Clang and run the SDL3 backend on Linux and macOS.</p></div><div class="step"><h3>Enhancements</h3><p>Mods, movement at the screen’s refresh rate, a wide picture and two players over the network are there, all outside the accurate mode and off by default. Enemies that know the wide picture would be a mode of their own.</p></div></div></div></section>
<section id="evidence" class="section"><div class="section-head"><div><p class="eyebrow">What has been checked</p><h2>Evidence, in context</h2></div><p>A match applies to the captured scenario and compared fields, not to every path or the whole game.</p></div><div class="proof"><article class="card"><strong>4,096 / 4,096</strong><p>Terrain-grid bytes reproduced by the documented opening clear, ROM uploads and actor overlays.</p></article><article class="card"><strong>342</strong><p>Single-object collision driver returns matched across five captured movement scenarios. No-object and secondary-object paths each have one controlled comparison.</p></article><article class="card"><strong>100</strong><p>Grid-backed surface probes matched for one built-in object. Controlled scans matched built-in discovery and dynamic-object surface scans. A controlled ground scan matched built-in and dynamic discovery, tie retention and an injected object’s carried flags. Full driver integration remains open.</p></article></div><div class="legend"><div><h3>Reference-observed</h3><p>At least one documented input and output comparison with the original. Some cases deliberately inject controlled states.</p></div><div><h3>Static and synthetic</h3><p>Reconstructed from fingerprinted ROM instructions and checked with native tests or in single controlled comparisons with MAME, not in an uninterrupted session.</p></div><div><h3>Reference only</h3><p>Fingerprint used as provenance for an observation or renderer correction. It is excluded from implemented-span totals.</p></div></div></section>
<section id="inventory" class="section"><div class="section-head"><div><p class="eyebrow">The ledger</p><h2>Fingerprinted routines</h2></div><p>Search by name or address, or filter by evidence. Hash prefixes identify the audited ROM bytes; hover for the full SHA-256.</p></div><div class="filter"><label>Search routines<input id="search" type="search" placeholder="Name or P1 address" autocomplete="off"></label><label>Evidence<select id="evidence-filter"><option value="">All evidence</option><option>Reference-observed</option><option>Static and synthetic</option><option>Reference only</option></select></label><span class="note" id="row-count" aria-live="polite"></span></div><div class="table-wrap"><table><thead><tr><th scope="col">Fingerprint</th><th scope="col">P1 range · inclusive</th><th scope="col">Bytes</th><th scope="col">Evidence</th><th scope="col">SHA-256</th></tr></thead><tbody id="routine-rows">
@@ROUTINE_ROWS@@
</tbody></table></div><p class="note">The table includes @@REFERENCE_ONLY@@ reference-only routine fingerprint in addition to the @@IMPLEMENTED@@ implementation-associated spans. The byte ranges of separate rows can overlap.</p>
<details><summary>ROM data fingerprints · @@DATA_COUNT@@ ranges / @@DATA_BYTES@@ bytes</summary><p class="note">These are inventoried separately from routine spans. They include reference-only ranges as well as observed data.</p><div class="table-wrap"><table><thead><tr><th scope="col">Data fingerprint</th><th scope="col">P1 range · inclusive</th><th scope="col">Bytes</th><th scope="col">Evidence</th><th scope="col">SHA-256</th></tr></thead><tbody>
@@DATA_ROWS@@
</tbody></table></div></details><details><summary>P2 fingerprints</summary><p class="note">P2 routines and data are tracked separately from the P1 counts above.</p><div class="table-wrap"><table><thead><tr><th scope="col">Fingerprint</th><th scope="col">P2 range · inclusive</th><th scope="col">Bytes</th><th scope="col">Evidence</th><th scope="col">SHA-256</th></tr></thead><tbody>
@@P2_ROWS@@
</tbody></table></div></details><details><summary>Sound driver fingerprints (M1)</summary><p class="note">Routines and data of the Z80 sound driver, tracked separately from the P1 counts above.</p><div class="table-wrap"><table><thead><tr><th scope="col">Fingerprint</th><th scope="col">M1 range · inclusive</th><th scope="col">Bytes</th><th scope="col">Evidence</th><th scope="col">SHA-256</th></tr></thead><tbody>
@@M1_ROWS@@
</tbody></table></div></details></section>
<section id="sources" class="section"><div class="section-head"><div><p class="eyebrow">More detail</p><h2>Source documentation</h2></div><p>These files live alongside this report in the project workspace.</p></div><div class="sources"><div><a href="../docs/runtime-plan.md">Runtime plan &amp; milestones →</a><p>Subsystem status, exit criteria and upcoming reconstruction work.</p></div><div><a href="../docs/reconstruction.md">Detailed reconstruction notes →</a><p>ROM spans, native contracts, assumptions and reference evidence.</p></div><div><a href="../docs/reconstruction-progress.md">Generated inventory →</a><p>Audited span and data ledger in Markdown.</p></div></div></section>
</main><footer class="footer"><div class="wrap">Counts and ledger rows are generated from the audit inventory. Status and roadmap text are maintained in the report generator and should be reviewed when the project changes. Refresh this offline snapshot with <code>python tools/generate_progress_html.py</code>. Automated reference runs are silent.</div></footer>
<script>
(()=>{const search=document.getElementById('search'),filter=document.getElementById('evidence-filter'),rows=[...document.querySelectorAll('#routine-rows tr')],count=document.getElementById('row-count');function update(){const q=search.value.trim().toLowerCase(),e=filter.value;let visible=0;for(const row of rows){const show=(!q||row.textContent.toLowerCase().includes(q))&&(!e||row.dataset.evidence===e);row.hidden=!show;if(show)visible++}count.textContent=`${visible} of ${rows.length} shown`}search.addEventListener('input',update);filter.addEventListener('change',update);update()})();
</script></body></html>
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="fail if the HTML report is stale")
    args = parser.parse_args()
    report = render()
    if args.check:
        if not REPORT.exists() or REPORT.read_text(encoding="utf-8") != report:
            parser.exit(1, "HTML report is stale; run python tools/generate_progress_html.py\n")
        print("HTML progress report is current")
    else:
        REPORT.write_text(report, encoding="utf-8", newline="\n")
        print(f"Wrote {REPORT}")


if __name__ == "__main__":
    main()
