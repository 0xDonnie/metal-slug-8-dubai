#!/usr/bin/env python3
"""Record or replay a disposable, silent Mission 1 MAME reference session."""
import argparse
import contextlib
import csv
import datetime
import hashlib
import json
import os
import shutil
from pathlib import Path
import subprocess
import tempfile
import zipfile

from audit_recomp import ROOT, audit, audit_mame_archive, audit_p2
from reference_environment import clean_reference_environment

# MAME is only needed for comparisons with the original: --mame and --rompath, these variables, or a `mame` in the PATH.
DEFAULT_MAME = Path(os.environ.get("MSLUG_MAME") or shutil.which("mame") or r"D:\ROMs\mame0273\mame.exe")
DEFAULT_ROMS = Path(os.environ.get("MSLUG_MAME_ROMS") or DEFAULT_MAME.parent / "roms")


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def validate_capture_identity(metadata,identity,session):
    if any(metadata.get(k)!=identity[k] for k in ("p1_sha256","p2_sha256","bios_archive_sha256","mame_exe_sha256")):
        raise ValueError("MAME, program ROMs or BIOS differ from recording; refusing incompatible replay")
    if metadata.get("input_sha256") and metadata["input_sha256"]!=sha(session/"mission1.inp"):
        raise ValueError("Input recording differs from the completed recording's hash")
    if metadata.get("recorded_frames_sha256") and metadata["recorded_frames_sha256"]!=sha(session/"record/frames.csv"):
        raise ValueError("Recorded frame trace differs from the completed recording's hash")


def check_roms(roms):
    p1=ROOT/"ROM/extracted/241-p1.be.bin"
    p2=ROOT/"ROM/extracted/241-p2.be.bin"
    # Keep the audit summary without flooding the launcher's console.
    with open(ROOT/"build/mission_capture_audit.log","w",encoding="utf-8") as log, contextlib.redirect_stdout(log):
        audit(p1)
        audit_p2(p2)
    archive=roms/"mslug2.zip"
    audit_mame_archive(archive)
    with zipfile.ZipFile(archive) as zf: raw=zf.read("241-p2.sp2")
    if len(raw)%2: raise ValueError("Invalid P2 ROM length")
    swapped=bytearray(len(raw)); swapped[0::2],swapped[1::2]=raw[1::2],raw[0::2]
    if hashlib.sha256(swapped).hexdigest()!=sha(p2): raise ValueError("MAME P2 does not match extracted P2")
    bios=roms/"neogeo.zip"
    if not bios.is_file(): raise FileNotFoundError(f"Missing Neo Geo BIOS archive: {bios}")
    return {"p1_sha256":sha(p1),"p2_sha256":sha(p2),"bios_archive_sha256":sha(bios)}


