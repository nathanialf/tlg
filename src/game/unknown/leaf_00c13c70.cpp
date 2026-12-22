/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7e70.h"

/* an empty object; the link inlines it (FUN_0059d7d0, FUN_00d11e80) */
Object016b7e70::Object016b7e70()
    : flags8(0), count(0), entries38(0), entries40(0), marks(0), first(0), second(0)
{
}

/* derived name: the fields emptied (0xc13c84 to 0xc13cee): the own block
 * given back first, then the sizes, the flags and the words from +0x40 */
void Object016b7e70::reset()
{
    if ((flags8 & 2) && entries38) {
        FUN_00ebf3f0(entries38);
        entries38 = 0;
    }
    parents.removeAll();
    count = 0;
    flags8 = 0;
    entries40 = 0;
    marks = 0;
    first = 0;
    second = 0;
}

/* derived name: the complete destructor (0xc13c70): the fields emptied,
 * then the members' destructors, the block at +0x18 before the reference at
 * +0x10. The destructor is the class's key function, so this file emits the
 * vtable and the deleting destructor (0xc13dc0). */
Object016b7e70::~Object016b7e70()
{
    reset();
}
