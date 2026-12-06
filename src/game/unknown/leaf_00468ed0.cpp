/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "Soldier_PickupWeapon" (FUN_002212a0
 * registers it through FUN_00c89b70, lea at 0x2230c0): reads its first and
 * second arguments as objects through FUN_00c8c290 with readers of the frame
 * (as leaf_002b0b70.cpp's); when both are nodes of the type D_5939080 points
 * to (or one derived from it), the first's first component of the type
 * D_57d4a68 points to is handed to FUN_0045c530 with the second (the weapon:
 * FUN_0045c530 compares it with the pointer at the component's +0x360);
 * returns 0 (no results). The C function's own name is unknown. */
struct ArgumentReader00c8c290 { /* derived name */

    /* a reader at an argument of the frame (0 the first), its index taken
     * from the top: the argument less the count of arguments */
    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
bool FUN_0045c530(Component00503fb0 *component, Object016b9108 *weapon);    /* derived name */

/* derived name: the object an argument of the frame holds, read through
 * FUN_00c8c290 */
static inline Object016b9108 *objectArgument(lua_State *state, int argument)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, argument);
    FUN_00c8c290(&reader, &object);
    return object;
}

int FUN_00468ed0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state, 0);
    if (object && object->isKindOf(D_5939080)) {
        Object016b9108 *weapon = objectArgument(state, 1);
        if (weapon && weapon->isKindOf(D_5939080)) {
            if (Component00503fb0 *component =
                    static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68))
                FUN_0045c530(component, weapon);
        }
    }
    return 0;
}
