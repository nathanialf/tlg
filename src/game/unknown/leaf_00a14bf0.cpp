/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "PhysicsSetAPFlag_BusyLookAt" (registered at
 * 0x1d3032): with two arguments, the first an object whose type is the one the
 * pointer at 0x5823930 holds, or a node (D_5939080's type) that has a
 * component of it, flag 0x20 of that component is set when the second
 * argument is true and cleared when it is false. Returns 0. The family:
 * FUN_00a14a60, FUN_00a14bf0, FUN_00a14d80 and FUN_00a14f10, one flag each. */
extern const Type00503fb0 *D_5823930; /* derived name: the component's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

// NONMATCHING: one branch target (114/115 in the module, the base's size): the walk's direct
// hit (the type itself) skips the component's null test in the base (`je` past `test r12, r12`)
// while its hit in the parent loop meets it; here both hits meet the test (round 710E: an
// if/else-if chain with a null start threads both, kindOf and component() keep a register less)
int FUN_00a14bf0(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 2) {
        Object016b9108 *object = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &object);
        if (object) {
            Component00503fb0 *component = static_cast<Component00503fb0 *>(object);
            if (!object->isKindOf(D_5823930)) {
                if (!object->isKindOf(D_5939080))
                    return 0;
                component = static_cast<Object016b85e0 *>(object)->findComponent(D_5823930);
            }
            if (component) {
                const bool on = toBoolean(state, 2);
                const unsigned flags = component->flags34;
                component->flags34 = on ? flags | 0x20 : flags & ~0x20u;
            }
        }
    }
    return 0;
}
