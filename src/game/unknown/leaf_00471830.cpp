/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9ba8.h"
#include "tlg_game_object05945a38.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived names: the constructor (FUN_00471620): the base built, the two
 * references at +0x128 and +0x130 set to new objects of the approach data's
 * type made under the empty name, +0x520 zeroed, then slot 9 */
Object016a9ba8::Object016a9ba8(const Name &name) : Object016b2930(name)
{
    approachData128.set(FUN_00cbc5a0(D_5945a38, D_5828c68, Name(), 0));
    reference130.set(FUN_00cbc5a0(D_5945a38, D_5828c68, Name(), 0));
    unknown520.set(0.0f, 0.0f, 0.0f, 0.0f);
    reset();
}

/* derived name: the complete destructor: the part at +0x120, when there is
 * one, stopped (FUN_00516350), handed to FUN_00c57220 and emptied by
 * compare-and-swap, then Object016b2930's destructor (`jmp 0xa8c1d0`).
 * FUN_00471910 is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016a9ba8::~Object016a9ba8()
{
    if (held120.get()) {
        FUN_00516350(held120.get());
        FUN_00c57220(held120.get());
        held120.clear();
    }
}
