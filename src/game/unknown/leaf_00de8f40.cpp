/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the script's file handle (as leaf_00dd2820.cpp names it):
 * the stream and the allocation function, with its user data, that made the
 * 0x18-byte handle */
struct FileHandle00de9a50 /* derived name */
{
    FILE *file;                                                              /* +0x0 */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize); /* +0x8 */
    void *user;                                                              /* +0x10 */
};

/* derived name: Lua's read_line, the io library's: a line of the stream
 * read into a buffer and pushed without its end of line; at the stream's end
 * what was read, or nil (and 1) when nothing was (FUN_00de8e30, the lines
 * iterator, closes the file on 1) */
int FUN_00de8f40(lua_State *state, FileHandle00de9a50 *handle) /* derived name */
{
    luaL_Buffer b;
    hksi_luaL_buffinit(state, &b);
    for (;;) {
        char *p = luaL_prepbuffer(&b);
        if (fgets(p, sizeof b.buffer, handle->file) == 0) {
            luaL_pushresult(&b);
            if (hksi_lua_objlen(state, -1) == 0) {
                hksi_lua_pop(state, 1);
                pushNil(state);
                return 1;
            }
            return 0;
        }
        size_t l = strlen(p);
        if (l == 0 || p[l - 1] != '\n') {
            luaL_addsize(&b, l);
        } else {
            luaL_addsize(&b, l - 1);
            luaL_pushresult(&b);
            return 0;
        }
    }
}
