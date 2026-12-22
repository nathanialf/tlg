/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d35e0.h"

/* derived name: the complete destructor: every entry of the table handed to
 * FUN_002049f0 and the table emptied, as close() does without giving the
 * object up; then the table's own destructor and Object00c254e0's (its
 * vptr stored, `jmp 0xd237d0`). FUN_00204430 is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016a76f8::~Object016a76f8()
{
    for (int i = 0; i < 0x80; ++i)
        for (Entry01343090 *entry = table.buckets[i]; entry; entry = entry->next)
            FUN_002049f0(2, false, entry->key, entry->unknown10);
    table.FUN_01343090();
}
