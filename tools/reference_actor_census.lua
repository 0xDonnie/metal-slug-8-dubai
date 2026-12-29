-- Disposable reference: once per frame, walk the actor list the frame loop P1 0x00245C dispatches (head
-- 0x1010A4, +0x08 links, until the head repeats or 512 steps) and count actors per handler address
-- (+0x00). Prints cumulative ACTOR_CENSUS lines every 500 frames and at the end of the run; the last block
-- is the census of the whole run. Read-only: no taps, nothing written.
if _G.mslug_actor_census_loaded then return end
_G.mslug_actor_census_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local counts,frames_seen,first,frames={}, {}, {}, 0
local function dump()
    print(string.format("ACTOR_CENSUS_BEGIN %d",frames))
    for handler,count in pairs(counts) do
        print(string.format("ACTOR_CENSUS %06x %d %d %d",handler,count,frames_seen[handler],first[handler]))
    end
    print("ACTOR_CENSUS_END")
end
_G.mslug_actor_census_subscription=emu.add_machine_frame_notifier(function()
    frames=frames+1
    local seen={}
    local actor=0x1010a4
    for _=1,512 do
        local handler=program:read_u32(actor)
        counts[handler]=(counts[handler] or 0)+1
        if not seen[handler] then
            seen[handler]=true
            frames_seen[handler]=(frames_seen[handler] or 0)+1
            if not first[handler] then first[handler]=frames end
        end
        actor=program:read_u32(actor+8)
        if actor==0x1010a4 or actor<0x100000 or actor>=0x110000 then break end
    end
    if frames%500==0 then dump() end
end)
_G.mslug_actor_census_stop=emu.add_machine_stop_notifier(dump)
