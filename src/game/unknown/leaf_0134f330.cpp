/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_name.h"

/* derived names: the class whose vtable is at 0x16a8fe8
 * (config/vtables.derived.base.txt, stored by FUN_003e1b40): two names, at
 * +0x14 and +0x30. Its slot 2 is the library's FUN_000069a0, slot 3
 * FUN_003e3c10 draws the first name as a debug text at the point at +0x20,
 * in the colour made of the words at +0xc and +0x10, aligned by the second
 * name. The other fields are not traced. */
class Object016a8fe8 /* derived name */
{
  public:
    virtual ~Object016a8fe8();
    virtual void slot2(); /* derived name; FUN_000069a0 */
    virtual void slot3(); /* derived name; FUN_003e3c10 */

  private:
    u8 unknown8[0x4];
    u32 colourC;  /* +0xc: or-ed with +0x10 into the text's colour */
    u32 colour10; /* +0x10 */
    Name name14;  /* +0x14: the text */
    u8 unknown18[0x8];
    Float4 point20; /* +0x20: where the text is drawn */
    Name name30;    /* +0x30: the alignment's name */
};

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
// NONMATCHING: 65/87, 346 bytes for 343 (two compiles): scheduling only. The base forms the point's
// address early (`lea rdi, [rbx+0x20]` at 0x3e3d26, before the colour's `or`), keeping this live for
// the loads of +0xc and +0x14 after it; the build loads those first and forms the address last as
// `add rbx, 0x20; mov rdi, rbx` (rbx dead). The statics, the alignment and the colour are the base's.
void Object016a8fe8::slot3()
{
    int align;
    if (name30 == leftDown())
        align = 1;
    else if (name30 == center())
        align = 4;
    else
        align = 0;
    const TextStyle00205810 style = {colourC | colour10, 1.0f};
    FUN_00205720(&point20, &style, align, name14.string());
}
