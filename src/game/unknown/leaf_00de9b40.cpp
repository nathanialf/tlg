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

/* luaL_checkoption (leaf_00dd3bc0.cpp) and luaL_optinteger (leaf_00dc0440.cpp) */
int FUN_00dd3bc0(lua_State *s, int argument, const char *def, const char *const *names);
int FUN_00dc0440(lua_State *s, int argument, int def);

/* derived names: Lua's f_seek tables: the origins' names, a null-ended
 * list for luaL_checkoption, and the C library's origin of each (generated
 * from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18, when
 * this function is matched; declared until then) */
extern const char *D_57ac930[4];
extern const int D_151f484[3];

/* derived name: Lua's f_seek, the "seek" entry of the "FILE*" handle's
 * binding table at 0x16bca50: the handle's stream's error cleared, its
 * position taken, then moved by the third argument (0 by default) from the
 * origin the second names ("cur" by default); the new position pushed, or
 * nil, the message and the error number; the error when the file is closed */
// NONMATCHING: the two pushes' ends: the success's and the failure's top stores are one store here
// (InstCombine's store merging at a two-predecessor join: the two returns after `position` pass
// through its lifetime.end block, the error's return before it does not), so the two `add; mov
// [state+0x48]` tails are one; the base keeps each arm's own (79/109)
int FUN_00de9b40(lua_State *state) /* derived name */
{
    FileHandle00de9a50 *handle = FUN_00dd3dd0(state, "FILE*")->handle;
    const int origin = FUN_00dd3bc0(state, 2, "cur", D_57ac930);
    const long offset = FUN_00dc0440(state, 3, 0);
    if (!handle)
        return FUN_00dbe320(state, "try to seek a closed file");
    clearerr(handle->file);
    fpos_t position;
    const int whence = D_151f484[origin];
    fgetpos(handle->file, &position);
    const int failed = fseek(handle->file, offset, whence);
    setTop(state, 0);
    if (failed) {
        pushNil(state);
        const int error = errno;
        pushString(state, strerror(error));
        pushInteger(state, error);
        return 3;
    }
    pushInteger(state, ftell(handle->file));
    return 1;
}
