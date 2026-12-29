-- Reference capture only. MAME's -record file is the authoritative input log.
-- The CSV is diagnostic and is not used to drive playback.
if _G.mslug_mission_capture then return end
_G.mslug_mission_capture=true

local output=assert(os.getenv("MSLUG_CAPTURE_DIR"),"MSLUG_CAPTURE_DIR is required"):gsub("\\","/")
local trace=assert(io.open(output.."/frames.csv","w"))
local ports=manager.machine.ioport.ports
local joy=assert(ports[':edge:joy:JOY1'])
local starts=assert(ports[':edge:joy:START'])
local coin=assert(ports[':AUDIO_COIN'])
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local input_map=assert(io.open(output.."/input_map.csv","w"))
input_map:write("port,field,mask,default\n")
for _,entry in ipairs({{":edge:joy:JOY1",joy},{":edge:joy:START",starts},{":AUDIO_COIN",coin}}) do
    for name,field in pairs(entry[2].fields) do
        local safe=tostring(name):gsub('"','""')
        input_map:write(string.format('"%s","%s",%08x,%08x\n',entry[1],safe,field.mask,field.defvalue))
    end
end
input_map:close()
local screen=manager.machine.screens[":screen"]
local snapshot_interval=tonumber(os.getenv("MSLUG_CAPTURE_SNAPSHOT_INTERVAL") or "600") or 600
local autoplay=os.getenv("MSLUG_CAPTURE_SMOKE")=="1"
local frame=0
if os.getenv("MSLUG_CAPTURE_VBLANK_TICK")=="1" then
    -- Passive VBlank game-tick sampling; its REFERENCE_VBLANK_TICK lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_VBLANK_TICK_SCRIPT"),"MSLUG_VBLANK_TICK_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_RASTER_SHIMMER")=="1" then
    -- Passive raster shimmer callback sampling; its REFERENCE_RASTER lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_RASTER_SCRIPT"),"MSLUG_RASTER_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_IRQ_VBLANK")=="1" then
    -- Passive VBlank interrupt sampling; its REFERENCE_IRQ_VBLANK lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_IRQ_SCRIPT"),"MSLUG_IRQ_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_TERRAIN_ENTRY")=="1" then
    -- Terrain-collision entry 0x099D6A sampling; REFERENCE_TERRAIN_ENTRY lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_TERRAIN_ENTRY_SCRIPT"),"MSLUG_TERRAIN_ENTRY_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_FRAME_LOCKSTEP")=="1" then
    -- Whole-frame lockstep boundaries (docs/runtime-plan.md, M1); LOCKSTEP lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_FRAME_LOCKSTEP_SCRIPT"),"MSLUG_FRAME_LOCKSTEP_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_ACTOR_DISPATCH")=="1" then
    -- Native actor handler dispatch sampling; REFERENCE_ACTOR_DISPATCH lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_ACTOR_DISPATCH_SCRIPT"),"MSLUG_ACTOR_DISPATCH_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_EVENT_SCRIPT")=="1" then
    -- Event-script actor dispatch sampling; REFERENCE_EVENT_SCRIPT lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_EVENT_SCRIPT_SCRIPT"),"MSLUG_EVENT_SCRIPT_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_ACTOR_CENSUS")=="1" then
    -- Per-frame actor handler census; ACTOR_CENSUS lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_ACTOR_CENSUS_SCRIPT"),"MSLUG_ACTOR_CENSUS_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_MISSION_FRAME")=="1" then
    -- Passive mission per-frame routine sampling; REFERENCE_MISSION_FRAME lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_MISSION_FRAME_SCRIPT"),"MSLUG_MISSION_FRAME_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_PLAYER_HUD")=="1" then
    -- Passive player HUD state tick sampling; REFERENCE_PLAYER_HUD lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_PLAYER_HUD_SCRIPT"),"MSLUG_PLAYER_HUD_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_PLAYER_INPUT")=="1" then
    -- Passive player input latch / actor category sampling; REFERENCE_PLAYER_INPUT lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_PLAYER_INPUT_SCRIPT"),"MSLUG_PLAYER_INPUT_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_DYNSLOT")=="1" then
    -- Passive dynamic terrain slot tick/attach sampling; its REFERENCE_DYNSLOT lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_DYNSLOT_SCRIPT"),"MSLUG_DYNSLOT_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_CAMERA_DRIVE")=="1" then
    -- Passive player-follow camera driver sampling; its REFERENCE_CAMERA_DRIVE lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_DRIVE_SCRIPT"),"MSLUG_DRIVE_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_CAMERA_SCRIPT")=="1" then
    -- Passive camera script interpreter sampling; its REFERENCE_CAMERA_SCRIPT lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_SCRIPT_SCRIPT"),"MSLUG_SCRIPT_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_STAGE_CAMERA")=="1" then
    -- Passive stage camera tick sampling; its REFERENCE_STAGE_CAMERA lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_CAMERA_SCRIPT"),"MSLUG_CAMERA_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_STAGE_SCROLL")=="1" then
    -- Passive four-layer scroll streaming sampling; its REFERENCE_STAGE_SCROLL lines go to mame.log.
    dofile(assert(os.getenv("MSLUG_SCROLL_SCRIPT"),"MSLUG_SCROLL_SCRIPT is required"))
