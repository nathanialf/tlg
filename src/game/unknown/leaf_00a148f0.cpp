/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_attachingprojectileext.h"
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

/* the script's object is read into a pointer of the component's own type (the slot the
 * reader fills), so the object and the component found are one variable with no conversion
 * between them: the link, with the walk in line, then knows the object is not null where its
 * own type is the hit (the block read the type from it) and goes past the null test (`je
 * 0xa14b84` in FUN_00a14a60); a parent's hit comes out of the walk's loop and meets it
 * (0xa14b7f). A component converted from an Object016b9108 slot meets the test on both. */
int FUN_00a148f0(lua_State *state) /* derived name */
{
    bool attached = false;
    Component00503fb0 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, reinterpret_cast<Object016b9108 **>(&object));
    if (object) {
        Component00503fb0 *component = 0;
        if (object->isKindOf(D_5823930))
            component = object;
        else if (object->isKindOf(D_5939080))
            component = static_cast<Object016b85e0 *>(static_cast<Object016b9108 *>(object))
                            ->findComponent(D_5823930);
        if (component)
            attached = static_cast<AttachingProjectileExt *>(component)->attached7c != 0;
    }
    pushBoolean(state, attached);
    return 1;
}
