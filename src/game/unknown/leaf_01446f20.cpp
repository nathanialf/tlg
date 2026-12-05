/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_string01331840.h"

/* derived names: the object whose two ints at +0x14 and +0x18 name it, the
 * name kept at +0x54; the rest is not traced */
struct Object01446f20 { /* derived name */
    u8 unknown0[0x14];
    int unknown14; /* +0x14 */
    int unknown18; /* +0x18 */
    u8 unknown1c[0x38];
    Name name54; /* +0x54 */
};

/* derived name: the object's name made from its two ints, "first:second" */
void FUN_01446f20(Object01446f20 *self) /* derived name */
{
    String01331840 text;
    FUN_01331840(&text, "%d:%d", self->unknown14, self->unknown18);
    self->name54 = Name(text);
}
