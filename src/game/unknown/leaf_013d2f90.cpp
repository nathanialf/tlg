/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d2f90.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16d3868 (config/vtables.derived.base.txt): it stores the vtable and releases
 * the array at +0x18 (its block, tlg_game_block.h). The destructor is
 * the class's key function, so this file emits the vtable; the deleting one
 * is the compiler's. The class is in tlg_game_object013d2f90.h. */
/* derived name: the size is set by setSize(): the growth tests no tag in the block's header,
 * neither in reset() (0x13ed79b) nor where the link takes this function into the constructors
 * of the two objects that hold the class (0xf4cfa8, 0x120ff38) */
void Object013d2f90::zeroValues()
{
    values18.setSize(36);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
}

Object013d2f90::~Object013d2f90() {}

void Object013d2f90::reset()
{
    zeroValues();
}
