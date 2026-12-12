/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_curvekey00e64f00.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"

extern const char D_14b2cd2[5];  /* "type" */
extern const char D_15c0003[5];  /* "Line" */
extern const char D_15c0008[5];  /* "Step" */
extern const char D_15c000d[7];  /* "Spline" */
extern const char D_15c0014[9];  /* "valueIdx" */
extern const char D_15c001d[12]; /* "tangentIdx0" */
extern const char D_15c0029[12]; /* "tangentIdx1" */
extern const char D_14c33b5[5];  /* "time" */

void FUN_00db9700(lua_State *state, const HksObject *tbl, HksObject *key, HksObject *value);

/* derived name: Lua's lua_next for the table at an argument: the key on
 * the stack's top replaced by the next key and its value, or popped at the
 * end (as leaf_00466bc0.cpp's) */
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

/* derived name: the value of a table under a string key of a known length
 * pushed, the table read before the key is pushed (as leaf_00a2eaa0.cpp's) */
static inline void getField(lua_State *state, HksObject table, const char *key, size_t length)
{
    FUN_013aacc0(state, key, length);
    const HksObject field = FUN_00db8210(state, table, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = field;
    state->top = slot + 1;
}

/* derived names: Lua's lua_isnumber, lua_tonumber, lua_tointeger and
 * lua_isstring for an index from the stack's top: nothing below the frame's
 * base */
static inline bool isNumberFromTop(lua_State *state, int index)
{
    const HksObject *value = state->top + index;
    return value >= state->base && FUN_00db70c0(state, value);
}

static inline float numberFromTop(lua_State *state, int index)
{
    const HksObject *value = state->top + index;
    return value >= state->base ? FUN_00db6f40(state, value) : 0;
}

static inline int integerFromTop(lua_State *state, int index)
{
    const HksObject *value = state->top + index;
    return value >= state->base ? static_cast<int>(FUN_00db6f40(state, value)) : 0;
}

static inline bool isStringFromTop(lua_State *state, int index)
{
    const HksObject *value = state->top + index;
    if (!(value >= state->base))
        return false;
    const int type = value->type & 0xf;
    return type == 3 || type == 4;
}

/* derived names: reads a curve's keys from the script table at argument 4:
 * each entry under a number key is a table with "type" ("Line", "Step" or
 * "Spline", tested by the string's hash first, then by its text),
 * "valueIdx", for a spline "tangentIdx0" and "tangentIdx1", and "time";
 * the key is appended to the array. False, with one value more popped, when
 * an entry is not of that form or there is none. */
// NONMATCHING: 1416 bytes for 1364 in a mini with leaf_00db6f40.cpp and leaf_00e81bd0.cpp (round 1778D, 4
// compiles and one diagnostic): the body's blocks, calls, tests and stores are the base's (63 differing
// lines of 363 after normalising). Left: the loop is rotated here (FUN_00db9700 called before the loop and
// again at its end) where the base has it once at the loop's head with the stack's top stored from both
// entries (0xe64f48); the valueIdx spill and the registers follow from it. Lead (compile 2, the form kept in
// the scratch directory): with the table's index a PARAMETER and Lua's general index lookup in line (as
// leaf_00c91140.cpp's nextEntryAt) the head is too large to rotate when the unit is compiled and the loop
// comes out once (one call of FUN_00db9700, 1575 bytes with the lookup); the base's two-argument function
// with `add rsi, 0x30` is then that function after the link gave the index its constant 4 from both call
// sites (0xe658de and 0xe65c2f in FUN_00e65460, each passing the state and an array) and dropped the
// argument. A caller in the mini (a throwaway, not kept) did not make the mini's link do it (the function
// stays external there): a module question, and FUN_00e65460 (2530 bytes) has no unit.
bool FUN_00e64f00(lua_State *state, Array05943280<CurveKey00e64f00> *keys) /* derived name */
{
    int ok = 0;
    pushNil(state);
    while (nextEntry(state, 4)) {
        if (isNumberFromTop(state, -2)) {
            getField(state, state->top[-1], D_14b2cd2, 4);
            u16 type = 0;
            int spline = 0;
            if (isStringFromTop(state, -1)) {
                HashedString name;
                FUN_00e81bd0(&name, state, -1);
                if (name.hash == 0x404336f6 || strcmp(name.string, D_15c0003) == 0) {
                    type = 1;
                    ok = 1;
                } else if (name.hash == 0xf582c27c || strcmp(name.string, D_15c0008) == 0) {
                    type = 0;
                    ok = 1;
                } else if (name.hash == 0x24ec44f3 || strcmp(name.string, D_15c000d) == 0) {
                    type = 2;
                    spline = 1;
                    ok = 1;
                }
            }
            pop(state, 1);
            if (!ok)
                break;
            getField(state, state->top[-1], D_15c0014, 8);
            if (!isNumberFromTop(state, -1)) {
                pop(state, 1);
                ok = 0;
                break;
            }
            const int valueIdx = integerFromTop(state, -1);
            pop(state, 1);
            int tangentIdx0 = 0;
            int tangentIdx1 = 0;
            if (spline) {
                getField(state, state->top[-1], D_15c001d, 11);
                if (!isNumberFromTop(state, -1)) {
                    pop(state, 1);
                    ok = 0;
                    break;
                }
                tangentIdx0 = integerFromTop(state, -1);
                pop(state, 1);
                getField(state, state->top[-1], D_15c0029, 11);
                if (!isNumberFromTop(state, -1)) {
                    pop(state, 1);
                    ok = 0;
                    break;
                }
                tangentIdx1 = integerFromTop(state, -1);
                pop(state, 1);
            }
            getField(state, state->top[-1], D_14c33b5, 4);
            if (!isNumberFromTop(state, -1)) {
                pop(state, 1);
                ok = 0;
                break;
            }
            const float time = numberFromTop(state, -1);
            pop(state, 1);
            CurveKey00e64f00 key;
            key.type = type;
            key.valueIdx = valueIdx;
            key.tangentIdx0 = tangentIdx0;
            key.tangentIdx1 = tangentIdx1;
            key.time = time;
            keys->push(key);
            ok = 1;
        }
        pop(state, 1);
    }
    if (!ok) {
        pop(state, 1);
        return false;
    }
    return true;
}
