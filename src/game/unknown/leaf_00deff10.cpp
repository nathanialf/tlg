/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's lua_call by its arguments (FUN_00d95e60) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: Lua's generic_reader (lbaselib's load): the reader function
 * called for the next piece, a string kept in its registry slot and
 * returned, null and the size 0 for nil, else the error */
const char *FUN_00deff10(lua_State *s, void *data, size_t *size)
{
    LoadReaderRefs *refs = static_cast<LoadReaderRefs *>(data);
    hksi_luaL_checkstack(s, 2, "too many nested functions");
    hksi_lua_rawgeti(s, LUA_REGISTRYINDEX, refs->functionRef);
    FUN_00d95e60(s, 0, 1);
    switch (hksi_lua_type(s, -1)) {
    case 0:
        *size = 0;
        return 0;
    case 4: {
        const char *piece = toLString(s, -1, size);
        hksi_lua_rawseti(s, LUA_REGISTRYINDEX, refs->pieceRef);
        return piece;
    }
    }
    FUN_00dbe320(s, "reader function must return a string");
    return 0;
}
