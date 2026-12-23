/* src/include/tlg_game_object01257180.h: what FUN_00feaab0 and its copy
 * FUN_01257180 read: a bone's place under a parent frame (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01257180_H
#define TLG_GAME_OBJECT01257180_H

#include "tlg_game_blend013d43c0.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the record an Object01257180's holder points to: a rotation
 * blended from +0x1a0 toward a target into +0x1b0 */
struct Record01257180 { /* derived name */
    u8 unknown0[0x1a0];
    Blend013d43c0<Vector4Loop> blend1a0; /* +0x1a0 */
};

/* derived names: the target an Object01257180 blends toward (+0x230) */
struct Target01257180 { /* derived name */
    u8 unknown0[0xd0];
    Vector4Loop rotationd0; /* +0xd0 */
};

/* derived names: the model an Object01257180 reads its bone from: the
 * skeleton at +0x40 and the bones' indices at +0x2a0 */
struct Model01257180 : Object00c1b7f0, Object013cd320 { /* derived name */
    u8 unknown194[0x2a0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
    const int *bones;             /* +0x2a0 */
};

/* derived names: the object of FUN_00feaab0 and FUN_01257180 */
struct Object01257180 { /* derived name */
    u8 unknown0[0x10];
    Model01257180 *model; /* +0x10 */
    int bone;             /* +0x18 */
    u8 unknown1c[0x14];
    Float4A offset30; /* +0x30 */
    u8 unknown40[0x1b0 - 0x40];
    Quaternion rotation1b0; /* +0x1b0 */
    u8 unknown1c0[0x230 - 0x1c0];
    Target01257180 *target230; /* +0x230 */
    u8 unknown238[0x8];
    Record01257180 **record240; /* +0x240 */
    u8 unknown248[0x478 - 0x248];
    float time478; /* +0x478: the blend's time */
};

#endif
