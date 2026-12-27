/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_forcefield00a12cb0.h"
#include "tlg_hks.h"
#include "tlg_hks_gettop.h"
#include "tlg_hks_string.h"

struct Property00e78f90;

/* derived names: a reader of the frame's values at a script index (as leaf_00470da0.cpp's): from 1
 * counted from the first argument, made relative to the top; zero or below taken as it is */
struct ArgumentReader00c8c290 { /* derived name */

    ArgumentReader00c8c290(lua_State *state_, int at)
        : state(state_), property(0), index(at), unknown14(0), unknown18(0)
    {
        index = index > 0 ? index - hksi_lua_gettop(state_) - 1 : index;
    }

    lua_State *state;                 /* +0x0 */
    const Property00e78f90 *property; /* +0x8 */
    int index;                        /* +0x10 */
    int unknown14;                    /* +0x14 */
    int unknown18;                    /* +0x18 */
};

void FUN_00c8edb0(ArgumentReader00c8c290 *reader, Float4A *vector); /* derived name */

/* derived name: the value of a table under a string key pushed in the key's place, the table read
 * before the key is pushed (leaf_00a2eaa0.cpp's) */
template <size_t N>
static inline void getField(lua_State *state, HksObject table, const char (&key)[N])
{
    FUN_013aacc0(state, key, N - 1);
    const HksObject field = FUN_00db8210(state, table, state->top[-1]);
    HksObject *slot = state->top - 1;
    *slot = field;
    state->top = slot + 1;
}

/* derived names: whether the value at an index is nil, whether it is a number (leaf_00c91140.cpp's) */
static inline bool isNilAtUnchecked(lua_State *state, int index)
{
    HksObject *value;
    if (indexToHksObjectUnchecked(state, index, &value))
        return false;
    return (value->type & 0xf) == 0;
}

static inline int isNumberAtUnchecked(lua_State *state, int index)
{
    HksObject *value;
    if (indexToHksObjectUnchecked(state, index, &value))
        return 0;
    return FUN_00db70c0(state, value);
}

/* derived names: the rest of a force field read from the table that is the frame's first value, after
 * its shape (FUN_00a12cb0) and its force (FUN_00a13410): the place, the strength, the attenuation and
 * the time it lasts, without any of which a complete table is not taken; the delay and the two
 * offsets where they are numbers */
bool FUN_00a13970(ForceField00a12cb0 *field, lua_State *state, bool complete) /* derived name */
{
    getField(state, state->base[0], "c_pos");
    if (!isNilAtUnchecked(state, -1)) {
        Float4A *place = &field->c_pos;
        ArgumentReader00c8c290 reader(state, -1);
        FUN_00c8edb0(&reader, place);
    } else if (complete) {
        return false;
    }
    getField(state, state->base[0], "c_mag");
    if (isNumberAtUnchecked(state, -1))
        field->c_mag = numberAtUnchecked(state, -1);
    else if (complete)
        return false;
    getField(state, state->base[0], "c_attenuation");
    if (isNumberAtUnchecked(state, -1))
        field->c_attenuation = numberAtUnchecked(state, -1);
    else if (complete)
        return false;
    getField(state, state->base[0], "c_lifespan");
    if (isNumberAtUnchecked(state, -1))
        field->c_lifespan = numberAtUnchecked(state, -1);
    else if (complete)
        return false;
    getField(state, state->base[0], "c_delay");
    if (isNumberAtUnchecked(state, -1))
        field->c_delay = numberAtUnchecked(state, -1);
    getField(state, state->base[0], "c_offsetXZ");
    if (isNumberAtUnchecked(state, -1))
        field->c_offsetXZ = numberAtUnchecked(state, -1);
    getField(state, state->base[0], "c_offsetY");
    if (isNumberAtUnchecked(state, -1))
        field->c_offsetY = numberAtUnchecked(state, -1);
    return true;
}
