/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01397620.h"

/* derived names: slot 5 of the vtables at 0x16b5c48 (stored by FUN_00b404d0
 * and the destructor FUN_01397620) and 0x16b5a40 (stored by FUN_00b3ec10,
 * the class over it): clears bits 4 and 5 of the root's flags (`and byte
 * [rbx+0x20], 0xcf`), then calls slot 5 of the objects the references at
 * +0x58 and +0x60 hold, each when set (the second as a tail call).
 * FUN_00b40830, slot 1 of the secondary vtables at 0x16b5cc0 and 0x16b5ab8,
 * is its this-adjusting thunk through the base at +0x30, the body inlined.
 * The meaning of the bits is not traced. */
void Object016b5c48::FUN_0137ba50()
{
    flags &= ~0x30;
    if (unknown58.get())
        unknown58.get()->FUN_0137ba50();
    if (unknown60.get())
        unknown60.get()->FUN_0137ba50();
}
