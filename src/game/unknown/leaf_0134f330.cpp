/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"

/* derived name: the complete destructor: the body is empty and the names
 * are released, +0x30 then +0x14. FUN_0134f3b0, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016a8fe8::~Object016a8fe8() {}

/* derived names: the alignments' names, each a function's own static built
 * on its first use and registered with Name's destructor (guards at
 * 0x57d22d0 and 0x57d22e0, 8 below each) */
static const Name &leftDown() /* derived name */
{
    static const Name D_57d22d8("LeftDown", false);
    return D_57d22d8;
}

static const Name &center() /* derived name */
{
    static const Name D_57d22e8("Center", false);
    return D_57d22e8;
}

/* derived name: slot 3: the first name drawn at the point, aligned 1 for
 * "LeftDown", 4 for "Center", 0 otherwise */
void Object016a8fe8::slot3()
{
    int align;
    if (align30 == leftDown())
        align = 1;
    else if (align30 == center())
        align = 4;
    else
        align = 0;
    FUN_00205720(point20.unaligned(), TextStyle00205810(unknownc | unknown10, 1.0f), align,
                 text14.string());
}
