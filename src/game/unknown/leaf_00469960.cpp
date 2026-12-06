/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_component0045b950.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a script C function: when the first argument is a node of
 * the type D_5939080 points to (or one derived from it) with a component of
 * the type D_57d4a68 points to, takes the second argument's name and, with
 * a true third argument, the joint's child FUN_0045b950 finds for the
 * component, else the node at the component's +0x360; pushes that node when
 * it is there and the name is empty, the node has no record under the key
 * D_57d57b0 or its record carries the name, else nil. Returns 1, else 0. */
struct Component00469960 : Component0045b950 { /* derived name */
    u8 unknownc8[0x360 - sizeof(Component0045b950)];
    Object016b85e0 *unknown360; /* +0x360 */
};

struct Record002a45c0 { /* derived name */
    u8 unknown0[0x58];
    Name name; /* +0x58 */
};

Record002a45c0 *FUN_002a45c0(Object016b85e0 *node, const Name *key,
                             int unknown2); /* derived name */

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern Name D_57d57b0;          /* derived name: the key of a node's record */

// NONMATCHING: mini (with func_00503fb0.cpp) 529 bytes against 527, every block in the base's order.
// Left: registers only: the node and the result share r13 and the component takes r12 where the base
// has r12 and r13, and the base keeps the guard's address in r12 across the push (`mov r12, rbx`,
// `mov rbx, r12`) where this build reads it again
int FUN_00469960(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    Component00469960 *component = static_cast<Component00469960 *>(
        static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
    if (!component)
        return 0;
    Name name = nameArgument(state, 2);
    Object016b85e0 *node = toBoolean(state, 3) ? FUN_0045b950(component) : component->unknown360;
    const Record002a45c0 *record;
    if (node &&
        (name.index == 0 || !(record = FUN_002a45c0(node, &D_57d57b0, 0)) || record->name == name))
        FUN_00c89360(state, node);
    else
        pushNil(state);
    return 1;
}
