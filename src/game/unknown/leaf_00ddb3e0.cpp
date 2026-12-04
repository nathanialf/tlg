/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's lua_settable at an index: the table there gets the
 * stack's top value under the key below it, then both are popped */
inline void setTableAt(lua_State *s, int index)
{
    HksObject *table = indexToHksObjectFast(s, index);
    HksObject *top = s->top;
    FUN_00db84e0(s, table, top - 2, top - 1);
    pop(s, 2);
}

/* derived names: the __newindex metamethod of the debugger's tables, made
 * a C closure with two upvalues under the name "debuggerNewIndexMeta"
 * (0xd946fc), called with the table, the key and the value: a nil value
 * stores 0 under the key in the second upvalue's table, any other value is
 * stored under the key in the first upvalue's table */
int FUN_00ddb3e0(lua_State *s)
{
    if (typeAt(s, 3) == 0) {
        pushValue(s, 2);
        pushNumber(s, 0);
        setTableAt(s, LUA_GLOBALSINDEX - 2);
    } else {
        setTableAt(s, LUA_GLOBALSINDEX - 1);
    }
    return 0;
}
