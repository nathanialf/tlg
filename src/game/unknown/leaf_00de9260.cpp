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

/* The imports at 0x14b1be8, 0x14b1ac8, 0x14b1cd8 and 0x14b1d28: their NIDs
 * (AEuF3F2f8TA, -LFO7jhD5CE, npLpPTaSuHg, AHxyhN96dy4) are the hashes of
 * "fgetc", "ungetc", "fscanf" and "ferror" (tools/nid_names.py --name);
 * config/imports.base.txt does not name them yet. */
int fgetc(FILE *stream);
int ungetc(int c, FILE *stream);
int fscanf(FILE *stream, const char *format, ...);
int ferror(FILE *stream);

/* derived names: the userdata of a type's name at argument 1
 * (FUN_00dd3dd0), Lua's luaL_optlstring (FUN_00dd50c0) and read_line
 * (FUN_00de8f40, leaf_00de8f40.cpp) */
void *FUN_00dd3dd0(lua_State *state, const char *type);
const char *FUN_00dd50c0(lua_State *state, int argument, const char *def, size_t *length);
int FUN_00de8f40(lua_State *state, FileHandle00de9a50 *handle);

/* derived name: Lua's read_chars, the io library's: up to n characters of
 * the stream read through a buffer, a buffer's size at a time, until the
 * count or a short read, and pushed as one string */
static inline void readChars(lua_State *state, FileHandle00de9a50 *handle,
                             size_t n) /* derived name */
{
    luaL_Buffer b;
    hksi_luaL_buffinit(state, &b);
    size_t rlen = sizeof b.buffer;
    size_t nr;
    do {
        char *p = luaL_prepbuffer(&b);
        rlen = rlen < n ? rlen : n;
        nr = fread(p, 1, rlen, handle->file);
        luaL_addsize(&b, nr);
        n -= nr;
    } while (n > 0 && nr == rlen);
    luaL_pushresult(&b);
}

/* derived name: the "read" entry of the "FILE*" handle's binding table
 * (Lua's f_read with g_read in it, as leaf_00de7e90.cpp names it): the file
 * at argument 1 read once for each further argument: a number: that many
 * characters (nil at the end of the file when nothing was read); "*a" the
 * rest of the file (nil on a read error); "*n" a number (nil when none
 * scans); "*l", or no argument at all: a line (FUN_00de8f40). The handle and
 * the arguments are taken off the stack; the results are what is left. The
 * error when the file is closed or an option does not start with '*'. */
// NONMATCHING: module only: equal (318 instructions, 1404 bytes) in a module with hks_assert.cpp
// (round 1778C: hksi_lua_remove's loop copies through HKS_SET_OBJECT); no row yet: the four imports
// named above have no name in config/imports.base.txt (the supervisor's file).
// The number test and the integer read are written out below as the base's bytes have them
// (`base + n - 1`, the integer made before the join): tlg_hks.h's isNumber and toNumber give
// `base + (n - 1)` and a float at the join.
int FUN_00de9260(lua_State *state) /* derived name */
{
    FileHandle00de9a50 *handle = *static_cast<FileHandle00de9a50 **>(FUN_00dd3dd0(state, "FILE*"));
    if (!handle)
        return FUN_00dbe320(state, "can't read a closed file");
    hksi_lua_remove(state, 1);
    const int count = argumentCount(state);
    if (count <= 0) {
        FUN_00de8f40(state, handle);
    } else {
        for (int n = 1; n <= count; ++n) {
            const HksObject *value = state->base + n - 1;
            if (value < state->top && FUN_00db70c0(state, value)) {
                value = state->base + n - 1;
                const size_t l =
                    value < state->top ? static_cast<int>(FUN_00db6f40(state, value)) : 0;
                const int c = fgetc(handle->file);
                ungetc(c, handle->file);
                readChars(state, handle, l);
                if (feof(handle->file) && hksi_lua_objlen(state, -1) == 0) {
                    hksi_lua_pop(state, 1);
                    pushNil(state);
                }
            } else {
                const char *p = FUN_00dd50c0(state, n, "*l", 0);
                if (p[0] != '*')
                    return FUN_00dbe320(state, "wrong argument (\"*l\", \"*a\", \"*n\", number");
                if (p[1] == 'l') {
                    FUN_00de8f40(state, handle);
                } else if (p[1] == 'n') {
                    float number;
                    clearerr(handle->file);
                    if (fscanf(handle->file, "%f", &number) == 1) {
                        pushNumber(state, number);
                    } else {
                        pushNil(state);
                        clearerr(handle->file);
                    }
                } else if (p[1] == 'a') {
                    readChars(state, handle, ~static_cast<size_t>(0));
                    if (ferror(handle->file)) {
                        hksi_lua_pop(state, 1);
                        pushNil(state);
                    }
                }
            }
        }
        for (int i = 1; i <= count; ++i)
            hksi_lua_remove(state, 1);
    }
    return argumentCount(state);
}
