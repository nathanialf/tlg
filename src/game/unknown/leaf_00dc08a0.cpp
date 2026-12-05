/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: sprintf with its buffer's size (FUN_00d95b60,
 * leaf_00d95b60.cpp) and Lua's lua_pushfstring (FUN_00d97520) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);
const char *FUN_00d97520(lua_State *state, const char *format, ...);

/* derived name: Lua's os_pushresult, the os library's (as in
 * leaf_00dc06b0.cpp) */
static inline int pushResult(lua_State *state, int ok, const char *filename)
{
    setTop(state, 0);
    if (ok) {
        pushBoolean(state, true);
        return 1;
    }
    pushNil(state);
    const int error = errno;
    const char *message = strerror(error);
    if (filename)
        FUN_00d97520(state, "%s: %s", filename, message);
    else
        pushString(state, message);
    pushInteger(state, error);
    return 3;
}

/* derived name: Lua's os_rename, the os library's "rename" (its entry in
 * the table at 0x16bcd30): the file named by the first argument renamed to
 * the second, each relative name taken under "/hostapp/" */
// NONMATCHING: the separator loops (os_remove's class, leaf_00dc06b0.cpp): the base's are rotated
// with the store kept; here not rotated, and the first loop's store of '/' over '/' removed (the same
// with a switch on the unsigned character)
int FUN_00dc08a0(lua_State *state) /* derived name */
{
    const char *fromname = hksi_luaL_checklstring(state, 1, 0);
    const char *toname = hksi_luaL_checklstring(state, 2, 0);
    const char *from = fromname;
    char frombuffer[1024];
    if (fromname[0] != '/') {
        from = frombuffer;
        FUN_00d95b60(frombuffer, sizeof(frombuffer), "/hostapp/%s", fromname);
        for (char *p = frombuffer; *p; ++p) {
            if (*p == '/')
                *p = '/';
        }
    }
    const char *to = toname;
    char tobuffer[1024];
    if (toname[0] != '/') {
        to = tobuffer;
        FUN_00d95b60(tobuffer, sizeof(tobuffer), "/hostapp/%s", toname);
        for (char *p = tobuffer; *p; ++p) {
            if (*p == '/')
                *p = '/';
        }
    }
    return pushResult(state, rename(from, to) == 0, fromname);
}
