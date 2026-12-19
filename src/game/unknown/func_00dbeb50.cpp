/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* derived names: the methods of the io library's files, the table of the
 * metatable "FILE*" (0x16bc9f0) */
int FUN_00de9960(lua_State *state); /* derived name */
int FUN_00de9a00(lua_State *state); /* derived name */
int FUN_00de9110(lua_State *state); /* derived name */
int FUN_00de9a50(lua_State *state); /* derived name */
int FUN_00de9a80(lua_State *state); /* derived name */
int FUN_00de9260(lua_State *state); /* derived name */
int FUN_00de9b40(lua_State *state); /* derived name */
int FUN_00de9cf0(lua_State *state); /* derived name */
int FUN_00de9e30(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bc9f0[10] = {
#include "gen/D_16bc9f0.inc"
};

/* derived names: the io library's functions, its table's entries
 * (0x16bca90) */
int FUN_00de7d70(lua_State *state); /* derived name */
int FUN_00de7e90(lua_State *state); /* derived name */
int FUN_00de8030(lua_State *state); /* derived name */
int FUN_00de80e0(lua_State *state); /* derived name */
int FUN_00de8200(lua_State *state); /* derived name */
int FUN_00de8550(lua_State *state); /* derived name */
int FUN_00de8570(lua_State *state); /* derived name */
int FUN_00de8590(lua_State *state); /* derived name */
int FUN_00de8760(lua_State *state); /* derived name */

static const HksLibraryEntry D_16bca90[10] = {
#include "gen/D_16bca90.inc"
};

void FUN_00ddc6b0(lua_State *state, const char *name, const HksLibraryEntry *entries,
                  int count); /* derived name */

/* derived names: luaL_newmetatable (leaf_00dbf130.cpp), luaL_getmetatable
 * (leaf_00dd4020.cpp), the VM's default allocation function
 * (leaf_00d95b00.cpp) and the error thrown with the message on the stack's
 * top (FUN_00db3c80, hksi_hks_error in vm-core.cpp) */
void FUN_00dbf130(lua_State *s, const char *tname);
void FUN_00dd4020(lua_State *s, const char *name);
void *FUN_00d95b00(void *, void *block, size_t oldSize, size_t newSize);
void FUN_00db3c80(lua_State *state, int code); /* derived name */

/* derived names: the script's file handle (as leaf_00dd2820.cpp names it):
 * the stream and the allocation function, with its user data, that made the
 * 0x18-byte handle; and the userdata of a file, its handle and its kind (2
 * a standard stream, which its __gc does not close: FUN_00de9a00) */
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

/* derived name: Lua's createstdfile as the io library writes it: a handle
 * of a standard stream made through the VM's allocation function, its
 * userdata pushed with the metatable "FILE*" and stored in the environment's
 * table below it under k */
static inline void createStdFile(lua_State *s, void *(*allocate)(void *, void *, size_t, size_t),
                                 void *user, FILE *file, int k)
{
    FileHandle00de9a50 *handle =
        static_cast<FileHandle00de9a50 *>(allocate(user, 0, 0, sizeof(FileHandle00de9a50)));
    if (handle) {
        handle->allocate = allocate;
        handle->user = user;
    }
    handle->file = file;
    FileBox00de9a00 *box = static_cast<FileBox00de9a00 *>(FUN_00dba890(s, sizeof(FileBox00de9a00)));
    box->handle = handle;
    box->kind = 2;
    FUN_00dd4020(s, "FILE*");
    hksi_lua_setmetatable(s, -2);
    hksi_lua_rawseti(s, -2, k);
}

/* derived name: Lua's lua_replace(L, LUA_ENVIRONINDEX) as the io library
 * inlines it: an error with no calling function, else the stack's top
 * table made the running function's environment (the state's slot for it
 * filled first, as the index's value), barriered, and popped */
static inline void replaceEnvironment(lua_State *s)
{
    if (callDepth(s) < 0) {
        pushString(s, "no calling environment");
        FUN_00db3c80(s, -100);
    }
    HksObject *value = s->top - 1;
    s->environment.value.pointer =
        static_cast<HksCClosure *>(s->base[-1].value.pointer)->environment;
    s->environment.type = 5;
    s->environment = *value;
    HksCClosure *function = static_cast<HksCClosure *>(s->base[-1].value.pointer);
    function->environment = value->value.pointer;
    FUN_00db9c70(s, reinterpret_cast<HksGcObject *>(function), value);
    s->top = value;
}

/* derived names: opens the script library "io" (Lua's luaopen_io): the
 * metatable "FILE*" with its methods, its own __index; the environment's
 * table holding the standard streams (1 input, 2 output, 3 the errors) made
 * the running function's environment; the library's functions under its
 * name, and its stdout, stdin and stderr set from the environment; returns
 * one result. A C function itself, in the table of library openers at
 * 0x16bd1a0 (its pointer at 0x16bd270). */
int FUN_00dbeb50(lua_State *s)
{
    FUN_00dbf130(s, "FILE*");
    pushLiteral(s, "__index", 7, 0xf6fa1f49);
    hksi_lua_pushvalue(s, -2);
    hksi_lua_settable(s, -3);
    FUN_00ddc6b0(s, 0, D_16bc9f0, 1);
    pop(s, 1);
    FUN_00d91880(s, 3, 0);
    void *(*allocate)(void *, void *, size_t, size_t) = s->global->allocate;
    void *user = s->global->allocateUser;
    if (!allocate)
        allocate = FUN_00d95b00;
    createStdFile(s, allocate, user, stdout, 2);
    createStdFile(s, allocate, user, stdin, 1);
    createStdFile(s, allocate, user, stderr, 3);
    replaceEnvironment(s);
    FUN_00ddc6b0(s, "io", D_16bca90, 1);
    hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, 2);
    setField(s, "stdout");
    hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, 1);
    setField(s, "stdin");
    hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, 3);
    setField(s, "stderr");
    return 1;
}
