/* src/include/tlg_game_quaternion.h: a rotation as a quaternion (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUATERNION_H
#define TLG_GAME_QUATERNION_H

/* derived names: a rotation as a quaternion, x, y, z and w: written as a
 * 16-byte store by FUN_01343600 (leaf_013435f0.cpp), read lane by lane by
 * FUN_0134b910 (func_00315310.cpp) and FUN_00790530 */
struct Quaternion { /* derived name */
    float x, y, z, w;
};

#endif
