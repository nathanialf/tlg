/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_component00469b70.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

/* derived name: a script C function: for a node argument (of the type
 * D_5939080 points to or one derived from it) whose component of the type
 * D_57d4a68 points to has no node at +0x360, pushes the object
 * FUN_0045cb70 finds for the second argument's name, else null; then nil.
 * Returns 2. */
// NONMATCHING: 442 bytes against 453 in a mini with func_00503fb0.cpp (round 1097E, 1 compile):
// every instruction the base's but one select: after the name's release the base tests the found
// object and selects it over itself (`test r15, r15; cmove r15, r15` at 0x469cee, a select of the
// object and null; model, not compiled: formed after the last InstCombine), the source form not
// found; with FUN_0045cb70's body (leaf_0045cb70.cpp) in the mini it is the same (round 1103E)
int FUN_00469b70(lua_State *state) /* derived name */
{
    Object016b9108 *found = 0;
    if (Object016b9108 *object = nodeArgument(state)) {
        Component00469b70 *component = static_cast<Component00469b70 *>(
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68));
        if (component && !component->unknown360) {
            Name name = nameArgument(state, 2);
            found = FUN_0045cb70(component, name.index);
        }
    }
    FUN_00c89360(state, found);
    pushNil(state);
    return 2;
}