def launch(mame,roms,session,mode,*,headless=False,seconds=None,smoke=False,trace_parent_flags=False,trace_stage_coordinates=False,trace_parent_motion=False,trace_stage_rebase=False,trace_motion_refresh=False,trace_object_frame=False,trace_input_frames=False,trace_stage_latch=False,trace_sprite_stage=False,trace_sprite_flush=False,trace_root_render=False,trace_frame_wait=False,trace_vblank_tick=None,trace_raster_shimmer=None,trace_irq_vblank=None,trace_stage_scroll=None,trace_stage_camera=None,trace_camera_script=None,trace_camera_drive=None,trace_dynamic_slots=False,trace_player_input=False,trace_player_hud=False,trace_mission_frame=False,trace_actor_census=False,trace_event_script=False,trace_actor_dispatch=None,trace_terrain_entry=False,trace_frame_lockstep=None):
    capture=session/("record" if mode=="record" else "replay")
    if mode=="replay" and capture.exists():
        capture=session/("replay_"+datetime.datetime.now().strftime("%Y%m%d_%H%M%S_%f"))
    if capture.exists(): raise FileExistsError(f"Capture directory already exists: {capture}")
    capture.mkdir(parents=True)
    for name in ("cfg","nvram","states","snapshots","home"):
        (capture/name).mkdir()
    inp=session/"mission1.inp"
    env=clean_reference_environment()
    env.update(MSLUG_CAPTURE_DIR=capture.as_posix(),MSLUG_CAPTURE_SNAPSHOT_INTERVAL="600")
    if smoke and mode=="record": env["MSLUG_CAPTURE_SMOKE"]="1"
    else: env.pop("MSLUG_CAPTURE_SMOKE",None)
    env.pop("MSLUG_CAPTURE_PARENT_FLAGS",None)
    if trace_parent_flags: env["MSLUG_CAPTURE_PARENT_FLAGS"]="1"
    env.pop("MSLUG_CAPTURE_STAGE_COORDINATES",None)
    if trace_stage_coordinates: env["MSLUG_CAPTURE_STAGE_COORDINATES"]="1"
    env.pop("MSLUG_CAPTURE_PARENT_MOTION",None)
    if trace_parent_motion: env["MSLUG_CAPTURE_PARENT_MOTION"]="1"
    env.pop("MSLUG_CAPTURE_PARENT_COORDINATES",None)
    env.pop("MSLUG_CAPTURE_STAGE_REBASE",None)
    if trace_stage_rebase: env["MSLUG_CAPTURE_STAGE_REBASE"]="1"
    env.pop("MSLUG_CAPTURE_MOTION_REFRESH",None)
    if trace_motion_refresh: env["MSLUG_CAPTURE_MOTION_REFRESH"]="1"
    env.pop("MSLUG_CAPTURE_OBJECT_FRAME",None)
    if trace_object_frame: env["MSLUG_CAPTURE_OBJECT_FRAME"]="1"
    env.pop("MSLUG_CAPTURE_INPUT_FRAMES",None)
    if trace_input_frames: env["MSLUG_CAPTURE_INPUT_FRAMES"]="1"
    env.pop("MSLUG_CAPTURE_STAGE_LATCH",None)
    if trace_stage_latch: env["MSLUG_CAPTURE_STAGE_LATCH"]="1"
    env.pop("MSLUG_CAPTURE_SPRITE_STAGE",None)
    if trace_sprite_stage: env["MSLUG_CAPTURE_SPRITE_STAGE"]="1"
    env.pop("MSLUG_CAPTURE_SPRITE_FLUSH",None)
    if trace_sprite_flush: env["MSLUG_CAPTURE_SPRITE_FLUSH"]="1"
    env.pop("MSLUG_CAPTURE_ROOT_RENDER",None)
    if trace_root_render: env["MSLUG_CAPTURE_ROOT_RENDER"]="1"
    env.pop("MSLUG_CAPTURE_FRAME_WAIT",None)
    if trace_frame_wait: env["MSLUG_CAPTURE_FRAME_WAIT"]="1"
    if trace_vblank_tick:
        env.update(MSLUG_CAPTURE_VBLANK_TICK="1",MSLUG_VBLANK_TICK_SCRIPT=str(ROOT/"tools/reference_vblank_game_tick.lua"),
                   MSLUG_VBLANK_TICK_EVERY=str(trace_vblank_tick["every"]),MSLUG_VBLANK_TICK_LIMIT=str(trace_vblank_tick["limit"]),
                   MSLUG_VBLANK_TICK_QUEUED="1" if trace_vblank_tick["queued"] else "0")
    if trace_terrain_entry:
        env.update(MSLUG_CAPTURE_TERRAIN_ENTRY="1",MSLUG_TERRAIN_ENTRY_SCRIPT=str(ROOT/"tools/reference_terrain_entry.lua"))
        for key in ("MSLUG_TERRAIN_ENTRY_EVERY","MSLUG_TERRAIN_ENTRY_LIMIT","MSLUG_TERRAIN_ENTRY_LIVENESS"):
            if os.environ.get(key): env[key]=os.environ[key]
    if trace_frame_lockstep:
        start,count=trace_frame_lockstep
        env.update(MSLUG_CAPTURE_FRAME_LOCKSTEP="1",MSLUG_FRAME_LOCKSTEP_SCRIPT=str(ROOT/"tools/reference_frame_lockstep.lua"),
                   MSLUG_LOCKSTEP_START=str(start),MSLUG_LOCKSTEP_COUNT=str(count))
    if trace_actor_dispatch:
        env.update(MSLUG_CAPTURE_ACTOR_DISPATCH="1",MSLUG_ACTOR_DISPATCH_SCRIPT=str(ROOT/"tools/reference_actor_dispatch.lua"),
                   MSLUG_DISPATCH_HANDLERS=trace_actor_dispatch)
        for key in ("MSLUG_DISPATCH_ENTRIES","MSLUG_DISPATCH_WORD","MSLUG_DISPATCH_EVERY","MSLUG_DISPATCH_LIMIT","MSLUG_DISPATCH_SPECIAL_LIMIT","MSLUG_DISPATCH_SKIP"):
            if os.environ.get(key): env[key]=os.environ[key]
    if trace_event_script:
        env.update(MSLUG_CAPTURE_EVENT_SCRIPT="1",MSLUG_EVENT_SCRIPT_SCRIPT=str(ROOT/"tools/reference_event_script.lua"))
    if trace_actor_census:
        env.update(MSLUG_CAPTURE_ACTOR_CENSUS="1",MSLUG_ACTOR_CENSUS_SCRIPT=str(ROOT/"tools/reference_actor_census.lua"))
    if trace_mission_frame:
        env.update(MSLUG_CAPTURE_MISSION_FRAME="1",MSLUG_MISSION_FRAME_SCRIPT=str(ROOT/"tools/reference_mission_frame.lua"))
    if trace_player_hud:
        env.update(MSLUG_CAPTURE_PLAYER_HUD="1",MSLUG_PLAYER_HUD_SCRIPT=str(ROOT/"tools/reference_player_hud.lua"))
    if trace_player_input:
        env.update(MSLUG_CAPTURE_PLAYER_INPUT="1",MSLUG_PLAYER_INPUT_SCRIPT=str(ROOT/"tools/reference_player_input.lua"))
    if trace_dynamic_slots:
        env.update(MSLUG_CAPTURE_DYNSLOT="1",MSLUG_DYNSLOT_SCRIPT=str(ROOT/"tools/reference_dynamic_terrain_slots.lua"))
    if trace_camera_drive:
        env.update(MSLUG_CAPTURE_CAMERA_DRIVE="1",MSLUG_DRIVE_SCRIPT=str(ROOT/"tools/reference_camera_drive.lua"),
                   MSLUG_DRIVE_EVERY=str(trace_camera_drive["every"]),MSLUG_DRIVE_LIMIT=str(trace_camera_drive["limit"]),
                   MSLUG_DRIVE_SPECIAL_LIMIT=str(trace_camera_drive["special_limit"]))
    if trace_camera_script:
        env.update(MSLUG_CAPTURE_CAMERA_SCRIPT="1",MSLUG_SCRIPT_SCRIPT=str(ROOT/"tools/reference_stage_camera_script.lua"),
                   MSLUG_SCRIPT_EVERY=str(trace_camera_script["every"]),MSLUG_SCRIPT_LIMIT=str(trace_camera_script["limit"]),
                   MSLUG_SCRIPT_SPECIAL_LIMIT=str(trace_camera_script["special_limit"]))
    if trace_stage_camera:
        env.update(MSLUG_CAPTURE_STAGE_CAMERA="1",MSLUG_CAMERA_SCRIPT=str(ROOT/"tools/reference_stage_camera.lua"),
                   MSLUG_CAMERA_EVERY=str(trace_stage_camera["every"]),MSLUG_CAMERA_LIMIT=str(trace_stage_camera["limit"]))
    if trace_stage_scroll:
        env.update(MSLUG_CAPTURE_STAGE_SCROLL="1",MSLUG_SCROLL_SCRIPT=str(ROOT/"tools/reference_stage_scroll.lua"),
                   MSLUG_SCROLL_EVERY=str(trace_stage_scroll["every"]),MSLUG_SCROLL_LIMIT=str(trace_stage_scroll["limit"]))
    if trace_irq_vblank:
        env.update(MSLUG_CAPTURE_IRQ_VBLANK="1",MSLUG_IRQ_SCRIPT=str(ROOT/"tools/reference_irq_vblank.lua"),
                   MSLUG_IRQ_EVERY=str(trace_irq_vblank["every"]),MSLUG_IRQ_LIMIT=str(trace_irq_vblank["limit"]),
                   MSLUG_IRQ_SHIMMER_EVERY=str(trace_irq_vblank["shimmer_every"]))
    if trace_raster_shimmer:
        env.update(MSLUG_CAPTURE_RASTER_SHIMMER="1",MSLUG_RASTER_SCRIPT=str(ROOT/"tools/reference_raster_shimmer.lua"),
                   MSLUG_RASTER_EVERY=str(trace_raster_shimmer["every"]),MSLUG_RASTER_LIMIT=str(trace_raster_shimmer["limit"]),
                   MSLUG_RASTER_TIMER_EVERY=str(trace_raster_shimmer["timer_every"]))
    cmd=[str(mame.resolve()),"mslug2","-noreadconfig","-rompath",str(roms.resolve()),
         "-cfg_directory",str(capture/"cfg"),"-nvram_directory",str(capture/"nvram"),
         "-state_directory",str(capture/"states"),"-homepath",str(capture/"home"),"-nonvram_save",
         "-input_directory",str(session),
         "-noautosave","-snapshot_directory",str(capture/"snapshots"),"-sound","none","-skip_gameinfo",
         "-autoboot_script",str(ROOT/"tools/record_mission1.lua"),"-autoboot_delay","0"]
    cmd += ["-record",inp.name] if mode=="record" else ["-playback",inp.name,"-exit_after_playback"]
    cmd += ["-video","none","-nothrottle"] if headless else ["-window","-video","gdi"]
    if seconds: cmd += ["-seconds_to_run",str(seconds)]
    manifest={"mode":mode,"lua_sha256":sha(ROOT/"tools/record_mission1.lua"),
              "input_sha256_before":sha(inp) if inp.is_file() else None,
              "trace_parent_flags":trace_parent_flags,"trace_stage_coordinates":trace_stage_coordinates,
              "trace_parent_motion":trace_parent_motion,"headless":headless,"exit_code":None}
    manifest_path=capture/"manifest.json"
    manifest["trace_stage_rebase"]=trace_stage_rebase
    manifest["trace_motion_refresh"]=trace_motion_refresh
    manifest["trace_object_frame"]=trace_object_frame
    manifest["trace_input_frames"]=trace_input_frames
    manifest["trace_stage_latch"]=trace_stage_latch
    manifest["trace_sprite_stage"]=trace_sprite_stage
    manifest["trace_sprite_flush"]=trace_sprite_flush
    manifest["trace_root_render"]=trace_root_render
    manifest["trace_frame_wait"]=trace_frame_wait
    manifest["trace_vblank_tick"]=trace_vblank_tick
    if trace_vblank_tick: manifest["vblank_tick_lua_sha256"]=sha(ROOT/"tools/reference_vblank_game_tick.lua")
    manifest["trace_raster_shimmer"]=trace_raster_shimmer
    manifest["trace_irq_vblank"]=trace_irq_vblank
    manifest["trace_stage_scroll"]=trace_stage_scroll
    manifest["trace_stage_camera"]=trace_stage_camera
    manifest["trace_camera_script"]=trace_camera_script
    manifest["trace_camera_drive"]=trace_camera_drive
    manifest["trace_dynamic_slots"]=trace_dynamic_slots
    manifest["trace_player_input"]=trace_player_input
    manifest["trace_player_hud"]=trace_player_hud
    manifest["trace_mission_frame"]=trace_mission_frame
    manifest["trace_actor_census"]=trace_actor_census
    manifest["trace_event_script"]=trace_event_script
    manifest["trace_actor_dispatch"]=trace_actor_dispatch
    if trace_actor_dispatch:
        manifest["actor_dispatch_options"]={key:env[key] for key in
            ("MSLUG_DISPATCH_ENTRIES","MSLUG_DISPATCH_WORD","MSLUG_DISPATCH_EVERY","MSLUG_DISPATCH_LIMIT",
             "MSLUG_DISPATCH_SPECIAL_LIMIT","MSLUG_DISPATCH_SKIP") if key in env}
    manifest["trace_terrain_entry"]=trace_terrain_entry
    manifest["trace_frame_lockstep"]=list(trace_frame_lockstep) if trace_frame_lockstep else None
    if trace_frame_lockstep: manifest["frame_lockstep_lua_sha256"]=sha(ROOT/"tools/reference_frame_lockstep.lua")
    if trace_terrain_entry: manifest["terrain_entry_lua_sha256"]=sha(ROOT/"tools/reference_terrain_entry.lua")
    if trace_actor_dispatch: manifest["actor_dispatch_lua_sha256"]=sha(ROOT/"tools/reference_actor_dispatch.lua")
    if trace_event_script: manifest["event_script_lua_sha256"]=sha(ROOT/"tools/reference_event_script.lua")
    if trace_actor_census: manifest["actor_census_lua_sha256"]=sha(ROOT/"tools/reference_actor_census.lua")
    if trace_mission_frame: manifest["mission_frame_lua_sha256"]=sha(ROOT/"tools/reference_mission_frame.lua")
    if trace_player_hud: manifest["player_hud_lua_sha256"]=sha(ROOT/"tools/reference_player_hud.lua")
    if trace_player_input: manifest["player_input_lua_sha256"]=sha(ROOT/"tools/reference_player_input.lua")
    if trace_dynamic_slots: manifest["dynamic_slots_lua_sha256"]=sha(ROOT/"tools/reference_dynamic_terrain_slots.lua")
    if trace_camera_drive: manifest["camera_drive_lua_sha256"]=sha(ROOT/"tools/reference_camera_drive.lua")
    if trace_camera_script: manifest["camera_script_lua_sha256"]=sha(ROOT/"tools/reference_stage_camera_script.lua")
    if trace_stage_camera: manifest["stage_camera_lua_sha256"]=sha(ROOT/"tools/reference_stage_camera.lua")
    if trace_stage_scroll: manifest["stage_scroll_lua_sha256"]=sha(ROOT/"tools/reference_stage_scroll.lua")
    if trace_irq_vblank: manifest["irq_vblank_lua_sha256"]=sha(ROOT/"tools/reference_irq_vblank.lua")
    if trace_raster_shimmer: manifest["raster_shimmer_lua_sha256"]=sha(ROOT/"tools/reference_raster_shimmer.lua")
    manifest_path.write_text(json.dumps(manifest,indent=2)+"\n",encoding="utf-8")
    print(f"Session: {session}",flush=True)
    if mode=="record" and not headless:
        print("MAME is silent. Play Mission 1, then press Escape to finish recording.",flush=True)
    with (capture/"mame.log").open("w",encoding="utf-8") as log:
        result=subprocess.run(cmd,cwd=capture,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=(900 if trace_vblank_tick or trace_raster_shimmer or trace_irq_vblank or trace_stage_scroll or trace_stage_camera or trace_camera_script or trace_camera_drive or trace_dynamic_slots or trace_player_input or trace_player_hud or trace_mission_frame or trace_event_script or trace_actor_dispatch or trace_terrain_entry or trace_frame_lockstep else 180) if headless else None)
    manifest["exit_code"]=result.returncode
    manifest["input_sha256_after"]=sha(inp) if inp.is_file() else None
    manifest_path.write_text(json.dumps(manifest,indent=2)+"\n",encoding="utf-8")
    if result.returncode: raise RuntimeError(f"MAME exited {result.returncode}; inspect {capture/'mame.log'}")
    trace=capture/"frames.csv"
    if not trace.is_file() or trace.stat().st_size<100: raise RuntimeError(f"Lua trace missing or empty; inspect {capture/'mame.log'}")
    if mode=="record" and (not inp.is_file() or inp.stat().st_size<100): raise RuntimeError(f"MAME input recording missing: {inp}")
    return capture


