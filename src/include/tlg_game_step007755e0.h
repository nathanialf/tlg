/* src/include/tlg_game_step007755e0.h: a character's step (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_STEP007755E0_H
#define TLG_GAME_STEP007755E0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_result013685a0.h"
#include "tlg_math.h"
#include "tlg_types.h"

struct Step007755e0;                                                             /* derived name */
void FUN_007755e0(Step007755e0 *self, Object016ac7c8 *character, float elapsed); /* derived name */

/* derived names: a character's step as FUN_007755e0 sets it up (its last
 * store is at +0x120), the first part of what the action objects' slots are
 * handed (Pose0077bac0): the rotation and the point the character stands at.
 * It ends at +0x128: the record below has its first member there, made
 * behind the call (0x72095f) */
struct Step007755e0 { /* derived name */

    Step007755e0(Object016ac7c8 *character, float elapsed)
    {
        FUN_007755e0(this, character, elapsed);
    }

    u8 unknown0[0xd0];
    Quaternion rotation; /* +0xd0 */
    Float4A point;       /* +0xe0 */
    u8 unknownf0[0x38];
};

/* derived names: the record FUN_007204d0 makes at [rsp+0x510], 0x230 bytes,
 * whole: behind FUN_007755e0's part two arrays of messages (0x72095f to
 * 0x7209ce, each with its lock at +0x14), then what the character holds,
 * assigned in the members' order (0x7209e4 to 0x720aa3): each vector goes
 * over in one 16-byte move, as an assignment's does and a copy's does not.
 * INFERRED: that the assignments stand in the constructor, from that order */
struct StepRecord007204d0 : Step007755e0 { /* derived name */

    StepRecord007204d0(Object016ac7c8 *character, float elapsed) : Step007755e0(character, elapsed)
    {
        rotation160 = character->unknown14d0.unknown280;
        position170 = character->unknown14d0.unknown290;
        unknown190 = 0;
        result1a0 = character->result1b20;
        posDelta = character->posDelta;
        rotDelta = character->rotDelta;
    }

    /* +0x128: the messages for the object at +0xb38 of the character (0x721060) */
    Array01343a80<Ref00503fb0<Object016a7620>> messages128;
    /* +0x140: those of one kind for the rigid body at +0xe80 (0x720fc0) */
    Array01343a80<Ref00503fb0<Object016a7620>> messages140;
    int unknown158;      /* +0x158: the int at +0x44 of the queue at +0xb40 (0x720af1) */
    Float4A rotation160; /* +0x160 */
    Float4A position170; /* +0x170 */
    int unknown180;      /* +0x180: set at 0x7230fc */
    u8 pad184[0x4];
    int unknown188; /* +0x188: set at 0x72310b */
    u8 pad18c[0x4];
    void *unknown190; /* +0x190: null here, set at 0x723119 */
    u8 unknown198[0x8];
    Result013685a0 result1a0; /* +0x1a0 */
    Float4A posDelta;         /* +0x210 */
    Quaternion rotDelta;      /* +0x220 */
};

static_assert(sizeof(StepRecord007204d0) == 0x230, "StepRecord007204d0");

#endif
