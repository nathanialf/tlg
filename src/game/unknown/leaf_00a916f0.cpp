/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks_string.h"

/* derived names: a script C function: reads its first argument as an object
 * through FUN_00c8c290; when it is of the type D_5829020 points to, its
 * node's first component of the type D_5814678 points to (found under the
 * node's read lock, component()) gives the names of its array at +0x2850.
 * Pushes a table with each name as a key to true and returns 1; returns 0
 * without an object, a node, a component or a name. */
struct Component00a916f0 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x27c4];
    Array05943280<Name> names; /* +0x2850 */
};

extern Type00503fb0 *D_5814678; /* derived name: the component's type */

int FUN_00a916f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state);
    if (!object)
        return 0;
    Component00503fb0 *holder =
        object->isKindOf(D_5829020) ? static_cast<Component00503fb0 *>(object) : 0;
    if (!holder)
        return 0;
    Object016b85e0 *node = holder->node;
    if (!node)
        return 0;
    Component00a916f0 *component = static_cast<Component00a916f0 *>(node->component(D_5814678));
    if (!component)
        return 0;
    const unsigned count = component->names.size();
    if (count == 0)
        return 0;
    FUN_00d91880(state, count, 0);
    for (unsigned i = 0; i < count; ++i) {
        pushString(state, component->names.at(i).string());
        pushBoolean(state, true);
        setTable(state);
    }
    return 1;
}
