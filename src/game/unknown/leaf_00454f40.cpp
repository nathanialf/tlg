/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rig00ca30a0.h"

/* derived name: whether the part of the node the name at 0x57d5368 names
 * in the object's rig (the object of the type D_59453d8 points to) has the
 * state 1: written as nested ifs (as leaf_00455050.cpp and matched
 * leaf_0046c3e0.cpp), the found flag and the state unset on a failure (the
 * base's one failure block and `and al, cl`) */
bool FUN_00454f40(Object016b9108 *object) /* derived name */
{
    bool found = false;
    int state;
    if (object && object->isKindOf(D_59453d8)) {
        if (Object016d2178 *ragdoll = FUN_00ca30a0(object)) {
            if (Object016b85e0 *named = ragdoll->node(D_57d5368)) {
                Part05945e10 *part = static_cast<Part05945e10 *>(
                    static_cast<Object016b9108 *>(named->component(D_5945e10)));
                if (part) {
                    state = part->state58;
                    found = true;
                }
            }
        }
    }
    return found && state == 1;
}
