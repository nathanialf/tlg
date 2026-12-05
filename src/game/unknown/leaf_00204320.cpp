/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d35e0.h"

/* derived name: the complete destructor: every entry of the table handed to
 * FUN_002049f0 and the table emptied, as close() does without giving the
 * object up; then the table's own destructor and Object00c254e0's (`jmp
 * 0xd237d0`). FUN_00204430 is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
// NONMATCHING: 57 of 66 equal in the whole module: the base stores
// Object00c254e0's vptr (0x16b8400) before the tail call to 0xd237d0, where
// its empty destructor inlined here stores nothing (CanSkipVTablePointer-
// Initialization; the parked vptr-only class of 0xc254e0, docs/NOTES.md).
// The rest, the table's own destructor included, is equal.
Object016a76f8::~Object016a76f8()
{
    for (int i = 0; i < 0x80; ++i)
        for (Entry01343090 *entry = table.buckets[i]; entry; entry = entry->next)
            FUN_002049f0(2, false, entry->unknown0, entry->unknown10);
    table.FUN_01343090();
}
