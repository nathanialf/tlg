/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"

/* what the destructor runs ahead of the members' own (0x712f70); not written yet */
void FUN_007189f0(Object016ac7c8 *self);

/* FUN_00712f40, the complete destructor (the vtable 0x16ac7d8 stored at 0x712f6c): FUN_007189f0, then
 * the members' destructors from the last to the first and the root's. FUN_007189d0, slot 1, is the
 * deleting one. */
// NONMATCHING: 8541 of 23170 bytes, 1994 of 5238 instructions in a mini: the members the class does not name yet
// (from +0x63c0 to +0xadd8, 0x712f75 to 0x71334c, and those among its unknown bytes) are not destroyed here
Object016ac7c8::~Object016ac7c8()
{
    FUN_007189f0(this);
}
