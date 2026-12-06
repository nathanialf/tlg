/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aa8e0.h"
#include "tlg_game_counted057c9390.h"

/* derived names: the object Object01343880's slot 6 keeps at +0x28 as
 * Object016aa8e0's slot 21 sees it: bit 1 of the byte at +0x25 and a
 * position at +0x120 (FUN_00508410's object keeps one there too) */
struct Owner004f4b80 { /* derived name */
    u8 unknown0[0x25];
    u8 flags25; /* +0x25 */
    u8 unknown26[0xfa];
    Float4Data position; /* +0x120 */
};

/* whether the object named "Condor" is near the point (leaf_00508410.cpp) */
bool FUN_00508410(const Float4Data *point, float radius); /* derived name */

/* derived name: the game's record (the pointer at 0x57c9390) as slot 21
 * sees it: the holder at +0xc8 */
struct Game004f4b80 { /* derived name */
    u8 unknown0[0xc8];
    Holder057c9390 *holderc8; /* +0xc8 */
};

extern Game004f4b80 *D_57c9390;

/* derived names: slot 21 of the vtable at 0x16aa8e0: nothing while the
 * owner's bit 1 at +0x25 is set; with bUseRideTrico off, or the owner not
 * within 4 of the Condor, the member at +0x3a0 is reset; else the holder
 * at +0xc8 of the game's record takes a reference to it (a temporary, the
 * holder read first: `mov rax, [D_57c9390]` before the reference is made,
 * 0x4f4be6). */
void Object016aa8e0::slot21()
{
    Owner004f4b80 *owner = static_cast<Owner004f4b80 *>(unknown28);
    if (owner && (owner->flags25 & 2))
        return;
    if (!bUseRideTrico) {
        member3a0.reset();
        return;
    }
    Float4Data position = owner->position;
    if (FUN_00508410(&position, 4.0f))
        FUN_005082d0(D_57c9390->holderc8, Ref00503fb0<Counted00c14bc0>(&member3a0));
    else
        member3a0.reset();
}
