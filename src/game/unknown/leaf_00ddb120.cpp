/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"

/* hksi_lua_getlocal and hksi_lua_getupvalue (leaf_00d96010.cpp,
 * leaf_00d96220.cpp) */
const char *FUN_00d96010(lua_State *s, const lua_Debug *ar, int n);
const char *FUN_00d96220(lua_State *s, int funcindex, int n);

/* derived name: an __index of the debugger's: the key looked up among the
 * locals of the frame its second upvalue describes (a lua_Debug held as a
 * userdata; the temporaries, named from "(", skipped), then among the
 * upvalues of the function its third upvalue holds (the C functions'
 * unnamed ones skipped), then in the table its first upvalue holds; the
 * value found left on the stack's top */
int FUN_00ddb120(lua_State *s)
{
    const char *key = toLString(s, 2, 0);
    const lua_Debug *ar = static_cast<const lua_Debug *>(toUserdataAt(s, lua_upvalueindex(2)));
    const char *name;
    for (int i = 1; (name = FUN_00d96010(s, ar, i)) != 0; i++) {
        if (name[0] != '(' && strcmp(name, key) == 0)
            return 1;
        s->top--;
    }
    for (int i = 1; (name = FUN_00d96220(s, lua_upvalueindex(3), i)) != 0; i++) {
        if (name[0] != 0 && strcmp(name, key) == 0)
            return 1;
        s->top--;
    }
    const HksObject *table = &static_cast<HksCClosure *>(s->base[-1].value.pointer)->upvalues[0];
    const HksObject value = FUN_00db7fd0(s, table->type, table->value.pointer, s->top - 1);
    s->top[-1] = value;
    return 1;
}
