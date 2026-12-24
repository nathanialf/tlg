/* src/include/tlg_game_step007755e0.h: a character's step (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_STEP007755E0_H
#define TLG_GAME_STEP007755E0_H

#include "tlg_game_object016ac7c8.h"
#include "tlg_math.h"
#include "tlg_types.h"

struct Step007755e0;                                                             /* derived name */
void FUN_007755e0(Step007755e0 *self, Object016ac7c8 *character, float elapsed); /* derived name */

/* derived names: a character's step as FUN_007755e0 sets it up, 0x130 bytes
 * (its last store is at +0x120; the caller's frame ends there), the first
 * part of what the action objects' slots are handed (Pose0077bac0): the
 * rotation and the point the character stands at */
struct Step007755e0 { /* derived name */

    Step007755e0(Object016ac7c8 *character, float elapsed)
    {
        FUN_007755e0(this, character, elapsed);
    }

    u8 unknown0[0xd0];
    Quaternion rotation; /* +0xd0 */
    Float4A point;       /* +0xe0 */
    u8 unknownf0[0x40];
};

#endif
