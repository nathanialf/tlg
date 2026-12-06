/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rig00ca30a0.h"

extern const Name D_57d536c; /* derived name: the name of the state 1 */

/* derived name: sets the state of the part of the node the name at
 * 0x57d5368 names in the node's rig (the node of the type D_59453d8 points
 * to): 1 when the name is the one at 0x57d536c, else 0, its flag bit 0
 * set */
// NONMATCHING: mini (with func_00503fb0.cpp) 290 bytes against 291, 70/82 (round 1113E, written
// as nested ifs as matched leaf_0046c3e0.cpp: the part search's loop registers now the base's),
// registers only: the name in rbx and the part's type in r15 where the base has r15 and rbx.
void FUN_00455050(Object016b85e0 *node, Name *name) /* derived name */
{
    if (node && node->isKindOf(D_59453d8)) {
        if (Rig00ca30a0 *rig = FUN_00ca30a0(node)) {
            if (Object016b85e0 *named = rig->node(D_57d5368)) {
                Part05945e10 *part = static_cast<Part05945e10 *>(
                    static_cast<Object016b9108 *>(named->component(D_5945e10)));
                if (part) {
                    part->state58 = *name == D_57d536c;
                    part->flags |= 1;
                }
            }
        }
    }
}
