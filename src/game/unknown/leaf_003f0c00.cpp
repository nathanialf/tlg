/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debug_draw.h"
#include "tlg_game_node.h"

/* derived names: the objects the second argument points to: a name at
 * +0x5a8 of the one at +0x8, a count at +0xb8 of the one at +0x20. The
 * classes are not traced. */
struct Owner003f0c00 { /* derived name */
    u8 unknown0[0x5a8];
    Name name5a8; /* +0x5a8 */
};

struct List003f0c00 { /* derived name */
    u8 unknown0[0xb8];
    int countb8; /* +0xb8 */
};

struct Object003f0c00 { /* derived name */
    u8 unknown0[0x8];
    Owner003f0c00 *owner8; /* +0x8 */
    u8 unknown10[0x10];
    List003f0c00 *list20; /* +0x20 */
};

extern const Type00503fb0 *D_5939080; /* derived name */

/* derived names: where the list holds something, looks for the object the
 * owner's name names, of the type D_5939080 points to (FUN_00858390's
 * lookup), for the debug draw, empty in the retail build
 * (tlg_game_debug_draw.h): the base keeps only the inlined walk's loop. The
 * first argument is not read. */
void FUN_003f0c00(void *, const Object003f0c00 *self) /* derived name */
{
    if (self->list20->countb8)
        debugDrawObject(findNamedInLine<Object016b9108>(self->owner8->name5a8, D_5939080));
}
