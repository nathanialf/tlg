/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_value00326670.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name: leaf_00c57120.cpp */

/* derived names: an object of three parallel arrays of counted references
 * (the values at +0x90, references at +0xa8, the nodes at +0xc0), live
 * while the int at +0x2c is set */
struct Owner00326200 { /* derived name */
    u8 unknown0[0x2c];
    int active; /* +0x2c */
    u8 unknown30[0x60];
    Array05943280<Ref00503fb0<Value00326670>> values; /* +0x90 */
    Array05943280<Ref00503fb0<Object016b9108>> held;  /* +0xa8 */
    Array05943280<Ref00503fb0<Object016b9108>> nodes; /* +0xc0 */
};

/* derived names: stops a live owner: each node takes its value out under
 * the world's write lock (slot 6) and is handed to FUN_00c57220, then the
 * three arrays are emptied (FUN_00326670 for the values, clear(0) for the
 * nodes, the references' in line) and the owner marked stopped */
// NONMATCHING: 1194 bytes against 618 (single-unit and in a mini with func_00503fb0.cpp): the
// node loop is the base's but for registers; the values' clear() is inlined here where the base
// calls FUN_00326670 (0x326314) and inlines only the references' (+0xa8): the explicit
// instantiation's extern declaration leaves the inline body available to the unit's inliner
void FUN_00326200(Owner00326200 *owner) /* derived name */
{
    if (!owner->active)
        return;
    for (unsigned i = 0; i < owner->nodes.size(); ++i) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(owner->nodes.at(i).get());
        Value00326670 *value = owner->values.at(i).get();
        D_5938c40->world->lockWrite();
        node->removeChild(value);
        D_5938c40->world->unlockWrite();
        FUN_00c57220(static_cast<Object016b85e0 *>(owner->nodes.at(i).get()));
    }
    owner->values.clear();
    owner->nodes.clear(0);
    owner->held.clear();
    owner->active = 0;
}
