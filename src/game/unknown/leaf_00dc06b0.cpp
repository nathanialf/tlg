/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: sprintf with its buffer's size (FUN_00d95b60,
 * leaf_00d95b60.cpp) and Lua's lua_pushfstring (FUN_00d97520) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);
const char *FUN_00d97520(lua_State *state, const char *format, ...);

/* derived name: Lua's os_pushresult, the os library's: the stack emptied,
 * then true for a success; else nil, the message of the error number (after
 * the file's name, when there is one) and the number */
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

/* derived name: Lua's os_remove, the os library's "remove" (its entry in
 * the table at 0x16bcd20): the file named by the argument removed, a
 * relative name taken under "/hostapp/" */
// NONMATCHING: the success arm only (module, round 790D): the base sets eax to 1 before
// pushBoolean's two stores, here after them; the separator loop is the base's (the guarded do-while)
int FUN_00dc06b0(lua_State *state) /* derived name */
{
    const char *filename = hksi_luaL_checklstring(state, 1, 0);
    const char *path = filename;
    char buffer[1024];
    if (filename[0] != '/') {
        path = buffer;
        FUN_00d95b60(buffer, sizeof(buffer), "/hostapp/%s", filename);
        char *p = buffer;
        if (*p) {
            do {
                if (*p == '/')
                    *p = '/';
            } while (*++p);
        }
    }
    return pushResult(state, remove(path) == 0, filename);
}
