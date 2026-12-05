/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the math library's C functions, its table's entries */
int FUN_00de6b60(lua_State *state); /* derived name */
int FUN_00de6c40(lua_State *state); /* derived name */
int FUN_00de6d20(lua_State *state); /* derived name */
int FUN_00de6e00(lua_State *state); /* derived name */
int FUN_00de6ee0(lua_State *state); /* derived name */
int FUN_00de7030(lua_State *state); /* derived name */
int FUN_00de7110(lua_State *state); /* derived name */
int FUN_00de71f0(lua_State *state); /* derived name */
int FUN_00dbf3f0(lua_State *state); /* derived name */
int FUN_00de72d0(lua_State *state); /* derived name */
int FUN_00de73b0(lua_State *state); /* derived name */
int FUN_00de7490(lua_State *state); /* derived name */
int FUN_00dbf760(lua_State *state); /* derived name */
int FUN_00dbf870(lua_State *state); /* derived name */
int FUN_00de75e0(lua_State *state); /* derived name */
int FUN_00de76c0(lua_State *state); /* derived name */
int FUN_00dbfbd0(lua_State *state); /* derived name */
int FUN_00dbfd00(lua_State *state); /* derived name */
int FUN_00dbfe30(lua_State *state); /* derived name */
int FUN_00de77a0(lua_State *state); /* derived name */
int FUN_00dbff40(lua_State *state); /* derived name */
int FUN_00dc0020(lua_State *state); /* derived name */
int FUN_00dc0190(lua_State *state); /* derived name */
int FUN_00de78f0(lua_State *state); /* derived name */
int FUN_00de79f0(lua_State *state); /* derived name */
int FUN_00de7ad0(lua_State *state); /* derived name */
int FUN_00de7bb0(lua_State *state); /* derived name */
int FUN_00de7c90(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bcb30[29] = {
#include "gen/D_16bcb30.inc"
};

void FUN_00ddc6b0(lua_State *state, const char *name, const HksLibraryEntry *entries,
                  int count); /* derived name */

/* derived name: Lua's lua_getfield(state, -1, k) as the math library's
 * opener writes it (no test of the state): the value of the table on the
 * stack's top under a key pushed, the table read before the key is pushed */
static inline void getField(lua_State *s, const char *k)
{
    const HksObject table = s->top[-1];
    pushString(s, k);
    const HksObject value = FUN_00db8210(s, table, s->top[-1]);
    HksObject *top = s->top - 1;
    *top = value;
    s->top = top + 1;
}

/* derived names: opens the script library "math" (Lua's luaopen_math):
 * registers the C functions of its table (0x16bcb30) under that name, sets
 * its pi and huge, and its mod to its fmod; returns one result. A C function
 * itself, in the table of library openers at 0x16bd1a0 (its pointer at
 * 0x16bd2c0). */
int FUN_00dc01b0(lua_State *s)
{
    FUN_00ddc6b0(s, "math", D_16bcb30, 1);
    pushNumber(s, 3.14159265358979323846f);
    setField(s, "pi");
    pushNumber(s, __builtin_huge_valf());
    setField(s, "huge");
    getField(s, "fmod");
    setField(s, "mod");
    return 1;
}