end
if os.getenv("MSLUG_CAPTURE_FRAME_WAIT")=="1" then
    local log=assert(io.open(output.."/frame_wait.csv","w"))
    local handoff_log=assert(io.open(output.."/frame_wait_handoff.csv","w"))
    log:write("frame,before,after,next_pc\n"); log:flush()
    handoff_log:write("frame,flag_before,counter_before,flag_after,counter_after,copied_after,video,actor,before,root_before,palette_before\n"); handoff_log:flush()
    local pending=nil
    local handoff=nil
    local last={[-1]=-600,[-2]=-600}
    local ranges={{0x100088,1},{0x101096,14},{0x10651c,26},{0x106542,3},
        {0x10f000,5},{0x10fd82,1},{0x10fd94,1},{0x10fd9a,1},{0x10fdaf,1},{0x10fdb6,4}}
    local function snapshot_ranges(entries)
        local bytes={}
        for _,r in ipairs(entries) do
            for off=0,r[2]-1 do bytes[#bytes+1]=string.format("%02x",program:read_u8(r[1]+off)) end
        end
        return table.concat(bytes)
    end
    local function complete(next_pc)
        if pending and pending.after then
            log:write(string.format("%d,%02x,%02x,%06x\n",pending.frame,pending.before,pending.after,next_pc))
            log:flush()
            last[pending.key]=frame
            pending=nil
        end
    end
    _G.mslug_frame_wait_taps={}
    _G.mslug_frame_wait_taps[1]=program:install_read_tap(0x10008c,0x10008d,"frame_wait_read",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if pc<0x1650 or pc>0x1656 or mask~=0x00ff then return end
            complete(0x1650)
            local value=data & 0xff
            local key=(value & 0x80)~=0 and -1 or -2
            if frame-last[key]>=600 then pending={frame=frame,before=value,key=key} end
        end)
    _G.mslug_frame_wait_taps[2]=program:install_write_tap(0x10008c,0x10008d,"frame_wait_write",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if pending and pc==0x1658 and mask==0x00ff then pending.after=data & 0xff end
        end)
    _G.mslug_frame_wait_taps[3]=program:install_read_tap(0x10008a,0x10008b,"frame_wait_exit",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if pc>=0x1658 and pc<=0x165e and mask==0xff00 then
                if pending and pending.after then
                    local actor=cpu.state["A6"].value
                    if actor>=0x100000 and actor<=0x10ff90 and actor%2==0 then
                        local root=string.format("%04x%02x%02x%04x%02x%02x",program:read_u16(0x10000e),
                            program:read_u8(0x10008e),program:read_u8(0x10008f),program:read_u16(actor+0x6c),
                            program:read_u8(actor+0x6e),program:read_u8(0x105b0a))
                        handoff={frame=pending.frame,flags=pending.before,counter=(data>>8)&0xff,video={},
                            actor=actor,before=snapshot_ranges(ranges),root=root,
                            palette=snapshot_ranges({{0x10c21a,40}})}
                    end
                end
                complete(0x1658)
            end
        end)
    _G.mslug_frame_wait_taps[4]=program:install_write_tap(0x3c0000,0x3c0003,"frame_wait_handoff_video",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if not handoff or pc<0x1664 or pc>0x166e or mask~=0xffff then return end
            handoff.video[#handoff.video+1]=string.format("%06x:%04x",address,data&0xffff)
            if #handoff.video==2 then
                handoff_log:write(string.format("%d,%02x,%02x,%02x,%02x,%02x,%s,%08x,%s,%s,%s\n",handoff.frame,
                    handoff.flags,handoff.counter,program:read_u8(0x10008d),program:read_u8(0x10008a),
                    program:read_u8(0x10008b),table.concat(handoff.video,";"),handoff.actor,handoff.before,
                    handoff.root,handoff.palette))
                handoff_log:flush(); handoff=nil
            end
        end)
end
if os.getenv("MSLUG_CAPTURE_ROOT_RENDER")=="1" then
    local log=assert(io.open(output.."/root_render.csv","w"))
    local wait_log=assert(io.open(output.."/root_render_wait.csv","w"))
    log:write("frame,d0,d5,before,after,video,end_frame,palette_after,scene_before,flush_events,palette_bus\n"); log:flush()
    wait_log:write("root_frame,end_frame,before,after,video\n"); wait_log:flush()
    local suppress=false
    local pending=nil
    local wait_pending=nil
    local last_frame=-600
    local function snapshot()
        local out={}
        for i=0,65535 do out[#out+1]=string.format("%02x",program:read_u8(0x100000+i)) end
        return table.concat(out)
    end
    _G.mslug_root_render_taps={}
    _G.mslug_root_render_taps[1]=program:install_read_tap(0x10c22c,0x10c22d,"root_render_palette_entry",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or pending or (frame-last_frame<600 and not _G.mslug_force_root_render) or pc<0x82462 or pc>0x82468 then return end
            suppress=true
            if program:read_u32(cpu.state["SP"].value)==0x15c0 then
                pending={frame,nil,nil,snapshot(),{},nil,nil,{}, {}}
                _G.mslug_force_root_render=nil
            end
            suppress=false
        end)
    _G.mslug_root_render_taps[2]=program:install_read_tap(0x10f000,0x10f001,"root_render_scene_register",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if not suppress and pending and pc>=0x15d2 and pc<=0x15de then
                suppress=true
                pending[2]=cpu.state["D0"].value & 0xff
                pending[7]=snapshot()
                suppress=false
            end
        end)
    _G.mslug_root_render_taps[3]=program:install_read_tap(0x106656,0x106657,"root_render_stage_register",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if not suppress and pending and pc>=0x7ec2c and pc<=0x7ec3a then pending[3]=cpu.state["D5"].value & 0xff end
        end)
    _G.mslug_root_render_taps[4]=program:install_write_tap(0x3c0000,0x3c0005,"root_render_video",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or mask~=0xffff then return end
            if (pc>=0x15ba and pc<=0x15f6) or (pc>=0x7ec2c and pc<=0x7f9c4) then
                pending[5][#pending[5]+1]=string.format("%06x:%04x:2",address,data&0xffff)
            end
        end)
    _G.mslug_root_render_taps[5]=program:install_write_tap(0x3a0000,0x3a0011,"root_render_byte_video",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or mask~=0x00ff then return end
            if pc>=0x15de and pc<=0x15e6 and address==0x3a0010 then
                pending[5][#pending[5]+1]=string.format("3a0011:%02x:1",data&0xff)
            elseif pc>=0x15f0 and pc<=0x15f8 and address==0x3a0000 then
                pending[5][#pending[5]+1]=string.format("3a0001:%02x:1",data&0xff)
                suppress=true
                local after=snapshot()
                suppress=false
                if pending[2]~=nil and pending[3]~=nil then
                    wait_pending={root_frame=pending[1],before=after}
                    log:write(string.format("%d,%02x,%02x,%s,%s,%s,%d,%s,%s,%s,%s\n",pending[1],pending[2],pending[3],pending[4],after,
                        table.concat(pending[5],";"),frame,pending[6] or "",pending[7] or "",table.concat(pending[8],";"),table.concat(pending[9],";")))
                    log:flush(); last_frame=pending[1]
                end
                pending=nil
            end
        end)
    _G.mslug_root_render_taps[6]=program:install_read_tap(0x10f000,0x10ffff,"root_render_palette_return",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or pending[6] or (pc~=0x844d6 and pc~=0x8453c and pc~=0x845ae) or
                address~=cpu.state["SP"].value then return end
            suppress=true
            if program:read_u32(cpu.state["SP"].value)==0x15c0 then pending[6]=snapshot() end
            suppress=false
        end)
    _G.mslug_root_render_taps[7]=program:install_write_tap(0x10c246,0x10c247,"root_render_palette_flush_flag",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or pc<0x845ae or pc>0x85e2d or mask~=0x00ff then return end
            pending[8][#pending[8]+1]=string.format("%06x:%02x",pc,data&0xff)
        end)
    _G.mslug_root_render_taps[8]=program:install_write_tap(0x400000,0x401fff,"root_render_palette_bus",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or pc<0x845ae or pc>0x85e2d or mask~=0xffff then return end
            pending[9][#pending[9]+1]=string.format("%06x:%04x",address,data & 0xffff)
        end)
    _G.mslug_root_render_taps[9]=program:install_write_tap(0x3c0000,0x3c0001,"root_render_wait_video",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not wait_pending or pc~=0x1650 or mask~=0xffff then return end
            suppress=true
            local after=snapshot()
            suppress=false
            wait_log:write(string.format("%d,%d,%s,%s,%06x:%04x:2\n",wait_pending.root_frame,frame,
                wait_pending.before,after,address,data & 0xffff))
            wait_log:flush()
            wait_pending=nil
        end)
end
if os.getenv("MSLUG_CAPTURE_SPRITE_FLUSH")=="1" then
    local log=assert(io.open(output.."/sprite_flush.csv","w"))
    log:write("frame,d5,before,after,video\n"); log:flush()
    local suppress=false
    local pending=nil
    local last_frame=-300
    local function snapshot()
        local out={}
        for i=0,65535 do out[#out+1]=string.format("%02x",program:read_u8(0x100000+i)) end
        return table.concat(out)
    end
    _G.mslug_sprite_flush_taps={}
    _G.mslug_sprite_flush_taps[1]=program:install_read_tap(0x106656,0x106657,"sprite_flush_entry",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or pending or frame-last_frame<300 or pc<0x7f9c4 or pc>0x7f9d0 then return end
            suppress=true
            pending={frame,cpu.state["D5"].value & 0xff,snapshot(),{}}
            suppress=false
        end)
    _G.mslug_sprite_flush_taps[2]=program:install_write_tap(0x3c0000,0x3c0005,"sprite_flush_video",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or pc<0x7f9c4 or pc>0x808e0 or mask~=0xffff then return end
            pending[4][#pending[4]+1]=string.format("%06x:%04x",address,data&0xffff)
        end)
    _G.mslug_sprite_flush_taps[3]=program:install_read_tap(0x10f000,0x10ffff,"sprite_flush_return",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or (pc~=0x7f9e2 and pc~=0x808e0) or address~=cpu.state["SP"].value then return end
            suppress=true
            local after=snapshot()
            suppress=false
            log:write(string.format("%d,%02x,%s,%s,%s\n",pending[1],pending[2],pending[3],after,table.concat(pending[4],";")))
            log:flush(); last_frame=pending[1]; pending=nil
        end)
end
if os.getenv("MSLUG_CAPTURE_SPRITE_STAGE")=="1" then
    local log=assert(io.open(output.."/sprite_stage.csv","w"))
    log:write("frame,d5,before,after,video,scene_before,scene_frame\n"); log:flush()
    local handoff=assert(io.open(output.."/sprite_handoff.csv","w"))
    handoff:write("frame,d0,write,d0_full\n"); handoff:flush()
    local suppress=false
    local pending=nil
    local handoff_pending=nil
    local last_frame=-300
    _G.mslug_sprite_stage_last_frame=-300
    local function snapshot()
        local out={}
        for i=0,65535 do out[#out+1]=string.format("%02x",program:read_u8(0x100000+i)) end
        return table.concat(out)
    end
    _G.mslug_sprite_stage_taps={}
    _G.mslug_sprite_stage_taps[1]=program:install_read_tap(0x106656,0x106657,"sprite_stage_entry",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or pending or frame-last_frame<300 or pc<0x7ec2c or pc>0x7ec3a then return end
            suppress=true
            if program:read_u32(cpu.state["SP"].value)==0x15f0 then
                pending={frame,cpu.state["D5"].value & 0xff,snapshot(),{}}
            end
            suppress=false
        end)
    _G.mslug_sprite_stage_taps[2]=program:install_write_tap(0x3c0000,0x3c0005,"sprite_stage_video",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or pc<0x7ec2c or pc>0x7f9c4 or mask~=0xffff then return end
            pending[4][#pending[4]+1]=string.format("%06x:%04x",address,data&0xffff)
        end)
    _G.mslug_sprite_stage_taps[3]=program:install_read_tap(0x10f000,0x10ffff,"sprite_stage_return",
        function(address,data,mask)
            if suppress or not pending or cpu.state["PC"].value~=0x7f9c4 or address~=cpu.state["SP"].value then return end
            suppress=true
            local ret=program:read_u32(cpu.state["SP"].value)
            local after=ret==0x15f0 and snapshot() or nil
            suppress=false
            if after then
                handoff_pending={frame,cpu.state["D0"].value & 0xff,cpu.state["D0"].value & 0xffffffff}
                local scene=_G.mslug_sprite_scene_snapshot
                local scene_before=(scene and scene[1]<=pending[1] and pending[1]-scene[1]<=2) and scene[2] or ""
                local scene_frame=scene_before~="" and tostring(scene[1]) or ""
                log:write(string.format("%d,%02x,%s,%s,%s,%s,%s\n",pending[1],pending[2],pending[3],after,table.concat(pending[4],";"),scene_before,scene_frame))
                log:flush(); last_frame=pending[1]; _G.mslug_sprite_stage_last_frame=pending[1]; pending=nil
            end
        end)
    _G.mslug_sprite_stage_taps[4]=program:install_write_tap(0x3a0000,0x3a0001,"sprite_stage_handoff",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if not handoff_pending or pc<0x15f0 or pc>0x15f8 or mask~=0x00ff then return end
            handoff:write(string.format("%d,%02x,%02x,%08x\n",handoff_pending[1],handoff_pending[2],data&0xff,handoff_pending[3])); handoff:flush()
            handoff_pending=nil
        end)
end
if os.getenv("MSLUG_CAPTURE_STAGE_LATCH")=="1" then
    local log=assert(io.open(output.."/stage_latch.csv","w"))
    log:write("frame,inputs,outputs\n"); log:flush()
    local scene_log=assert(io.open(output.."/root_scene.csv","w"))
    scene_log:write("frame,debug,d0,inputs,shadow,outputs\n"); scene_log:flush()
    local layers={0x10c538,0x10d5be,0x10e644,0x10e6ca}
    local suppress=false
    local pending=nil
    local scene_pending=nil
    local function inputs()
        local parts={}
        for _,base in ipairs(layers) do
            parts[#parts+1]=string.format("%08x%08x%02x",program:read_u32(base+0x14),
                program:read_u32(base+0x18),program:read_u8(base+0x25))
        end
        return table.concat(parts)
    end
    local function outputs()
        local parts={}
        for _,base in ipairs(layers) do
            parts[#parts+1]=string.format("%04x%04x",program:read_u16(base+0x82),program:read_u16(base+0x84))
        end
        return table.concat(parts)
    end
    _G.mslug_stage_latch_taps={}
    _G.mslug_stage_latch_taps[1]=program:install_read_tap(0x10c54c,0x10c54d,"stage_latch_entry",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or pc<0x97038 or pc>0x9703e or cpu.state["A0"].value~=layers[1] then return end
            suppress=true
            if program:read_u32(cpu.state["SP"].value)==0x9ac2a then pending={frame,inputs()} end
            suppress=false
        end)
    _G.mslug_stage_latch_taps[2]=program:install_read_tap(0x10f000,0x10ffff,"stage_latch_last_return",
        function(address,data,mask)
            if suppress or not pending or cpu.state["PC"].value~=0x97058 or address~=cpu.state["SP"].value then return end
            suppress=true
            local ret=program:read_u32(cpu.state["SP"].value)
            local out=ret==0x9ac4e and outputs() or nil
            suppress=false
            if out then
                log:write(string.format("%d,%s,%s\n",pending[1],pending[2],out)); log:flush(); pending=nil
                if scene_pending then
                    scene_log:write(string.format("%d,%02x,%02x,%s,%s,%s\n",scene_pending[1],scene_pending[2],
                        scene_pending[3],scene_pending[4],scene_pending[5],out)); scene_log:flush(); scene_pending=nil
                end
            end
        end)
    _G.mslug_stage_latch_taps[3]=program:install_read_tap(0x10f000,0x10f001,"root_scene_entry",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or pc<0x15d2 or pc>0x15de then return end
            suppress=true
            scene_pending={frame,program:read_u8(0x10f000),cpu.state["D0"].value & 0xff,inputs(),"none"}
            if _G.mslug_sprite_stage_last_frame and frame-_G.mslug_sprite_stage_last_frame>=300 then
                local all={}
                for i=0,65535 do all[#all+1]=string.format("%02x",program:read_u8(0x100000+i)) end
                _G.mslug_sprite_scene_snapshot={frame,table.concat(all)}
            end
            suppress=false
        end)
    _G.mslug_stage_latch_taps[4]=program:install_write_tap(0x3a0010,0x3a0011,"root_scene_shadow_write",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not scene_pending or pc<0x15de or pc>0x15e6 then return end
            if mask==0x00ff then scene_pending[5]=string.format("%02x",data&0xff) end
        end)
end
local input_frame_log=nil
if os.getenv("MSLUG_CAPTURE_INPUT_FRAMES")=="1" then
    input_frame_log=assert(io.open(output.."/input_frames.csv","w"))
    input_frame_log:write("frame,mode,p1port,p2port,statusport,bios1,bios2,timing,state\n")
    local calls=assert(io.open(output.."/input_calls.csv","w"))
    calls:write("frame,mode,p1port,p2port,statusport,bios1,bios2,timing,state,out_state\n"); calls:flush()
    local suppress=false
    local pending=nil
    local function state_bytes()
        local bytes={}
        for _,base in ipairs({0x10651c,0x106522,0x10652a,0x106530}) do
            for off=0,5 do bytes[#bytes+1]=string.format("%02x",program:read_u8(base+off)) end
        end
        bytes[#bytes+1]=string.format("%02x%02x",program:read_u8(0x106528),program:read_u8(0x106529))
        return table.concat(bytes)
    end
    _G.mslug_input_call_taps={}
    _G.mslug_input_call_taps[1]=program:install_read_tap(0x380000,0x380001,"input_poll_entry",
        function(address,data,mask)
            if suppress or cpu.state["PC"].value<0x78772 or cpu.state["PC"].value>0x7877a then return end
            suppress=true
            pending={frame,program:read_u8(0x106544),program:read_u8(0x300000),program:read_u8(0x340000),
                program:read_u8(0x380000),program:read_u8(0x10fd94),program:read_u8(0x10fd9a),
                program:read_u16(0x106542),state_bytes()}
            suppress=false
        end)
    _G.mslug_input_call_taps[2]=program:install_read_tap(0x10f000,0x10ffff,"input_poll_return",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pending or (pc~=0x788ea and pc~=0x789a2 and pc~=0x78a38) or
                address~=cpu.state["SP"].value then return end
            suppress=true
            local after=state_bytes()
            suppress=false
            calls:write(string.format("%d,%02x,%02x,%02x,%02x,%02x,%02x,%04x,%s,%s\n",
                pending[1],pending[2],pending[3],pending[4],pending[5],pending[6],pending[7],pending[8],pending[9],after))
            calls:flush(); pending=nil
        end)
    local prelude=assert(io.open(output.."/frame_prelude.csv","w"))
    prelude:write("frame,p1port,p2port,statusport,before,after,pause_d0,actor,root_before,palette_before\n"); prelude:flush()
    local root_tail=assert(io.open(output.."/frame_root_tail.csv","w"))
    root_tail:write("frame,actor,pause_d0,before,after,palette_after\n"); root_tail:flush()
    local ranges={{0x100088,1},{0x101096,14},{0x10651c,26},{0x106542,3},
        {0x10f000,5},{0x10fd82,1},{0x10fd94,1},{0x10fd9a,1},{0x10fdaf,1},{0x10fdb6,4}}
    local pre_pending=nil
    local tail_pending=nil
    local function palette_bytes()
        local bytes={}
        for off=0,39 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x10c21a+off)) end
        return table.concat(bytes)
    end
    local function tail_bytes(actor)
        return string.format("%04x%02x%02x%04x%02x%02x",program:read_u16(0x10000e),
            program:read_u8(0x10008e),program:read_u8(0x10008f),program:read_u16(actor+0x6c),
            program:read_u8(actor+0x6e),program:read_u8(0x105b0a))
    end
    local function prelude_bytes()
        local bytes={}
        for _,r in ipairs(ranges) do
            for off=0,r[2]-1 do bytes[#bytes+1]=string.format("%02x",program:read_u8(r[1]+off)) end
        end
        return table.concat(bytes)
    end
    _G.mslug_input_call_taps[3]=program:install_read_tap(0x10f004,0x10f005,"frame_prelude_entry",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or pc<0xaca or pc>0xad0 then return end
            suppress=true
            if program:read_u32(cpu.state["SP"].value)==0x1674 then
                local actor=cpu.state["A6"].value
                local before_root=""
                if actor>=0x100000 and actor<=0x10ff90 and actor%2==0 then before_root=tail_bytes(actor) end
                pre_pending={frame,program:read_u8(0x300000),program:read_u8(0x340000),
                    program:read_u8(0x380000),prelude_bytes(),actor,before_root,palette_bytes()}
            end
            suppress=false
        end)
    _G.mslug_input_call_taps[4]=program:install_read_tap(0x10008e,0x10008f,"frame_prelude_exit",
        function(address,data,mask)
            local pc=cpu.state["PC"].value
            if suppress or not pre_pending or pc<0x1680 or pc>0x1688 then return end
            suppress=true
            local after=prelude_bytes()
            local actor=cpu.state["A6"].value
            if actor>=0x100000 and actor<=0x10ff90 and actor%2==0 then
                tail_pending={frame,actor,cpu.state["D0"].value & 0xff,tail_bytes(actor)}
            end
            suppress=false
            prelude:write(string.format("%d,%02x,%02x,%02x,%s,%s,%04x,%08x,%s,%s\n",
                pre_pending[1],pre_pending[2],pre_pending[3],pre_pending[4],pre_pending[5],after,
                cpu.state["D0"].value & 0xffff,pre_pending[6],pre_pending[7],pre_pending[8]))
            prelude:flush(); pre_pending=nil
        end)
    _G.mslug_input_call_taps[5]=program:install_read_tap(0x10f000,0x10ffff,"frame_root_tail_return",
        function(address,data,mask)
            if suppress or not tail_pending or cpu.state["PC"].value~=0x170e or
                address~=cpu.state["SP"].value then return end
            suppress=true
            local after=tail_bytes(tail_pending[2])
            local palette_after=palette_bytes()
            suppress=false
            root_tail:write(string.format("%d,%08x,%02x,%s,%s,%s\n",tail_pending[1],tail_pending[2],
                tail_pending[3],tail_pending[4],after,palette_after)); root_tail:flush(); tail_pending=nil
        end)
end
if os.getenv("MSLUG_CAPTURE_OBJECT_FRAME")=="1" then
    local log=assert(io.open(output.."/object_frame.csv","w"))
    log:write("frame,returned_actor,next_actor,handler,saved_sp,actual_actor,actual_handler\n"); log:flush()
    local suppress=false
    local pending=nil
    local last_frame=-1
    _G.mslug_object_frame_taps={}
    local function watch(actor)
        local link=program:install_read_tap(actor+8,actor+11,"object_link_"..string.format("%x",actor),
            function(address,data,mask)
                if suppress or frame==last_frame or cpu.state["PC"].value<0x2472 or cpu.state["PC"].value>0x2478 or
                    cpu.state["A6"].value~=actor or address~=actor+8 then return end
                suppress=true
                local next_actor=program:read_u32(actor+8)
                if next_actor>=0x100000 and next_actor<=0x10ffee and next_actor%2==0 then
                    pending={frame,actor,next_actor,program:read_u32(next_actor),program:read_u32(0x105ad4)}
                end
                suppress=false
            end)
        local handler=program:install_read_tap(actor,actor+3,"object_handler_"..string.format("%x",actor),
            function(address,data,mask)
                if suppress or not pending or cpu.state["PC"].value<0x246e or cpu.state["PC"].value>0x2472 or
                    cpu.state["A6"].value~=actor or address~=actor then return end
                suppress=true
                local actual=program:read_u32(actor)
                suppress=false
                log:write(string.format("%d,%08x,%08x,%08x,%08x,%08x,%08x\n",
                    pending[1],pending[2],pending[3],pending[4],pending[5],actor,actual))
                last_frame=pending[1]; pending=nil
                if frame%60==0 then log:flush() end
            end)
        _G.mslug_object_frame_taps[#_G.mslug_object_frame_taps+1]=link
        _G.mslug_object_frame_taps[#_G.mslug_object_frame_taps+1]=handler
    end
    for i=0,7 do watch(0x1010a4+i*0xa8) end
    for i=0,103 do watch(0x10168c+i*0xa8) end
end
if os.getenv("MSLUG_CAPTURE_MOTION_REFRESH")=="1" then
    local log=assert(io.open(output.."/motion_refresh.csv","w"))
    local advance_log=assert(io.open(output.."/motion_advance.csv","w"))
    local header="frame,node,parent,local_x,local_y,velocity_x,velocity_y,world_x,world_y,previous_x,previous_y,stamp,carry,parent_x,parent_y,parent_carry,clock,out_world_x,out_world_y,out_previous_x,out_previous_y,out_stamp,out_carry,out_local_x,out_local_y\n"
    log:write(header); log:flush(); advance_log:write(header); advance_log:flush()
    local pending={}
    local suppress=false
    _G.mslug_refresh_taps={}
    local function watch(node)
        local function snapshot(mode)
                suppress=true
                local parent=program:read_u32(node+0x10)
                if parent~=0 and (parent<0x100000 or parent>0x10ffda or parent%2~=0) then suppress=false; return end
                local s={frame,node,parent,program:read_u32(node),program:read_u32(node+4),program:read_u32(node+8),
                    program:read_u32(node+0xc),program:read_u32(node+0x14),program:read_u32(node+0x18),
                    program:read_u32(node+0x1c),program:read_u32(node+0x20),program:read_u8(node+0x24),
                    program:read_u8(node+0x25)}
                if parent~=0 then
                    s[#s+1]=program:read_u32(parent+0x14); s[#s+1]=program:read_u32(parent+0x18)
                    s[#s+1]=program:read_u8(parent+0x25)
                else s[#s+1]=0; s[#s+1]=0; s[#s+1]=0 end
                s[#s+1]=program:read_u8(0x105b0a)
                suppress=false
                pending[node]={values=s,mode=mode}
        end
        local tap=program:install_read_tap(node+0x14,node+0x17,"mission_refresh_"..string.format("%x",node),
            function(address,data,mask)
                if suppress or pending[node] or cpu.state["PC"].value~=0x002ee8 or address~=node+0x14 or cpu.state["A0"].value~=node then return end
                snapshot("refresh")
            end)
        local advance=program:install_read_tap(node+8,node+0xb,"mission_advance_"..string.format("%x",node),
            function(address,data,mask)
                if suppress or cpu.state["PC"].value~=0x002f4c or address~=node+8 or cpu.state["A0"].value~=node then return end
                snapshot("advance")
            end)
        _G.mslug_refresh_taps[#_G.mslug_refresh_taps+1]=tap
        _G.mslug_refresh_taps[#_G.mslug_refresh_taps+1]=advance
    end
    watch(0x1014bc); watch(0x10c538)
    _G.mslug_refresh_taps[#_G.mslug_refresh_taps+1]=program:install_read_tap(0x10f000,0x10ffff,"mission_refresh_return",
        function(address,data,mask)
            local node=cpu.state["A0"].value
            local record=pending[node]
            local pc=cpu.state["PC"].value
            if suppress or not record or (pc~=0x002f34 and pc~=0x002f46) or address~=cpu.state["SP"].value then return end
            pending[node]=nil
            local s=record.values
            suppress=true
            s[#s+1]=program:read_u32(node+0x14); s[#s+1]=program:read_u32(node+0x18)
            s[#s+1]=program:read_u32(node+0x1c); s[#s+1]=program:read_u32(node+0x20)
            s[#s+1]=program:read_u8(node+0x24); s[#s+1]=program:read_u8(node+0x25)
            s[#s+1]=program:read_u32(node); s[#s+1]=program:read_u32(node+4)
            suppress=false
            local out={tostring(s[1])}
            for i=2,#s do out[#out+1]=string.format("%08x",s[i]) end
            local target=record.mode=="advance" and advance_log or log
            target:write(table.concat(out,",").."\n"); target:flush()
        end)
end
if os.getenv("MSLUG_CAPTURE_STAGE_REBASE")=="1" then
    local log=assert(io.open(output.."/stage_rebase.csv","w"))
    log:write("frame,actor,a5,source,x,y,dx,dy,src_current_x,src_current_y,src_previous_x,src_previous_y,dst_current_x,dst_current_y,dst_previous_x,dst_previous_y,out_x,out_y,out_dx,out_dy,out_parent\n"); log:flush()
    local chainlog=assert(io.open(output.."/stage_rebase_refresh.csv","w"))
    chainlog:write("frame,actor,a5,source,x,y,dx,dy,src_current_x,src_current_y,src_previous_x,src_previous_y,dst_current_x,dst_current_y,dst_previous_x,dst_previous_y,old_world_x,old_world_y,old_previous_x,old_previous_y,old_stamp,old_carry,dst_carry,clock,out_world_x,out_world_y,out_previous_x,out_previous_y,out_stamp,out_carry\n"); chainlog:flush()
    local pending={}
    local extra={}
    local pending_refresh={}
    local suppress=false
    _G.mslug_stage_rebase_taps={}
    local function valid_reference(a) return a>=0x100000 and a<=0x10ffdc and a%2==0 end
    local function watch(actor)
        local readtap=program:install_read_tap(actor+0x28,actor+0x2b,"stage_rebase_read_"..string.format("%x",actor),
            function(address,data,mask)
                local pc=cpu.state["PC"].value
                if suppress or cpu.state["A6"].value~=actor or pc<0x00305a or pc>0x003062 then return end
                if address~=actor+0x28 then return end
                suppress=true
                local source=program:read_u32(actor+0x38)
                local a5=cpu.state["A5"].value
                local dest=(a5+0x676a)&0xffffffff
                if (source~=0 and not valid_reference(source)) or (dest~=0 and not valid_reference(dest)) then
                    suppress=false; return
                end
                local s={frame,actor,a5,source,program:read_u32(actor+0x28),program:read_u32(actor+0x2c),
                    program:read_u32(actor+0x30),program:read_u32(actor+0x34)}
                for _,ptr in ipairs({source,dest}) do
                    for _,offset in ipairs({0x14,0x18,0x1c,0x20}) do
                        s[#s+1]=ptr==0 and 0 or program:read_u32(ptr+offset)
                    end
                end
                extra[actor]=nil
                if dest==0 or dest<=0x10ffda then
                    extra[actor]={program:read_u32(actor+0x3c),program:read_u32(actor+0x40),
                        program:read_u32(actor+0x44),program:read_u32(actor+0x48),program:read_u8(actor+0x4c),
                        program:read_u8(actor+0x4d),dest==0 and 0 or program:read_u8(dest+0x25),program:read_u8(0x105b0a)}
                end
                suppress=false
                pending[actor]=s
            end)
        local writetap=program:install_write_tap(actor+0x28,actor+0x2b,"stage_rebase_write_"..string.format("%x",actor),
            function(address,data,mask)
                local s=pending[actor]
                local pc=cpu.state["PC"].value
                if not s or cpu.state["A6"].value~=actor or pc<0x00306a or pc>0x003072 or address~=actor+0x28 then return end
                pending[actor]=nil
                if extra[actor] then pending_refresh[actor]={s,extra[actor]} end
                s[#s+1]=cpu.state["D0"].value; s[#s+1]=cpu.state["D1"].value
                s[#s+1]=cpu.state["D2"].value; s[#s+1]=cpu.state["D3"].value; s[#s+1]=cpu.state["A1"].value
                local out={tostring(s[1])}
                for i=2,#s do out[#out+1]=string.format("%08x",s[i]) end
                log:write(table.concat(out,",").."\n"); log:flush()
            end)
        _G.mslug_stage_rebase_taps[#_G.mslug_stage_rebase_taps+1]=readtap
        _G.mslug_stage_rebase_taps[#_G.mslug_stage_rebase_taps+1]=writetap
    end
    for i=0,7 do watch(0x1010a4+i*0xa8) end
    for i=0,103 do watch(0x10168c+i*0xa8) end
    _G.mslug_stage_rebase_taps[#_G.mslug_stage_rebase_taps+1]=program:install_read_tap(0x10f000,0x10ffff,
        "stage_rebase_refresh_return",function(address,data,mask)
            local actor=cpu.state["A6"].value
            local state=pending_refresh[actor]
            local pc=cpu.state["PC"].value
            if suppress or not state or cpu.state["A0"].value~=actor+0x28 or
                (pc~=0x002f34 and pc~=0x002f46) or address~=cpu.state["SP"].value then return end
            pending_refresh[actor]=nil
            suppress=true
            local s,e=state[1],state[2]
            local out={tostring(s[1])}
            for i=2,16 do out[#out+1]=string.format("%08x",s[i]) end
            for i=1,#e do out[#out+1]=string.format("%08x",e[i]) end
            for _,offset in ipairs({0x3c,0x40,0x44,0x48}) do out[#out+1]=string.format("%08x",program:read_u32(actor+offset)) end
            out[#out+1]=string.format("%08x",program:read_u8(actor+0x4c))
            out[#out+1]=string.format("%08x",program:read_u8(actor+0x4d))
            suppress=false
            chainlog:write(table.concat(out,",").."\n"); chainlog:flush()
        end)
end
if os.getenv("MSLUG_CAPTURE_PARENT_MOTION")=="1" then
    local log=assert(io.open(output.."/parent_motion.csv","w"))
    log:write("frame,actor,parent,a0_at_helper,a1_at_helper\n")
    local pending={}
    local suppress=false
    _G.mslug_parent_motion_taps={}
    local function watch(actor)
        local readtap=program:install_read_tap(actor+0x0c,actor+0x0f,"parent_motion_read_"..string.format("%x",actor),
            function(address,data,mask)
                if suppress or cpu.state["PC"].value~=0x003078 or cpu.state["A6"].value~=actor or address~=actor+0x0c then return end
                suppress=true
                local parent=program:read_u32(actor+0x0c)
                suppress=false
                pending[actor]={frame,parent}
            end)
        local writetap=program:install_write_tap(actor+0x38,actor+0x3b,"parent_motion_write_"..string.format("%x",actor),
            function(address,data,mask)
                local s=pending[actor]
                if not s or cpu.state["PC"].value~=0x002eb6 or cpu.state["A6"].value~=actor or address~=actor+0x38 then return end
                pending[actor]=nil
                log:write(string.format("%d,%08x,%08x,%08x,%08x\n",s[1],actor,s[2],
                    cpu.state["A0"].value,cpu.state["A1"].value)); log:flush()
            end)
        _G.mslug_parent_motion_taps[#_G.mslug_parent_motion_taps+1]=readtap
        _G.mslug_parent_motion_taps[#_G.mslug_parent_motion_taps+1]=writetap
    end
    for i=0,7 do watch(0x1010a4+i*0xa8) end
    for i=0,103 do watch(0x10168c+i*0xa8) end
end
if os.getenv("MSLUG_CAPTURE_STAGE_COORDINATES")=="1" then
    local state={pending=nil}
    local log=assert(io.open(output.."/stage_coordinates.csv","w"))
    log:write("frame,d0_before,d1_before,reference_x,reference_y,d0_after,d1_after,a0_after\n")
    _G.mslug_stage_coordinate_taps={}
    _G.mslug_stage_coordinate_taps[1]=program:install_read_tap(0x10e77e,0x10e77f,"stage_coord_x",function(address,data,mask)
        if cpu.state["PC"].value~=0x00308c or mask~=0xffff then return end
        state.pending={frame,cpu.state["D0"].value,cpu.state["D1"].value,data&0xffff}
    end)
    _G.mslug_stage_coordinate_taps[2]=program:install_read_tap(0x10e782,0x10e783,"stage_coord_y",function(address,data,mask)
        local s=state.pending
        if not s or cpu.state["PC"].value~=0x003090 or mask~=0xffff then return end
        s[5]=data&0xffff
    end)
    _G.mslug_stage_coordinate_taps[3]=program:install_read_tap(0x10f000,0x10ffff,"stage_coord_return",function(address,data,mask)
        local s=state.pending
        if not s or not s[5] or cpu.state["PC"].value~=0x003094 or address~=cpu.state["SP"].value then return end
        state.pending=nil
        log:write(string.format("%d,%08x,%08x,%04x,%04x,%08x,%08x,%08x\n",s[1],s[2],s[3],s[4],s[5],
            cpu.state["D0"].value,cpu.state["D1"].value,cpu.state["A0"].value))
        log:flush()
    end)
end
if os.getenv("MSLUG_CAPTURE_PARENT_FLAGS")=="1" then
    local flaglog=assert(io.open(output.."/parent_flags.csv","w"))
    flaglog:write("frame,actor,parent,parent_flags,child_before,d0_after,d1_after,child_after\n")
    _G.mslug_parent_flag_taps={}
    local function watch(actor)
        local address=actor+0x12
        local tap=program:install_write_tap(address,address+1,"capture_parent_flags_"..string.format("%x",actor),
            function(offset,data,mask)
                if cpu.state["PC"].value~=0x002fc4 or cpu.state["A6"].value~=actor or mask~=0x00ff then return end
                local parent=program:read_u32(actor+0x0c)
                if parent<0x100000 or parent>0x10ffec then return end
                flaglog:write(string.format("%d,%08x,%08x,%02x,%02x,%08x,%08x,%02x\n",frame,actor,parent,
                    program:read_u8(parent+0x13),program:read_u8(actor+0x13),cpu.state["D0"].value,
                    cpu.state["D1"].value,data&0xff))
                flaglog:flush()
            end)
        _G.mslug_parent_flag_taps[#_G.mslug_parent_flag_taps+1]=tap
    end
    for i=0,7 do watch(0x1010a4+i*0xa8) end
    for i=0,103 do watch(0x10168c+i*0xa8) end
end
trace:write("frame,joy1,start,coin,player_handler,player_x,player_y,player_flags,player_state,player_anim,player_timer\n")
trace:flush()
print("MISSION_CAPTURE_READY "..output)
_G.mslug_capture_subscription=emu.add_machine_frame_notifier(function()
    frame=frame+1
    if autoplay then
        if frame==1200 then coin:field(1):set_value(1) end
        if frame==1206 then coin:field(1):set_value(0) end
        if frame==1260 then starts:field(1):set_value(1) end
        if frame==1266 then starts:field(1):set_value(0) end
    end
    if input_frame_log then
        local bytes={}
        for _,base in ipairs({0x10651c,0x106522,0x10652a,0x106530}) do
            for off=0,5 do bytes[#bytes+1]=string.format("%02x",program:read_u8(base+off)) end
        end
        bytes[#bytes+1]=string.format("%02x%02x",program:read_u8(0x106528),program:read_u8(0x106529))
        input_frame_log:write(string.format("%d,%02x,%02x,%02x,%02x,%02x,%02x,%04x,%s\n",frame,
            program:read_u8(0x106544),program:read_u8(0x300000),program:read_u8(0x340000),
            program:read_u8(0x380000),program:read_u8(0x10fd94),program:read_u8(0x10fd9a),
            program:read_u16(0x106542),table.concat(bytes)))
        if frame%60==0 then input_frame_log:flush() end
    end
    trace:write(string.format("%d,%08x,%08x,%08x,%08x,%08x,%08x,%02x,%02x,%08x,%04x\n",
        frame,joy:read(),starts:read(),coin:read(),program:read_u32(0x101494),
        program:read_u32(0x1014d0),program:read_u32(0x1014d4),program:read_u8(0x1014a7),
        program:read_u8(0x101525),program:read_u32(0x1014b4),program:read_u16(0x101512)))
    if frame%60==0 then trace:flush() end
    if snapshot_interval>0 and frame%snapshot_interval==0 and screen then
        local filename=string.format("%s/frame_%08d.png",output,frame)
        local ok,err=pcall(function() return screen:snapshot(filename) end)
        if not ok or err then print("MISSION_CAPTURE_SNAPSHOT_ERROR "..tostring(err)) end
    end
end)
