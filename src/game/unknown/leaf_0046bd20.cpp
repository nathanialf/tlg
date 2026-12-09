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
struct Component0046bd20 : Component00503fb0 { /* derived name */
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

/* derived names: a script C function: for a node argument whose +0x24 has
 * bit 0 set and that has an Object016a9b50 component, true when that
 * component's second name is the name at 0x57d6b54, else, when the node
 * has a component of the type D_57d4a68 points to, whether a kind is 10:
 * its record's (+0x390, false with none) while its part's state is 0 or
 * -1, its own at +0x368 otherwise. Pushes that and false; returns 2. */
// NONMATCHING: mini (with func_00503fb0.cpp) 505 bytes against 520, 139/142 (round 1107E): the
// value is an int pushed as it is, so the failure block zeroes it as the base does (`xor ecx, ecx;
// mov [rax+8], ecx`). Residual: the two kind arms share one `sete al` and one `movzx ecx, al` here
// (the arms' zexts folded through their join), where the base widens in each arm (`sete al; movzx
// ecx, al; jmp`, and `xor eax, eax; movzx ecx, al` for no record); the first lookup's loop has
// count, index and found in eax, ecx, edx where the base has ecx, edx, eax (leaf_00469d40.cpp's
// class). Round 1113E: pushBooleanInt is a helper written for this call site to move a widening
// and cannot stand in a row. No push in the tree takes the boolean as an int: tlg_hks.h's
// pushBoolean takes a bool (it widens at the store), and its only int push, pushInteger, stores a
// number (tag 3). Lua's own lua_pushboolean takes an int; a row needs the push the tree's other
// functions use with the int from this function's own variable, which means that form of
// pushBoolean in tlg_hks.h (465 units include it, so it is not changed in a round).
// Round 1662E (1 compile): the out-of-line lua_pushboolean(state, result) of hks_lua_pushboolean.cpp
// (its `b != 0` made by the link) is 61/142, 513 bytes: the arms' values fold to one bool widened
// once at the join and the second lookup's loop is laid out before the first's exit; excluded.
int FUN_0046bd20(lua_State *state) /* derived name */
{
    int result = 0;
    if (Object016b9108 *object = activeNodeArgument(state)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        Object016b9108 *found = node->component(D_57d5968);
        if (found) {
            if (static_cast<Object016a9b50 *>(found)->name38 == D_57d6b54) {
                result = 1;
            } else if (Component0046bd20 *component =
                           static_cast<Component0046bd20 *>(node->component(D_57d4a68))) {
                const int partState = component->part370->state84;
                if (partState == -1 || partState == 0)
                    result = component->record390 && component->record390->kind10 == 10;
                else
                    result = component->kind368 == 10;
            }
        }
    }
    pushBooleanInt(state, result);
    pushBoolean(state, false);
    return 2;
}
