/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_581b510; /* derived name: the "AreaFx" component's type */

/* derived name: whether the node has a component of the type D_581b510
 * points to whose name at +0x54 is one of `names`; with `skipMarked` only
 * one with bit 0 of its flags (+0x5c) clear and its int at +0x30 non-zero
 * counts (FUN_002a45c0's tests); false without a node */
// NONMATCHING: 569 bytes for 569, 161 of 162 instructions in the base's order, 160 equal (round
// 2890F, in a mini): the first store of nothing (0x75d7ea) stands one instruction late, behind the
// component's test. `found` is of the root class: the hits then share the block that keeps the
// component (0x75d96b, reached from 0x75d843 and 0x75d903). Refuted (round 2904S): the
// component itself as the answer (503 bytes, 118 of 162 aligned). Refuted (round 2910S): the walk as
// one `while` with the component declared in its test (the same 160 equal, the store still late).
int FUN_0075d750(Object016b85e0 *node, const Array05943280<Name> *names,
                 int skipMarked) /* derived name */
{
    Object016b9108 *found = 0;
    if (node) {
        unsigned next = 0;
        for (GameObjectExt *component =
                 static_cast<GameObjectExt *>(node->nextComponent(D_581b510, next));
             component;
             component = static_cast<GameObjectExt *>(node->nextComponent(D_581b510, next))) {
            if (skipMarked && ((component->flags5c & 1) || component->unknown30 == 0))
                continue;
            if (names->contains(component->name)) {
                found = component;
                break;
            }
        }
    }
    return found != 0;
}
