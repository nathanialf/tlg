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
 * from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18; the
 * names' list declared, its content not claimed) */
extern const char *D_57ac930[4];
static const int D_151f484[3] = {
#include "gen/D_151f484.inc"
};

/* derived name: the handle's stream moved, its position asked first; what
 * fseek gives. In line in its one caller: the origin is read before the
 * position is asked (0xde9bd5, fgetpos's call at 0xde9bd9), as an argument
 * is, and the position is dead before the pushes (each way keeps its own
 * store of the top, 0xde9c91 and 0xde9cbd) */
static inline int seekFile(FileHandle00de9a50 *handle, long offset, int origin) /* derived name */
{
    fpos_t position;
    fgetpos(handle->file, &position);
    return fseek(handle->file, offset, origin);
}

/* derived name: Lua's f_seek, the "seek" entry of the "FILE*" handle's
 * binding table at 0x16bca50: the handle's stream's error cleared, its
 * position taken, then moved by the third argument (0 by default) from the
 * origin the second names ("cur" by default); the new position pushed, or
 * nil, the message and the error number; the error when the file is closed */
int FUN_00de9b40(lua_State *state) /* derived name */
{
    FileHandle00de9a50 *handle = FUN_00dd3dd0(state, "FILE*")->handle;
    const int origin = FUN_00dd3bc0(state, 2, "cur", D_57ac930);
    const long offset = FUN_00dc0440(state, 3, 0);
    if (!handle)
        return FUN_00dbe320(state, "try to seek a closed file");
    clearerr(handle->file);
    const int failed = seekFile(handle, offset, D_151f484[origin]);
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
