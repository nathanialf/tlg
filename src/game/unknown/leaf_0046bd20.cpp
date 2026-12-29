/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a9b50.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: the part at +0x370 of the component of the type D_57d4a68
 * points to: a state at +0x84 */
struct Part0046bd20 { /* derived name */
    u8 unknown0[0x84];
    int state84; /* +0x84 */
};

/* derived names: the record at +0x390 of the same component: a kind at
 * +0x10 */
struct Record0046bd20 { /* derived name */
    u8 unknown0[0x10];
    int kind10; /* +0x10 */
};

/* derived names: the component of the type D_57d4a68 points to, as far as
 * FUN_0046bd20 reads it */
struct Component0046bd20 : Object01343880 { /* derived name */
    u8 unknown34[0x334];
    int kind368; /* +0x368 */
    u8 unknown36c[0x4];
    Part0046bd20 *part370; /* +0x370 */
    u8 unknown378[0x18];
    Record0046bd20 *record390; /* +0x390 */
};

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
            } else if (Component0046bd20 *component =
                           static_cast<Component0046bd20 *>(node->component(D_57d4a68))) {
                switch (component->part370->state84) {
                case -1:
                case 0:
                    result = component->record390 && component->record390->kind10 == 10;
                    break;
                default:
                    result = component->kind368 == 10;
                    break;
                }
            }
        }
    }
    pushBooleanInt(state, result);
    pushBoolean(state, false);
    return 2;
}
