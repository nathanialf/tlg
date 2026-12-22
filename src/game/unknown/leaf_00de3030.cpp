/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_dump.h"
#include "tlg_hks_gc.h"
#include "tlg_hks_memory.h"
#include "tlg_libc.h"

/* derived names: the dump of a table into a buffer (FUN_00de3860,
 * leaf_00de3860.cpp), the reading of one from a buffer and Lua's lua_pcall
 * (the last two not written) */
int FUN_00de3860(lua_State *state);
int FUN_00de3540(lua_State *state);
int FUN_00d95600(lua_State *s, int nargs, int nresults, int errfunc);

/* FUN_00de3030: a script C function of the serialize library (its table at
 * 0x16bced0, leaf_00dc1c40.cpp): its first two arguments, the second
 * required, dumped by "persist_wrapper" (FUN_00de3860) called protected
 * with a buffer of 1024 bytes to start (a light userdata, the third
 * argument), the wrapper's result left; the buffer given back, then the
 * error raised again when the call failed. derived name */
int FUN_00de3030(lua_State *state)
{
    luaL_checkany(state, 2);
    setTop(state, 2);
    DumpBuffer013c8890 buffer;
    buffer.state = state;
    buffer.data = static_cast<char *>(FUN_013bd790(state, 1024, 21));
    buffer.capacity = 1024;
    buffer.size = 0;
    hksi_hks_pushnamedcclosure(state, FUN_00de3860, "persist_wrapper");
    hksi_lua_insert(state, 1);
    pushLightUserdata(state, &buffer);
    const int status = FUN_00d95600(state, 3, 1, 0);
    externalFree(buffer.state, buffer.data, buffer.capacity, 21);
    if (status)
        FUN_00db3c80(state, -100);
    return 1;
}

/* derived name: hksi_luaL_checklstring at any index, in line: the body of
 * its out-of-line copy (FUN_00dd3730, leaf_00dd3730.cpp); the header's inline
 * takes an argument's index only, and the call below gives the last value's:
 * -1 as the index (0xde3325), `top - 1` held against the base (0xde3300) */
static inline const char *checkStringAt(lua_State *s, int index, size_t *length)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1a10f3a2, "s != NULL", "hksi_luaL_checklstring",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 323);
    }
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value)) {
        FUN_00dd38c0(s, index, "string");
        return 0;
    }
    const char *string = FUN_00db6b20(s, value, length);
    if (!string) {
        FUN_00dd38c0(s, index, "string");
        return 0;
    }
    return string;
}

/* FUN_00de32b0: the library's other script C function: the table its first
 * argument's names stand for read back from its second, a string, by
 * "unpersist_wrapper" (FUN_00de3540) called protected with a copy of the
 * string's bytes (a light userdata, the second argument once the string is
 * popped), the wrapper's result left; the copy given back, then the error
 * raised again when the call failed. derived name */
int FUN_00de32b0(lua_State *state)
{
    setTop(state, 2);
    DumpBuffer013c8890 buffer;
    buffer.state = state;
    const char *string = checkStringAt(state, -1, &buffer.capacity);
    buffer.size = buffer.capacity;
    buffer.data = static_cast<char *>(FUN_013bd790(buffer.state, buffer.size, 22));
    memcpy(buffer.data, string, buffer.size);
    pop(state, 1);
    hksi_hks_pushnamedcclosure(state, FUN_00de3540, "unpersist_wrapper");
    hksi_lua_insert(state, 1);
    pushLightUserdata(state, &buffer);
    const int status = FUN_00d95600(state, 2, 1, 0);
    externalFree(buffer.state, buffer.data, buffer.capacity, 22);
    if (status)
        FUN_00db3c80(state, -100);
    return 1;
}
