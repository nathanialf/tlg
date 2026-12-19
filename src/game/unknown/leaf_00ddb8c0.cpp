/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_getlocal (leaf_00d96010.cpp) and the value's text pushed
 * without a metamethod (FUN_00dd54f0, derived name, its body not written) */
const char *FUN_00d96010(lua_State *s, const lua_Debug *ar, int n);
void FUN_00dd54f0(lua_State *state, int argument);

/* derived name: the VM's panic function (the messages are facts): the
 * main thread's name, the error on the stack's top and the traceback,
 * each call's function, source and line and its locals' values, printed
 * through the global print function; past the last call it halts
 * (hksHalt, the base's `ud2`), a panic never returns */
int FUN_00ddb8c0(lua_State *s) /* derived name */
{
    const char *message = stringAtUnchecked(s, -1);
    HksGlobal::PrintFunction print = s->global->print;
    print(s, "Havok Script Panic - Main State: %s - State name: %s\n\n",
          FUN_00d964f0(s->global->mainThread), FUN_00d964f0(s->global->mainThread));
    print(s, "Unprotected error (%s)\n\n", message);
    print(s, "Full Traceback:\n\n");
    lua_Debug ar;
    for (int level = 1; hksi_lua_getstack(s, level, &ar); ++level) {
        ar.name = "?";
        FUN_00d908f0(s, "Snlu", &ar);
        print(s, "Function %s() %s Line %d\n", ar.name, ar.short_src, ar.currentline);
        const char *name;
        for (int i = 1; (name = FUN_00d96010(s, &ar, i)) != 0; ++i) {
            FUN_00dd54f0(s, -1);
            print(s, "    Local %2d: %s = %s\n", i, name, stringAtUnchecked(s, -1));
            --s->top;
        }
    }
    hksHalt();
    return 0;
}
