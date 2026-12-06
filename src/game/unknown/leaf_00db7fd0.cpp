/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"

/* derived names: the reads of a key through the metatable's method of a
 * structure (FUN_00dbc620), a table (FUN_00dc75e0) and any other value
 * (FUN_00dc79a0, its body not written); nil without a method */
HksObject FUN_00dbc620(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth);
HksObject FUN_00dc75e0(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth);
HksObject FUN_00dc79a0(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth);

/* derived name: Lua's lua_gettable by its operands, the table passed by
 * value (its type and its word): a structure's (12) or a table's (5) raw
 * value under the key, through the metamethod when that is nil; any other
 * value through its metamethod; the call timed */
// NONMATCHING: 570 against 568 bytes, 123/146: every block the base's (the structure tested first:
// the table's arm is the block after the switch, so its case goes last, SelectionDAGBuilder.cpp:7938),
// left the result's registers: its type in esi and its word in rcx where the base has ecx and rsi
// (`test sil, 0xf` one byte longer than `test cl, 0xf`, twice) (round 1223D, three compiles)
HksObject FUN_00db7fd0(lua_State *state, int type, void *table, const HksObject *key)
{
    HksApiTimer timer(state);
    HksObject object;
    object.type = type;
    object.value.pointer = table;
    HksObject value;
    const int tag = type & 0xf;
    if (tag == 5) {
        value = FUN_00d9bf30(static_cast<HksTable *>(table), key);
        if (!(value.type & 0xf))
            value = FUN_00dc75e0(state, object, key, 0, 32);
    } else if (tag == 12) {
        value = structureGet(static_cast<HksStruct *>(table), key);
        if (!(value.type & 0xf))
            value = FUN_00dbc620(state, object, key, 0, 32);
    } else {
        value = FUN_00dc79a0(state, object, key, 0, 32);
    }
    return value;
}
