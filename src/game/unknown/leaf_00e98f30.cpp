/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be490.h"

extern Object016be490 *D_5a8dbc0; /* the class's one object */

/* the 0x38 bytes before the arrays cleared, the arrays empty, and the
 * object made the class's one (`mov [D_5a8dbc0], rbx` at 0xe98d91, last) */
inline Object016be490::Object016be490() : unknown3e0()
{
    D_5a8dbc0 = this;
}

Object016be490::~Object016be490()
{
    D_5a8dbc0 = 0;
}

/* derived name: makes the class's one object (0x4a8 bytes; the base's
 * constructor FUN_00cd7ee0 called, this class's own in line, the arrays'
 * heap index link-inlined from leaf_0139e0d0.cpp) and hands it back */
Object016be490 *FUN_00e98bf0() /* derived name */
{
    return new Object016be490;
}
