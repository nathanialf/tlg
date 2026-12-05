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

/* derived names: Lua's f_setvbuf tables: the buffering modes' names, a
 * null-ended list for luaL_checkoption, and the C library's mode of each
 * (generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
static const char *D_57ac910[4] = {
#include "gen/D_57ac910.inc"
};
static const int D_151f478[3] = {
#include "gen/D_151f478.inc"
};

/* derived name: Lua's f_setvbuf, the "setvbuf" entry of the "FILE*"
 * handle's binding table at 0x16bca60: the handle's stream buffered by the
 * mode the second argument names, with the size the third gives (512 by
 * default); the error when the file is closed */
int FUN_00de9cf0(lua_State *state) /* derived name */
{
    FileHandle00de9a50 *handle = FUN_00dd3dd0(state, "FILE*")->handle;
    const int mode = FUN_00dd3bc0(state, 2, 0, D_57ac910);
    const int size = FUN_00dc0440(state, 3, 512);
    if (!handle)
        return FUN_00dbe320(state, "file already closed");
    setTop(state, 0);
    if (setvbuf(handle->file, 0, D_151f478[mode], size) == 0) {
        pushBoolean(state, true);
        return 1;
    }
    pushNil(state);
    const int error = errno;
    pushString(state, strerror(error));
    pushInteger(state, error);
    return 3;
}
