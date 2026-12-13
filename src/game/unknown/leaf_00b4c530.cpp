/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b6590.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78;
};

extern Object057c9390 *D_57c9390;

/* derived names: slot 7 of Object016b6590 (vtable 0x16b6590, its address at
 * 0x16b65d8): an object not linked yet is put in its class's list of the
 * holder at +0x78 of the one at 0x57c9390 under the holder's recursive lock,
 * the list taking a reference of its own (as FUN_00a50a90,
 * leaf_00a50a90.cpp); the mutex's unlock is a tail call (0xb4c73a). Slot 8
 * (FUN_00b4c750, leaf_00b4bf60.cpp) takes and gives back the same lock. */
// NONMATCHING: 93/130, 536 bytes for 532, every instruction in the base's order but the registers: the stack
// guard's address is kept in r13 for the whole function here (the base loads it to rcx at entry and again before
// the epilogue's check, 0xb4c541, 0xb4c6e2), so the lock's constant 1 is made in ecx at each exchange where the
// base keeps it in r13d (0xb4c5d0); and the class P pair inside the flags copy (`mov [rbp-0x88], r12` before
// `lea r14, [r12+0x1cc]` in the base, 0xb4c5eb; leaf_00a52f40.cpp). FUN_00a52f40, the same body with a byte stored
// after the unlock, keeps the guard as the base does. Round 1852S.
void Object016b6590::FUN_001af750()
{
    if (next || pprev)
        return;
    Member057c9390_78 *member = D_57c9390->unknown78;
    if (!member)
        return;
    member->lock.lock();
    addReference(this);
    member->objects198.add(this);
    member->lock.unlock();
}
