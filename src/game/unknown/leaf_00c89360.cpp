/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"

/* derived names: pushes an object to the script stack as the one user value
 * that stands for it. The registry holds, under the address 0x151e502, a
 * table with weak values ("__mode" "v") of the user values made so far,
 * keyed by the object's address: made on first use (0x801 hash entries).
 * An object found there is pushed as it is; else a new user value holds a
 * counted reference to it (a PropertyHandle00c91760, its name empty), with
 * the metatable the registry holds under 0x151e4fe for the objects whose
 * type derives from the type the pointer at 0x5939080 holds, under 0x151e4fb
 * for the rest, and is kept in the table. A null object pushes nil. */
extern const char D_151e4fb;    /* derived name: the key of the other objects' metatable */
extern const char D_151e4fe;    /* derived name: the key of the derived objects' metatable */
extern const char D_151e502;    /* derived name: the key of the table of user values */
extern const char D_14cb8ee[2]; /* derived name: the weak mode, values */
extern const char D_15beaf0[7]; /* derived name: the mode's key */
extern Type00503fb0 *D_5939080; /* derived name */

/* derived name: Lua's lua_pushlightuserdata */
static inline void pushLightUserdata(lua_State *state, const void *pointer)
{
    HksObject *top = state->top;
    top->value.pointer = const_cast<void *>(pointer);
    top->type = 2;
    state->top = top + 1;
}

/* derived name: the key on the stack's top replaced by the value a table
 * holds at it (FUN_00db7fd0), type and value by field */
static inline void getTableValue(lua_State *state, const HksObject &table)
{
    HksObject result = FUN_00db7fd0(state, table.type, table.value.pointer, state->top - 1);
    HksObject *slot = state->top - 1;
    slot->type = result.type;
    slot->value = result.value;
}

/* derived name: Lua's lua_setmetatable(state, -2) */
static inline void setMetatableBelow(lua_State *state)
{
    if (state->top - 2 >= state->base) {
        FUN_00d971b0(state, state->top - 2, state->top - 1);
        state->top--;
    }
}

/* derived name: whether the value on the stack's top is a table or a
 * structure (tags 5 and 12; not for an empty frame) */
static inline bool topIsTable(lua_State *state)
{
    const HksObject *value = state->top - 1;
    const int type = value >= state->base ? value->type & 0xf : -1;
    return type == 5 || type == 12;
}

/* derived name: whether the value on the stack's top is nil (not for an
 * empty frame) */
static inline bool topIsNil(lua_State *state)
{
    const HksObject *value = state->top - 1;
    return value >= state->base && (value->type & 0xf) == 0;
}

/* derived name: Lua's lua_replace(state, -2): the value on the top moved
 * into the slot below it */
static inline void replaceBelow(lua_State *state)
{
    HksObject *top = state->top;
    top[-2] = top[-1];
    state->top = top - 1;
}

/* never in line (D106): the base calls it at each of its 83 sites in 61
 * functions, one of them with a null constant (`xor esi, esi` at 0x46bcf1,
 * FUN_0046bc50); there only the last arm is left, which this build puts in
 * line without the mark (FUN_0046bc50 at 216 bytes for the base's 200) */
NOINLINE void FUN_00c89360(lua_State *state, Object016b9108 *object) /* derived name */
{
    if (object) {
        pushLightUserdata(state, &D_151e502);
        getTableValue(state, state->global->registry);
        if (!topIsTable(state)) {
            state->top--;
            FUN_00d91880(state, 0, 0x801);
            FUN_00d91880(state, 0, 1);
            PUSH_KNOWN_STRING(state, D_14cb8ee);
            hksi_lua_checkstack(state, 2);
            PUSH_KNOWN_STRING(state, D_15beaf0);
            HksObject *top = state->top;
            HksObject value = top[-1];
            top[-1] = top[-2];
            top[-2] = value;
            state->top = top;
            FUN_00db84e0(state, top - 3, top - 2, top - 1);
            state->top -= 2;
            setMetatableBelow(state);
            pushLightUserdata(state, &D_151e502);
            top = state->top;
            *top = top[-2];
            state->top = top + 1;
            FUN_00db84e0(state, &state->global->registry, top - 1, top);
            state->top -= 2;
        }
        pushLightUserdata(state, object);
        getTableValue(state, state->top[-2]);
        if (topIsNil(state)) {
            state->top -= 2;
            addReference(object);
            PropertyHandle00c91760 *handle =
                new (FUN_00dba890(state, sizeof(PropertyHandle00c91760))) PropertyHandle00c91760;
            handle->object = object;
            if (object->isKindOf(D_5939080))
                setMetatable(state, &D_151e4fe);
            else
                setMetatable(state, &D_151e4fb);
            pushLightUserdata(state, &D_151e502);
            getTableValue(state, state->global->registry);
            pushLightUserdata(state, object);
            HksObject *top = state->top;
            *top = top[-3];
            state->top = top + 1;
            FUN_00db84e0(state, top - 2, top - 1, top);
            state->top -= 3;
            return;
        }
        replaceBelow(state);
    } else {
        pushNil(state);
    }
}
