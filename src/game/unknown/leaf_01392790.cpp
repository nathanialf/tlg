/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object FUN_00b209a0 hands a slot to (its class not
 * traced): the object of slot 0 at +0x378 and the slots' objects in an
 * array at +0x380 */
struct Holder01392790 /* derived name */
{
    void FUN_01392790(int slot, Object016b9108 *object); /* derived name */

    u8 unknown0[0x378];
    AtomicRef0045c470<Object016b9108> first378;                /* +0x378 */
    Array05943280<AtomicRef0045c470<Object016b9108>> slots380; /* +0x380 */
};

/* derived name: `object` put in slot `slot`, the array grown with empty
 * slots up to it first (the count compared as an int: `cmp ebx, r15d; jg`);
 * slot 0's object is kept at +0x378 too */
void Holder01392790::FUN_01392790(int slot, Object016b9108 *object)
{
    if (int(slots380.size()) <= slot)
        slots380.addDefault(slot + 1 - slots380.size());
    slots380.at(slot).set(object);
    if (slot == 0)
        first378.set(object);
}
