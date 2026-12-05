/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: the script's file handle and its box (as leaf_00de9a00.cpp
 * names them): the stream and the allocation function, with its user data,
 * that made the 0x18-byte handle; the box's kind (2 a standard stream) */
struct FileHandle00de9a50 /* derived name */
{
    FILE *file;                                                              /* +0x0 */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize); /* +0x8 */
    void *user;                                                              /* +0x10 */
};

struct FileBox00de9a00 /* derived name */
{
    FileHandle00de9a50 *handle; /* +0x0 */
    int kind;                   /* +0x8 */
};

FileBox00de9a00 *FUN_00dd3dd0(lua_State *state, const char *type); /* derived name */
int FUN_00dbe320(lua_State *state, const char *format, ...);       /* derived name: luaL_error */

/* derived name: Lua's pushresult, the io library's: true for a success;
 * else nil, the message of the error number and the number */
static inline int pushResult(lua_State *state, int ok)
{
    if (ok) {
        pushBoolean(state, true);
        return 1;
    }
    pushNil(state);
    const int error = errno;
    pushString(state, strerror(error));
    pushInteger(state, error);
    return 3;
}

/* derived name: the "close" entry of the "FILE*" handle's binding table at
 * 0x16bca10 (Lua's aux_close by its use: io_close and the handle's "__gc"
 * call it): the file of the box FUN_00dd3dd0 finds for the state closed and
 * its handle freed, unless it is a standard stream (kinds 0 and 3 are
 * closed, any other kind only let go) */
// NONMATCHING: the returns: the base keeps each push's store of the top in its own arm and calls the
// error (not a sibling call) into one shared return; here pushResult's two arms share the top's store
// (InstCombine's store sinking at its two-predecessor exit) and the error is a tail call (31/94);
// the pushes written in the function's arms changed the switch's lowering order (17/93)
int FUN_00de9110(lua_State *state) /* derived name */
{
    FileBox00de9a00 *box = FUN_00dd3dd0(state, "FILE*");
    FileHandle00de9a50 *handle = box->handle;
    if (!handle)
        return FUN_00dbe320(state, "try to close a closed file");
    int ok = 1;
    switch (box->kind) {
    case 2:
        pushNil(state);
        FUN_013aacc0(state, "Cannot close std file.", sizeof("Cannot close std file.") - 1);
        return 2;
    case 0:
    case 3:
        ok = fclose(handle->file) != -1;
        handle->allocate(handle->user, handle, sizeof(FileHandle00de9a50), 0);
        box->handle = 0;
        break;
    default:
        box->handle = 0;
        break;
    }
    return pushResult(state, ok);
}
