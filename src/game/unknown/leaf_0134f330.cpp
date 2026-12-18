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
// NONMATCHING: the point is a Float4A (Object016a8fe8, tlg_game_command003e4440.h: the maker's 0x40
// bytes and FUN_00c8edb0) and FUN_00205720 takes a Float4: copied here where the base hands its address
// (0x3e3d26). Before the retype (round 2048S): 65/87, 346 bytes for 343 (two compiles): scheduling only. The base forms the point's
// address early (`lea rdi, [rbx+0x20]` at 0x3e3d26, before the colour's `or`), keeping this live for
// the loads of +0xc and +0x14 after it; the build loads those first and forms the address last as
// `add rbx, 0x20; mov rdi, rbx` (rbx dead). The statics, the alignment and the colour are the base's.
void Object016a8fe8::slot3()
{
    int align;
    if (align30 == leftDown())
        align = 1;
    else if (align30 == center())
        align = 4;
    else
        align = 0;
    const TextStyle00205810 style = {unknownc | unknown10, 1.0f};
    FUN_00205720(Float4(point20.x, point20.y, point20.z, point20.w), style, align, text14.string());
}
