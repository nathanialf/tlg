/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: the script C function "Soldier_SetAreaCost"
 * (FUN_002212a0's registration, lea at 0x222eeb): with two arguments, the
 * first an object of the type D_57d4a68 points to (leaf_0046b9f0.cpp's
 * component) and the second a table, each entry of the table whose key is a
 * number and whose value is a table with a number "cost" above 0 sets that
 * cost for the area of the key (0 to 63) in the component's costs at +0x110
 * and its bit in the mask at +0x220. Returns 0. */
class Soldier00466bc0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xec];
    float areaCosts[64]; /* +0x110 */
    u64 areaCostMask;    /* +0x220 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* derived name: Lua's lua_next for the table at an argument: the key on
 * the stack's top replaced by the next key and its value, or popped at the
 * end */
static inline bool nextEntry(lua_State *state, int argument)
{
    HksObject *key = state->top - 1;
    FUN_00db9700(state, state->base + (argument - 1), key, state->top);
    state->top = key + 2;
    if ((key->type & 0xf) == 0) {
        state->top = key;
        return false;
    }
    return true;
}

/* derived name: whether a value is a structure (12) or a table (5) */
static inline bool isTable(const HksObject *value)
{
    const int type = value->type & 0xf;
    return type == 12 || type == 5;
}

/* the object when it is a soldier (its type D_57d4a68 or one derived from it), else null: the
 * cast is its own function, so its choice is made before it is held in line (cookbook 16862) */
static inline Soldier00466bc0 *castSoldier(Object016b9108 *object) /* derived name */
{
    return object->isKindOf(D_57d4a68) ? static_cast<Soldier00466bc0 *>(object) : 0;
}

// NONMATCHING: 54/183 in the mini with func_00503fb0.cpp alone (round 903E), 708 bytes against 638, the frame
// 0x48 against 0x38: the cast is now its own function (cookbook 16862, for the walk's ending flag and `cmovne`);
// not judged past the frame, the script's callees not being in that mini. Before: the area's conversion and the
// cost's compare are placed later in the base.
int FUN_00466bc0(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 2)
        return 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    Soldier00466bc0 *soldier = object ? castSoldier(object) : 0;
    const HksObject *areas = state->base + 1;
    if (!(areas < state->top) || !isTable(areas))
        return 0;
    pushNil(state);
    while (nextEntry(state, 2)) {
        HksObject *key;
        if (!indexToHksObjectUnchecked(state, -2, &key) && FUN_00db70c0(state, key)) {
            const int area = (int)numberAtUnchecked(state, -2);
            HksObject *value;
            if (!indexToHksObjectUnchecked(state, -1, &value) && isTable(value)) {
                const HksObject table = *value;
                pushString(state, "cost");
                const HksObject field = FUN_00db8210(state, table, state->top[-1]);
                HksObject *top = state->top - 1;
                *top = field;
                state->top = top + 1;
                HksObject *cost;
                if (!indexToHksObjectUnchecked(state, -1, &cost) && FUN_00db70c0(state, cost)) {
                    const float number = numberAtUnchecked(state, -1);
                    if (number > 0.0f && (unsigned)area < 64) {
                        soldier->areaCosts[area] = number;
                        soldier->areaCostMask |= 1ull << area;
                    }
                }
                pop(state, 1);
            }
        }
        pop(state, 1);
    }
    return 0;
}
