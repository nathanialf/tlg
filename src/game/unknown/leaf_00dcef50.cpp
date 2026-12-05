/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the chunk dumper's state as FUN_00dcef50 and FUN_00dcf090
 * read it: its script state and the count of values it has referenced
 * (each kept in the table at the frame's second slot, the value as the key
 * and its count, a light userdata, as the value) */
struct ChunkDumper00dcef50 {
    lua_State *state;
    u8 unknown8[0x20];
    u64 referenceCount; /* +0x28 */
};

/* derived name: Lua's luaG_runerror by its arguments (FUN_00d9cfb0) */
int FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* derived name: the reference of the value on the stack's top (its count,
 * as a light userdata), null when it has none */
void *FUN_00dcef50(ChunkDumper00dcef50 *dumper)
{
    hksi_lua_pushvalue(dumper->state, -1);
    hksi_lua_rawget(dumper->state, 2);
    void *reference = toUserdataAt(dumper->state, -1);
    hksi_lua_pop(dumper->state, 1);
    return reference;
}

/* derived name: the value on the stack's top given the next reference
 * (the error when it has one already) */
void FUN_00dcf090(ChunkDumper00dcef50 *dumper)
{
    if (FUN_00dcef50(dumper))
        FUN_00d9cfb0(dumper->state, "A reference to %s already exists",
                     toLString(dumper->state, -1, 0));
    hksi_lua_pushvalue(dumper->state, -1);
    pushLightUserdata(dumper->state, reinterpret_cast<void *>(++dumper->referenceCount));
    hksi_lua_rawset(dumper->state, 2);
}
