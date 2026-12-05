/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: a virtual method (its address at 0x16aa678 in
 * .data.rel.ro) that, when the pointer at +0x28 is set and the one at +0x108
 * is still null, has FUN_002054d0 fill the slot at +0x108 from it (third
 * argument 0) and then clears bit 1 of the byte at +0x100 of the object the
 * slot now holds. FUN_002054d0 takes the slot by address and exchanges the
 * pointer into it. Class and method unknown; the fields' types beyond their
 * widths are not traced. */
struct Source004e7530; /* derived name */

struct Target004e7530 /* derived name */
{
    u8 unknown0[0x100];
    u8 flags100; /* +0x100 */
};

struct Object004e7530 /* derived name */
{
    u8 unknown0[0x28];
    Source004e7530 *unknown28; /* +0x28 */
    u8 unknown30[0xd8];
    Target004e7530 *unknown108; /* +0x108 */
};

void FUN_004e7530(Object004e7530 *self) /* derived name */
{
    if (self->unknown28 && !self->unknown108) {
        FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&self->unknown108),
                     reinterpret_cast<Object016b9108 *>(self->unknown28), 0);
        if (self->unknown108)
            self->unknown108->flags100 &= ~2;
    }
}
