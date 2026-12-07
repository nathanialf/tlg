/* src/include/tlg_game_massdescription00eaaf80.h: the description a shape
 * is built from and given its mass by (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_MASSDESCRIPTION00EAAF80_H
#define TLG_GAME_MASSDESCRIPTION00EAAF80_H

#include "tlg_types.h"

/* derived names: read by FUN_00eaaf80 (the mass) and by the shape builders
 * FUN_00eaaa30 hands it to by its kind (0xea5100 the convex hull of its
 * vertices); the fields before +0x40 are not traced */
struct MassDescription00eaaf80 { /* derived name */
    u8 unknown0[0x40];
    float position[3]; /* +0x40: read as x, y, z with w zero (0xea515e) */
    u8 unknown4c[0x4];
    /* +0x50: a rotation, read as four unaligned floats (`vlddqu` at
     * 0xea516c) */
    float rotation[4];
    float scale;         /* +0x60: one scale for x, y and z */
    float density;       /* +0x64 */
    float inertiaFactor; /* +0x68 */
    u8 unknown6c[0x70 - 0x6c];
    float centerOfMassOffset[3]; /* +0x70 */
    u8 unknown7c[0xc8 - 0x7c];
    const float *vertices; /* +0xc8: x, y and z of each */
    unsigned vertexCount;  /* +0xd0 */
};

#endif
