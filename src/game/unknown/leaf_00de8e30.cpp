/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the script's file handle (as leaf_00dd2820.cpp names it):
 * the stream and the allocation function, with its user data, that made the
 * 0x18-byte handle (called with the handle, its size and 0 to free it) */
struct FileHandle00de9a50 /* derived name */
{
    FILE *file;                                                              /* +0x0 */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize); /* +0x8 */
    void *user;                                                              /* +0x10 */
};

int FUN_00de8f40(lua_State *state, FileHandle00de9a50 *handle); /* derived name: read_line */
int FUN_00dbe320(lua_State *state, const char *format, ...);    /* derived name: luaL_error */

/* derived name: Lua's io_readline, the iterator io.lines and file:lines
 * return: its first upvalue the file's box, its second the iterator's state
 * (-1 once at the end, else whether the iterator closes the file there);
 * a line read, the file closed (when it is the iterator's to close) and the
 * state made -1 at the end; one result */
int FUN_00de8e30(lua_State *state) /* derived name */
{
    FileHandle00de9a50 **box =
        static_cast<FileHandle00de9a50 **>(toUserdataAt(state, lua_upvalueindex(1)));
    const int closes = static_cast<int>(numberAt(state, lua_upvalueindex(2)));
    if (closes == -1) {
        FUN_00dbe320(state, "already at the end of the iterator");
    } else if (FileHandle00de9a50 *handle = *box) {
        if (FUN_00de8f40(state, handle)) {
            if (closes) {
                fclose(handle->file);
                handle->allocate(handle->user, handle, sizeof(FileHandle00de9a50), 0);
                *box = 0;
            }
            pushNumber(state, -1);
            hksi_lua_replace(state, lua_upvalueindex(2));
        }
    } else {
        FUN_00dbe320(state, "file already closed");
    }
    return 1;
}