def compare_traces(session,replay_capture):
    with (session/"record/frames.csv").open(newline="",encoding="utf-8") as f: recorded=list(csv.DictReader(f))
    with (replay_capture/"frames.csv").open(newline="",encoding="utf-8") as f: replayed=list(csv.DictReader(f))
    common=min(len(recorded),len(replayed))
    if not common: raise ValueError("Record and replay must both contain frame data")
    mismatch=next((i for i in range(common) if recorded[i]!=replayed[i]),None)
    record_images={p.name:p for p in (session/"record").glob("frame_*.png")}
    replay_images={p.name:p for p in replay_capture.glob("frame_*.png")}
    shared_images=sorted(record_images.keys() & replay_images.keys())
    image_mismatches=[name for name in shared_images if sha(record_images[name])!=sha(replay_images[name])]
    summary={"recorded_frames":len(recorded),"replayed_frames":len(replayed),"compared_frames":common,
             "first_mismatch_frame":None if mismatch is None else mismatch+1,
             "missing_recorded_frames":max(0,len(recorded)-len(replayed)),
             "complete_recording_match":mismatch is None and len(replayed)>=len(recorded),
             "recorded_screenshots":len(record_images),"replayed_screenshots":len(replay_images),
             "shared_screenshots":len(shared_images),"screenshot_mismatches":image_mismatches,
             "record_only_screenshots":sorted(record_images.keys()-replay_images.keys()),
             "replay_only_screenshots":sorted(replay_images.keys()-record_images.keys()),
             "note":"A matching prefix does not guarantee future determinism; end-frame counts may differ."}
    (replay_capture/"comparison.json").write_text(json.dumps(summary,indent=2)+"\n",encoding="utf-8")
    print(f"Trace comparison: {common} shared frames, first mismatch: {summary['first_mismatch_frame']}, "
          f"missing recorded frames: {summary['missing_recorded_frames']}")
    print(f"Screenshots: {len(shared_images)} shared, {len(image_mismatches)} mismatched")
    return recorded,replayed,summary


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode",choices=("record","replay","smoke"))
    parser.add_argument("--mame",type=Path,default=DEFAULT_MAME)
    parser.add_argument("--rompath",type=Path,default=DEFAULT_ROMS)
    parser.add_argument("--session",type=Path,help="Recording directory, required for replay")
    parser.add_argument("--trace-parent-flags",action="store_true",help="passively trace parent flag copies during replay")
    parser.add_argument("--trace-stage-coordinates",action="store_true",help="passively trace stage coordinate additions during replay")
    parser.add_argument("--trace-parent-motion",action="store_true",help="passively trace parent-motion tail handoffs during replay")
    parser.add_argument("--trace-stage-rebase",action="store_true",help="passively trace stage-reference rebasing during replay")
    parser.add_argument("--trace-motion-refresh",action="store_true",help="passively trace selected work-RAM motion refreshes")
    parser.add_argument("--trace-object-frame",action="store_true",help="passively trace actor scheduler continuations")
    parser.add_argument("--trace-input-frames",action="store_true",help="capture input state at frame boundaries")
    parser.add_argument("--trace-stage-latch",action="store_true",help="passively trace four-layer scroll latching")
    parser.add_argument("--trace-sprite-stage",action="store_true",help="sample root sprite staging and video writes")
    parser.add_argument("--trace-sprite-flush",action="store_true",help="sample VBlank sprite flushes and video writes")
    parser.add_argument("--trace-root-render",action="store_true",help="sample root-frame palette through sprite handoff")
    parser.add_argument("--trace-frame-wait",action="store_true",help="sample frame VBlank flag polling")
    parser.add_argument("--trace-vblank-tick",action="store_true",help="sample complete VBlank game ticks (large mame.log)")
    parser.add_argument("--vblank-tick-every",type=int,default=97,help="sample every Nth VBlank tick")
    parser.add_argument("--vblank-tick-limit",type=int,default=60,help="maximum VBlank tick samples")
    parser.add_argument("--vblank-tick-queued",action="store_true",help="sample only ticks with queued continuations")
    parser.add_argument("--trace-raster-shimmer",action="store_true",help="sample raster shimmer callbacks (P1 0x0537EC/0x053A9E)")
    parser.add_argument("--raster-every",type=int,default=13,help="sample every Nth call of each raster callback")
    parser.add_argument("--trace-stage-scroll",action="store_true",help="sample four-layer scroll streaming (P1 0x09B3C6)")
    parser.add_argument("--trace-terrain-entry",action="store_true",help="sample calls of the terrain-collision entry 0x099D6A for check_terrain_entry.py (MSLUG_TERRAIN_ENTRY_EVERY / _LIMIT / _LIVENESS pass through)")
    parser.add_argument("--trace-actor-dispatch",metavar="HANDLERS",help="sample dispatches of these comma-separated hex handlers for check_actor_dispatch.py (MSLUG_DISPATCH_ENTRIES / _WORD / _EVERY / _LIMIT / _SPECIAL_LIMIT / _SKIP pass through)")
    parser.add_argument("--trace-frame-lockstep",metavar="START:COUNT",help="dump complete work RAM and the frame's external inputs at root wait boundaries START..START+COUNT-1 for check_frame_lockstep.py")
    parser.add_argument("--trace-event-script",action="store_true",help="sample event-script actor dispatches (P1 0x0906E0) for check_event_script.py")
    parser.add_argument("--trace-actor-census",action="store_true",help="count actors per handler address each frame for actor_census.py")
    parser.add_argument("--trace-mission-frame",action="store_true",help="sample the mission per-frame routine (P1 0x08F95C) for check_mission_frame.py")
    parser.add_argument("--trace-player-hud",action="store_true",help="sample the player HUD state tick (P1 0x05D974) for check_player_hud.py")
    parser.add_argument("--trace-player-input",action="store_true",help="sample the player input latch (P1 0x09F106) and actor category count (0x0906A4) for check_player_input.py")
    parser.add_argument("--trace-dynamic-slots",action="store_true",help="sample dynamic terrain slot tick/attach (P1 0x0989BC) for check_dynamic_terrain_slots.py")
    parser.add_argument("--trace-camera-drive",action="store_true",help="sample the player-follow camera driver (P1 0x08F980) for check_camera_drive.py")
    parser.add_argument("--drive-every",type=int,default=97,help="sample every Nth driver call whose script only holds a wait")
    parser.add_argument("--drive-limit",type=int,default=120,help="maximum driver calls to sample")
    parser.add_argument("--drive-special-limit",type=int,default=100,help="maximum driver calls whose script runs more than a held wait")
    parser.add_argument("--trace-camera-script",action="store_true",help="sample the camera script interpreter (P1 0x09B382) for check_camera_script.py")
    parser.add_argument("--script-every",type=int,default=97,help="sample every Nth camera script call that only holds a wait")
    parser.add_argument("--script-limit",type=int,default=120,help="maximum camera script calls to sample")
    parser.add_argument("--script-special-limit",type=int,default=100,help="maximum calls that run more than a held wait")
    parser.add_argument("--trace-stage-camera",action="store_true",help="sample the stage camera tick (P1 0x09B228) for check_stage_camera.py")
    parser.add_argument("--camera-every",type=int,default=11,help="sample every Nth ordinary camera tick")
    parser.add_argument("--camera-limit",type=int,default=80,help="maximum camera ticks to sample")
    parser.add_argument("--scroll-every",type=int,default=23,help="sample every Nth scroll call with a moving window")
    parser.add_argument("--scroll-limit",type=int,default=60,help="maximum scroll samples")
    parser.add_argument("--trace-irq-vblank",action="store_true",help="sample complete VBlank interrupts (P1 0x000EDE)")
    parser.add_argument("--irq-every",type=int,default=211,help="sample every Nth VBlank interrupt without the shimmer callback")
    parser.add_argument("--irq-shimmer-every",type=int,default=17,help="sample every Nth VBlank interrupt with the shimmer callback")
    parser.add_argument("--irq-limit",type=int,default=60,help="maximum VBlank interrupt samples")
    parser.add_argument("--raster-timer-every",type=int,default=701,help="sample every Nth raster timer callback")
    parser.add_argument("--raster-limit",type=int,default=40,help="maximum samples per raster callback")
    args=parser.parse_args()
    mame=args.mame.resolve(); roms=args.rompath.resolve()
    if not mame.is_file(): raise FileNotFoundError(mame)
    (ROOT/"build/mission1_recordings").mkdir(parents=True,exist_ok=True)
    identity=check_roms(roms)
    identity.update(mame_version=subprocess.run([str(mame),"-version"],capture_output=True,text=True,check=True).stdout.strip(),
                    mame_exe_sha256=sha(mame), rompath=str(roms), lua_sha256=sha(ROOT/"tools/record_mission1.lua"))
    if args.mode=="replay":
        if not args.session: parser.error("replay requires --session")
        session=args.session.resolve()
        metadata=json.loads((session/"metadata.json").read_text(encoding="utf-8"))
        validate_capture_identity(metadata,identity,session)
        replay=launch(mame,roms,session,"replay",headless=True,trace_parent_flags=args.trace_parent_flags,
                      trace_stage_coordinates=args.trace_stage_coordinates,trace_parent_motion=args.trace_parent_motion,
                      trace_stage_rebase=args.trace_stage_rebase,trace_motion_refresh=args.trace_motion_refresh,
                      trace_object_frame=args.trace_object_frame,trace_input_frames=args.trace_input_frames,
                      trace_stage_latch=args.trace_stage_latch,trace_sprite_stage=args.trace_sprite_stage,
                      trace_sprite_flush=args.trace_sprite_flush,trace_root_render=args.trace_root_render,
                      trace_frame_wait=args.trace_frame_wait,
                      trace_vblank_tick={"every":args.vblank_tick_every,"limit":args.vblank_tick_limit,
                                         "queued":args.vblank_tick_queued} if args.trace_vblank_tick else None,
                      trace_raster_shimmer={"every":args.raster_every,"timer_every":args.raster_timer_every,
                                            "limit":args.raster_limit} if args.trace_raster_shimmer else None,
                      trace_irq_vblank={"every":args.irq_every,"shimmer_every":args.irq_shimmer_every,
                                        "limit":args.irq_limit} if args.trace_irq_vblank else None,
                      trace_stage_scroll={"every":args.scroll_every,"limit":args.scroll_limit} if args.trace_stage_scroll else None,
                      trace_stage_camera={"every":args.camera_every,"limit":args.camera_limit} if args.trace_stage_camera else None,
                      trace_camera_script={"every":args.script_every,"limit":args.script_limit,"special_limit":args.script_special_limit} if args.trace_camera_script else None,
                      trace_camera_drive={"every":args.drive_every,"limit":args.drive_limit,"special_limit":args.drive_special_limit} if args.trace_camera_drive else None,
                      trace_dynamic_slots=args.trace_dynamic_slots,
                      trace_player_input=args.trace_player_input,
                      trace_player_hud=args.trace_player_hud,
                      trace_mission_frame=args.trace_mission_frame,
                      trace_actor_census=args.trace_actor_census,
                      trace_event_script=args.trace_event_script,
                      trace_actor_dispatch=args.trace_actor_dispatch,trace_terrain_entry=args.trace_terrain_entry,
                      trace_frame_lockstep=tuple(int(x) for x in args.trace_frame_lockstep.split(':')) if args.trace_frame_lockstep else None)
        compare_traces(session,replay)
        print(f"Replay finished: {replay}")
        return
    timestamp=datetime.datetime.now().strftime("%Y%m%d_%H%M%S_%f")
    session=ROOT/"build/mission1_recordings"/(("smoke_" if args.mode=="smoke" else "mission1_")+timestamp)
    session.mkdir()
    (session/"metadata.json").write_text(json.dumps(identity,indent=2)+"\n",encoding="utf-8")
    launch(mame,roms,session,"record",headless=args.mode=="smoke",seconds=45 if args.mode=="smoke" else None,
           smoke=args.mode=="smoke")
    identity["input_sha256"]=sha(session/"mission1.inp")
    identity["recorded_frames_sha256"]=sha(session/"record/frames.csv")
    (session/"metadata.json").write_text(json.dumps(identity,indent=2)+"\n",encoding="utf-8")
    if args.mode=="smoke":
        replay=launch(mame,roms,session,"replay",headless=True)
        recorded,replayed,comparison=compare_traces(session,replay)
        if (len(recorded)<1200 or abs(len(recorded)-len(replayed))>2 or not comparison["complete_recording_match"]
            or len({row["coin"] for row in recorded})<2 or len({row["start"] for row in recorded})<2
            or not comparison["shared_screenshots"] or comparison["screenshot_mismatches"]):
            raise RuntimeError(f"Record/replay smoke validation failed; inspect {session}")
        print(f"Smoke recording and replay complete: {session}")
    else:
        print(f"Recording complete: {session}")


if __name__=="__main__":
    main()
