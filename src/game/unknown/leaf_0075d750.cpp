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
// NONMATCHING: in a mini with func_00503fb0.cpp, 575 bytes for 569 (round 1220C, 2 compiles), every block in the
// base's order (the first search before the unswitched loops, nextComponent's folded first drop): the
// allocation of the found component and skipMarked swapped, the base keeps the found one in its frame slot
// (`mov [rbp-0x30], rax` stored on each way out, one `cmp [rbp-0x30], 0` at the end) and skipMarked in r14d,
// the build the other way; FUN_002a45c0's residual class
int FUN_0075d750(Object016b85e0 *node, const Array05943280<Name> *names,
                 int skipMarked) /* derived name */
{
    Component00503fb0 *found = 0;
    if (node) {
        unsigned next = 0;
        for (Component00503fb0 *each = node->nextComponent(D_581b510, next); each;
             each = node->nextComponent(D_581b510, next)) {
            GameObjectExt *component = static_cast<GameObjectExt *>(each);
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
