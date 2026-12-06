/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived name: the key on the stack's top replaced by the value a table
 * holds at it (FUN_00db7fd0), type and value by field (leaf_00c89360.cpp's) */
static inline void getTableValue(lua_State *state, const HksObject &table)
{
    HksObject result = FUN_00db7fd0(state, table.type, table.value.pointer, state->top - 1);
    HksObject *slot = state->top - 1;
    slot->type = result.type;
    slot->value = result.value;
}

/* derived name: whether the value on the stack's top is a table or a
 * structure (tags 5 and 12; not for an empty frame; leaf_00c89360.cpp's) */
static inline bool topIsTable(lua_State *state)
{
    const HksObject *value = state->top - 1;
    const int type = value >= state->base ? value->type & 0xf : -1;
    return type == 5 || type == 12;
}

/* FUN_00c8bc30: a mask of nineteen bits written into the table a field of
 * the table at the stack's top names: the field's value read (the name's
 * string as the key), and when it is a table each bit stored in it as a
 * boolean under its number, 1 to 19; the field's value popped. derived name */
void FUN_00c8bc30(lua_State *state, const char *name, u32 mask)
{
    pushString(state, name);
    getTableValue(state, state->top[-2]);
    if (topIsTable(state)) {
        for (int i = 0; i < 19; ++i) {
            pushNumber(state, i + 1);
            pushBoolean(state, (mask & (1 << i)) != 0);
            setTable(state);
        }
    }
    state->top -= 1;
}
