/* src/include/tlg_game_forcefield00a12cb0.h: a force field as the script's
 * tables describe it (game region; docs/TARGETS.md). The fields' names are
 * the keys the three readers look up; the struct's name is derived. */
#ifndef TLG_GAME_FORCEFIELD00A12CB0_H
#define TLG_GAME_FORCEFIELD00A12CB0_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: 0x80 bytes, filled from a table by FUN_00a12cb0 (the shape:
 * "s_type" 0 to 3 for "Sphere", "Box", "Cylinder" and "CylinderSlice"),
 * FUN_00a13410 (the force: "f_mode" 0 to 4 for "Uniform",
 * "OrientedUniform", "Explode", "FlatExplode" and "ConeExplode") and
 * FUN_00a13970 (the rest). c_pos is an aligned vector with a constructor: the
 * manager's constructor keeps the address of its eight fields from the member
 * list on (0x22f3ca) */
struct ForceField00a12cb0 { /* derived name */
    int s_type;             /* +0x0 */
    float s_radius;         /* +0x4: a sphere's; the other shapes keep theirs from +0x8 on */
    u8 unknown8[0x14];
    int f_mode; /* +0x1c */
    u8 unknown20[0x14];
    float c_mag; /* +0x34 */
    u8 unknown38[0x8];
    Float4A c_pos; /* +0x40: `lea rsi, [r14+0x40]` at 0xa139f5 */
    u8 unknown50[0x10];
    float c_offsetY;     /* +0x60 */
    float c_offsetXZ;    /* +0x64 */
    float c_attenuation; /* +0x68 */
    float c_lifespan;    /* +0x6c */
    float c_delay;       /* +0x70 */
    u8 unknown74[0xc];
};

static_assert(sizeof(ForceField00a12cb0) == 0x80, "ForceField00a12cb0");

#endif
