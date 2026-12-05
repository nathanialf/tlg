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
// NONMATCHING: the separator loop: the base's is rotated (the first character tested before it, the
// next one at its latch, `mov cl, [rax]; inc rax; test cl, cl; jne`, and the '/' test a switch on the
// zero-extended character), the build's is not (SimplifyCFG folds the end test and the '/' test into
// one switch in the header, which LoopRotate does not rotate); the rest equal but a register swap
int FUN_00dc06b0(lua_State *state) /* derived name */
{
    const char *filename = hksi_luaL_checklstring(state, 1, 0);
    const char *path = filename;
    char buffer[1024];
    if (filename[0] != '/') {
        path = buffer;
        FUN_00d95b60(buffer, sizeof(buffer), "/hostapp/%s", filename);
        for (char *p = buffer; *p; ++p) {
            if (*p == '/')
                *p = '/';
        }
    }
    return pushResult(state, remove(path) == 0, filename);
}
