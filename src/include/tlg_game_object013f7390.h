/* src/include/tlg_game_object013f7390.h: the object at +0x100 of
 * Object013f7070 (game region; docs/TARGETS.md): a position and a rotation
 * kept under one of two frames. Every name here is derived. */
#ifndef TLG_GAME_OBJECT013F7390_H
#define TLG_GAME_OBJECT013F7390_H

#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a frame with an int and a name after it, 0x30 bytes (the
 * two at +0x80 and +0xb0 of Object013f7390) */
struct Slot013f7390 { /* derived name */
    Frame016c1128 frame;
    int count; /* +0x20 */
    Name name; /* +0x24 */

    /* the frame back to zero and this file's VECTOR_W (a copy of it taken
     * first, its lanes stored one by one: the two 64-bit loads before the
     * zero's store, cookbook 3300), the name dropped, the int cleared */
    void reset() /* derived name */
    {
        const Float4A unit(VECTOR_W);
        frame.unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        frame.unknown10.xyzw.x = unit.x;
        frame.unknown10.xyzw.y = unit.y;
        frame.unknown10.xyzw.z = unit.z;
        frame.unknown10.xyzw.w = unit.w;
        name.release();
        count = 0;
    }
};

/* derived names: the object FUN_01053020 resets with FUN_013f7390 (its
 * fields' meaning is not traced) */
struct Object013f7390 { /* derived name */
    Float4A unknown0;   /* +0x0 */
    /* derived names: the place it is drawn to, the speed it has and the pull
     * (FUN_010532f0: 0x10583f6, 0x1058862, 0x105829f) */
    Float4A goal;       /* +0x10 */
    Float4A speed;      /* +0x20 */
    float positionPull; /* +0x30 */
    u8 unknown34[0xc];
    /* +0x40: a rotation: the second factor FUN_00616e70 multiplies onto the
     * slot's (a copy of it, 0x13f75d8 and 0x13f7683), written back whole */
    Quaternion unknown40;
    /* derived names: the same three for the rotation (0x1058404, 0x1058962, 0x10582a7) */
    Quaternion goalRotation; /* +0x50 */
    Float4A rotationSpeed;   /* +0x60 */
    float rotationPull;      /* +0x70 */
    u8 unknown74[0xc];
    Slot013f7390 slots[2]; /* +0x80 */
};

/* derived name: both slots reset, the position zero and the rotation the w
 * axis (func_01061fe0.cpp) */
void FUN_013f7390(Object013f7390 *self);

#endif
