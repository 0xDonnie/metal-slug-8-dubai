// Made by tools/dubai/cast.py: the pictures of every sheet, in their order.
#pragma once

namespace mslug2::recomp::dubai {
namespace falcon {
inline constexpr unsigned sheet = 0;
enum Picture : unsigned { up, level, down, dive };
}
namespace kraken {
inline constexpr unsigned sheet = 1;
enum Picture : unsigned { shut, open };
}
namespace tentacle {
inline constexpr unsigned sheet = 2;
enum Picture : unsigned { straight, curl, strike, coil };
}
namespace serpent {
inline constexpr unsigned sheet = 3;
enum Picture : unsigned { shut_m90, shut_m67_5, shut_m45, shut_m22_5, shut_0, shut_22_5, shut_45, shut_67_5, shut_90, open_m90, open_m67_5, open_m45, open_m22_5, open_0, open_22_5, open_45, open_67_5, open_90, car_m67_5, car_m45, car_m22_5, car_0, car_22_5, car_45, car_67_5, car_90, burning_m67_5, burning_m45, burning_m22_5, burning_0, burning_22_5, burning_45, burning_67_5, burning_90, tail_m90, tail_m67_5, tail_m45, tail_m22_5, tail_0, tail_22_5, tail_45, tail_67_5, tail_90 };
}
namespace scorpion {
inline constexpr unsigned sheet = 4;
enum Picture : unsigned { walk0, walk1, claw_open, claw_shut, link_0, link_22_5, link_45, link_67_5, link_90, link_112_5, link_135, link_157_5, sting_m45, sting_m22_5, sting_0, sting_22_5, sting_45 };
}
namespace giant {
inline constexpr unsigned sheet = 5;
enum Picture : unsigned { walk, stand, raise, smash };
}
namespace genie {
inline constexpr unsigned sheet = 6;
enum Picture : unsigned { folded, hands, core, broken };
}
namespace android {
inline constexpr unsigned sheet = 7;
enum Picture : unsigned { run0, run1, run2, run3, stand, aim, fire, throwing, jump, hit, knees, heap };
}
namespace guard {
inline constexpr unsigned sheet = 8;
enum Picture : unsigned { blade_run0, blade_run1, blade_up, blade_cut, shield_walk0, shield_walk1, shield_shoot, shield_down, rocket_aim, rocket_fire, jet_fly, jet_fire, rocket_walk0, rocket_walk1 };
}
namespace machines {
inline constexpr unsigned sheet = 9;
enum Picture : unsigned { drone0, drone1, drone_broken, dog0, dog1, dog_leap, tank, tank_fire, tank_wreck };
}
namespace things {
inline constexpr unsigned sheet = 10;
enum Picture : unsigned { feather, bolt, ball, orb, bomb, missile, barrel, box, grenade, acid, dust0, dust1, sand0, sand1, lightning };
}
namespace heroes {
inline constexpr unsigned sheet = 11;
enum Picture : unsigned { marco, eri, tarma, fio, marco_up, eri_up, tarma_up, fio_up };
}
namespace sparks {
inline constexpr unsigned sheet = 12;
enum Picture : unsigned { gold0, gold1, gold2, gold3, gold4, gold5, sea0, sea1, sea2, sea3, sea4, sea5, rose0, rose1, rose2, rose3, rose4, rose5 };
}
namespace racer {
inline constexpr unsigned sheet = 13;
enum Picture : unsigned { drive, brake, lifted, slammed };
}
// tools/dubai/boxes.py
namespace box { enum Box : unsigned { half, soldier, guarded, airman, drone, dog, tank, falcon, falcon_low, kraken_shut, kraken_open, tentacle, serpent_head, car_hull, scorpion_hull, giant, giant_bent, genie, genie_core, racer, racer_up, soft, crate_hull, sabre, teeth, hull, talons, tentacle_up, tentacle_down, kraken_body, car, claw, scorpion_out, scorpion_body, hammer, giant_feet, ram, slam, small, ball, barrel, crate, blast, column, ripple }; }
}  // namespace mslug2::recomp::dubai
