/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8a10.h"

// NONMATCHING: 44/196, 749/749 bytes in a mini with leaf_0139e0d0.cpp (2 compiles; the TLS reads are the
// module's initial-exec form; rows c92310 and c925b0 equal single-unit and in the mini): every store, the
// three exchanges and their releases are the base's; left: the first exchange's old value, the members'
// zero, is taken by GVN's load PRE into the loop's entry here (`xor ebx, ebx; ...; jmp` into the loop),
// the base reads it at the loop's head (0xc92100), as FUN_00c9ac00's first exchange does
Object016b8a10::Object016b8a10(const Name &name) : Object016ba268(name), unknown78(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    held40.set(defaults->unknown30);
    held48.set(defaults->unknown50);
    held50.clear();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_00d30550 runs
 * as a tail call. FUN_00c925b0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016b8a10::~Object016b8a10() {}
