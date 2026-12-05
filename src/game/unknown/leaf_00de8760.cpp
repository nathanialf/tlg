/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_hks_file.h"
#include "tlg_hks_string.h"

/* derived names: luaL_optlstring (leaf_00dd50c0.cpp), luaL_getmetatable
 * (leaf_00dd4020.cpp), lua_newuserdata (FUN_00dba890) and lua_pushfstring
 * (FUN_00d97520) by their arguments */
const char *FUN_00dd50c0(lua_State *state, int argument, const char *def, size_t *length);
void FUN_00dd4020(lua_State *s, const char *name);
void *FUN_00dba890(lua_State *state, unsigned long size);
const char *FUN_00d97520(lua_State *state, const char *format, ...);

/* derived name: the io library's "open" (Lua's io_open; its entry in the
 * table at 0x16bcb10): the file the first argument names opened in the
 * mode of the second ("r" by default) and its box pushed with the
 * metatable "FILE*"; nil, the message and errno when it does not open */
int FUN_00de8760(lua_State *s)
{
    const char *filename = hksi_luaL_checklstring(s, 1, 0);
    const char *mode = FUN_00dd50c0(s, 2, "r", 0);
    FileHandle00de9a50 *handle =
        openFile(s->global->allocate, s->global->allocateUser, filename, mode);
    if (!handle) {
        pushNil(s);
        const int error = errno;
        const char *message = strerror(error);
        if (filename)
            FUN_00d97520(s, "%s: %s", filename, message);
        else
            pushString(s, message);
        pushInteger(s, error);
        return 3;
    }
    FileBox00de9a00 *box = static_cast<FileBox00de9a00 *>(FUN_00dba890(s, sizeof(FileBox00de9a00)));
    box->handle = handle;
    box->kind = 0;
    FUN_00dd4020(s, "FILE*");
    hksi_lua_setmetatable(s, -2);
    return 1;
}
