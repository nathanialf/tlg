/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: an object of the root class holding an array of counted
 * references at +0x28 (exchanged when one is replaced); its class is not
 * traced */
struct Holder00d68cf0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Array05943280<AtomicRef0045c470<Object016b9108>> held28; /* +0x28 */
};

/* derived name: the reference to `object` taken out of the array (the last
 * one put in its place) and bit 0 of the flags at +0x20 set; nothing for a
 * null object or one the array does not hold. Called from FUN_001db8b0 and
 * FUN_01341420. */
void FUN_00d68cf0(Holder00d68cf0 *holder, Object016b9108 *object)
{
    if (!object)
        return;
    for (unsigned i = 0; i < holder->held28.size(); ++i) {
        if (holder->held28.at(i).get() == object) {
            holder->held28.removeSwap(i);
            holder->flags |= 1;
            return;
        }
    }
}
