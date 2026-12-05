/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_hks_file.h"
#include "tlg_hks_string.h"

typedef int (*lua_CFunction)(lua_State *state);

/* derived names: luaL_getmetatable (leaf_00dd4020.cpp), lua_newuserdata
 * (FUN_00dba890), lua_pushfstring (FUN_00d97520), the VM's push of a named
 * C function with upvalues popped into it (leaf_00de9a80.cpp's
 * declaration) and the io library's line iterator (FUN_00de8e30) */
void FUN_00dd4020(lua_State *s, const char *name);
void *FUN_00dba890(lua_State *state, unsigned long size);
const char *FUN_00d97520(lua_State *state, const char *format, ...);
void FUN_00dd6ba0(lua_State *state, lua_CFunction function, int upvalues, const char *name,
                  int unknown4, int unknown5);
int FUN_00de8e30(lua_State *state);

/* derived name: the io library's "lines" (Lua's io_lines; its entry in the
 * table at 0x16bcad0): with no argument, the iterator over the default
 * input (slot 1 of the library's environment), not closed at its end; else
 * over the file the argument names, opened for reading and closed at its
 * end, an error naming the file when it does not open */
// NONMATCHING: setTop(s, 0)'s loop (module): the base's is unrotated (`jmp` to the test at its
// bottom), here guarded and rotated; the stack guard's register (r14, here r15) follows from it
int FUN_00de8200(lua_State *s)
{
    if (argumentCount(s) < 1) {
        hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, 1);
        pushInteger(s, 0);
    } else {
        void *user;
        void *(*allocate)(void *, void *, size_t, size_t) = hksi_lua_getallocf(s, &user);
        const char *filename = hksi_luaL_checklstring(s, 1, 0);
        FileHandle00de9a50 *handle = openFile(allocate, user, filename, "r");
        if (!handle) {
            const int error = errno;
            const char *message = strerror(error);
            if (filename)
                FUN_00d97520(s, "%s: %s", filename, message);
            else
                pushString(s, message);
            pushInteger(s, error);
            FUN_00dbe320(s, toLString(s, -2, 0));
            return 1;
        }
        setTop(s, 0);
        FileBox00de9a00 *box =
            static_cast<FileBox00de9a00 *>(FUN_00dba890(s, sizeof(FileBox00de9a00)));
        box->handle = handle;
        box->kind = 0;
        FUN_00dd4020(s, "FILE*");
        hksi_lua_setmetatable(s, -2);
        pushInteger(s, 1);
    }
    FUN_00dd6ba0(s, FUN_00de8e30, 2, "io_lines_iterator", 1, 0);
    return 1;
}
