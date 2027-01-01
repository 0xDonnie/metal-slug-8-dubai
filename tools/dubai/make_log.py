# makes build/dubai/actors_log.cpp: the actors as they are, with a count of attacks. Only for tests.
import re
t=open('src/recomp/dubai_actors.cpp',encoding='utf8').read()
t=t.replace('#include "dubai_pictures.h"','#include "dubai_pictures.h"\n#include "../../tools/dubai/attack_log.h"',1)
def sub(a,b):
    global t; assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
sub('struct DubaiActor : CampaignActor {','''struct DubaiActor : CampaignActor {
    std::string key(const char* what = "") {
        static const char* roles[]{"falcon","kraken","serpent","scorpion","giant","genie","rifle","blade","shield","jet","rocket","drone","dog","tank","party","racer"};
        static const char* shots[]{"feather","bolt","ball","orb","bomb","missile","barrel","box","grenade","acid","lightning"};
        (void)shots;
        const u32 h = r32(a);
        if (h == kTentacle) return std::string("kraken/tentacle ") + std::to_string(word(kPhase));
        if (h == kCar) return "serpent/car";
        if (h == kActor || h == kRunning) return std::string(roles[word(kRole) % 16U]) + "/" + std::to_string(word(kPhase));
        const auto it = attack_log.owner.find(a);
        return (it != attack_log.owner.end() ? it->second : std::string("?")) + what;
    }
    Strike strike(u32 at) {
        const u32 h = r32(a);
        const std::string who = key();
        auto& row = attack_log.rows[who];
        if (h != kShot && h != kWave) ++row.frames;
        const auto got = CampaignActor::strike(at);
        if (got.hit_class != 0U) {
            ++row.hits;
            attack_log.last[got.target] = {who, attack_log.now};
        }
        return got;
    }
    void own(u32 child, const char* what) { const auto who = key(); auto& row = attack_log.rows[who]; ++row.shots; attack_log.owner[child] = who; (void)what; }''')
sub('w16(child.a0 + kSide, more);','w16(child.a0 + kSide, more); own(child.a0, "");')
sub('w16(child.a0 + kSide, life);','w16(child.a0 + kSide, life); own(child.a0, "");')
sub('case kRunning: role(); break;','case kRunning: if (word(kTime) == 0U) ++attack_log.rows[key()].begun; role(); break;')
open('build/dubai/actors_log.cpp','w',encoding='utf8').write(t)
