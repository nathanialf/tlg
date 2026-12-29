/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a9b50.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_57d5968; /* derived name: Object016a9b50's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern const Name D_57d6b54;    /* derived name */

/* the node the frame's first argument holds when its bit 0 at +0x24 is set,
 * else null: nodeArgument's reader (tlg_game_command003e4440.h) with the
 * flag tested inside, so the null object, the failed walk and the clear
 * flag leave through one block (`xor ecx, ecx` before the push) */
static inline Object016b9108 *activeNodeArgument(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080) ||
        !(static_cast<Object016b85e0 *>(object)->unknown24 & 1))
        return 0;
    return object;
}

/* derived name: Lua's lua_pushboolean by its argument, an int stored as it
 * is (tag 1), as leaf_0046c710.cpp: the value pushed is 0 or 1 already */
static inline void pushBooleanInt(lua_State *state, int b)
{
    HksObject *top = state->top;
    top->value.boolean = b;
    top->type = 1;
    state->top = top + 1;
}

/* derived names: the script C function "SoldierMission_HasMirrorShield"
 * (registered at 0x22333e): for a node argument whose +0x24 has
 * bit 0 set and that has an Object016a9b50 component, true when that
 * component's second name is the name at 0x57d6b54, else, when the node
 * has a component of the type D_57d4a68 points to, whether a kind is 10:
 * its record's (+0x390, false with none) while its part's state is 0 or
 * -1, its own at +0x368 otherwise. Pushes that and false; returns 2. */
// NONMATCHING: mini (with func_00503fb0.cpp) 520 bytes as the base, 130/142, every block the base's.
// Left: registers of the first look-up alone (0x46be11 to 0x46be67): count, index and found object in
// ecx, edx and eax where this build has eax, ecx and edx. The allocator takes the longest range first:
// here the count (592 slots; index and object 576 each). INFERRED: in the base the object's range was
// the longest; its bytes show no further use of it. findComponent() for component() gives the same
// bytes. The state
// is read by the switch itself: a local for it joins the two arms' widening (505 bytes). pushBooleanInt
// is written for this call: a row needs a push of tlg_hks.h that takes the int
// Round 2998D (r880): the first component as `object ? ... : 0`, tested behind, gives the same code, 130 of 142.
int FUN_0046bd20(lua_State *state) /* derived name */
{
    int result = 0;
    if (Object016b9108 *object = activeNodeArgument(state)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        if (Object016b9108 *found = node->component(D_57d5968)) {
            if (static_cast<Object016a9b50 *>(found)->name38 == D_57d6b54) {
                result = 1;
            } else if (SimpleSoldierAi2Ext *component =
                           static_cast<SimpleSoldierAi2Ext *>(node->component(D_57d4a68))) {
                switch (component->modes->state84) {
                case -1:
                case 0:
                    result = component->state390 && component->state390->kind == 10;
                    break;
                default:
                    result = component->unknown368 == 10;
                    break;
                }
            }
        }
    }
    pushBooleanInt(state, result);
    pushBoolean(state, false);
    return 2;
}
