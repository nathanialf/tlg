/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "PhysicsIsAttachedProjectile"
 * (registered at 0x1d2fdb): the first argument an object whose type is the
 * one the pointer at 0x5823930 holds, or a node (D_5939080's type) that has
 * a component of it: whether that component's byte at +0x7c is set, pushed
 * as a boolean (false with no such component). Returns 1. As
 * leaf_00a14a60.cpp's family. */
extern const Type00503fb0 *D_5823930; /* derived name: the component's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

// NONMATCHING: 40/103 (round 710E, two module compiles): the base keeps the found component
// in r13 with the walk's direct hit going straight to the byte test and a separate block for
// the null object's false; the family's residual (leaf_00a14a60.cpp) plus the push's merge
int FUN_00a148f0(lua_State *state) /* derived name */
{
    bool attached = false;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object) {
        Component00503fb0 *component = 0;
        if (object->isKindOf(D_5823930))
            component = static_cast<Component00503fb0 *>(object);
        else if (object->isKindOf(D_5939080))
            component = static_cast<Object016b85e0 *>(object)->findComponent(D_5823930);
        if (component)
            attached = component->attached7c != 0;
    }
    pushBoolean(state, attached);
    return 1;
}
