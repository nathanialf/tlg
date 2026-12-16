/* src/include/tlg_game_pose00be3290.h: the pose FUN_00be3290 samples a
 * clip's joint into, and the state names whose clips' origins the flying
 * characters keep (game region; docs/TARGETS.md). Every name here is
 * derived. Slot 7 of Object016aa3c8 (func_004cd040.cpp) and of
 * Object016aa5d8 (func_004e7580.cpp) hold the same body over both. */
#ifndef TLG_GAME_POSE00BE3290_H
#define TLG_GAME_POSE00BE3290_H

#include "tlg_types.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"

/* derived names: a joint's pose FUN_00be3290 samples into: three vectors
 * made from the unit's VECTOR_W, each copied lane by lane from one copy of
 * it (two 64-bit loads, twelve 32-bit stores), and a word cleared */
struct Pose00be3290 { /* derived name */

    Pose00be3290()
    {
        setLanes(translation, VECTOR_W);
        setLanes(unknown10, VECTOR_W);
        setLanes(unknown20, VECTOR_W);
        unknown30 = 0;
    }

    Vec4 translation; /* +0x0 */
    Vec4 unknown10;   /* +0x10 */
    Vec4 unknown20;   /* +0x20 */
    u64 unknown30;    /* +0x30 */
};

/* derived name: the pose of the joint at the index at the time, from the
 * clip's key and its record (0xbe3290, not written) */
void FUN_00be3290(Object016c7fb0 *key, Pose00be3290 *pose, Record00be3040 *record, int joint,
                  float time);

/* derived names: a state's name and the vector its clip's origin goes to */
struct OriginTarget004c0160 { /* derived name */
    const Name *state;
    Vec4 *origin;
};

#endif
