/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: sprintf with its buffer's size (FUN_00d95b60,
 * leaf_00d95b60.cpp) and the VM's default allocation function
 * (FUN_00d95b00, leaf_00d95b00.cpp) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);
void *FUN_00d95b00(void *, void *block, size_t oldSize, size_t newSize);

/* derived names: the script's file handle (as leaf_00dd2820.cpp names it):
 * the stream and the allocation function, with its user data, that made the
 * 0x18-byte handle */
struct FileHandle00de9a50 /* derived name */
{
    FILE *file;                                                              /* +0x0 */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize); /* +0x8 */
    void *user;                                                              /* +0x10 */
};

/* derived name: a script file opened: a relative name taken under
 * "/hostapp/", the stream kept in a handle made through the VM's allocation
 * function (FUN_00de8760, io.open, and FUN_00dd2650 inline the same); null
 * when the file does not open */
static inline FileHandle00de9a50 *openFile(lua_State *s, const char *name, const char *mode)
{
    void *(*allocate)(void *, void *, size_t, size_t) = s->global->allocate;
    void *user = s->global->allocateUser;
    const char *path = name;
    char buffer[1024];
    if (name[0] != '/') {
        path = buffer;
        FUN_00d95b60(buffer, sizeof(buffer), "/hostapp/%s", name);
        for (char *p = buffer; *p; ++p) {
            if (*p == '/')
                *p = '/';
        }
    }
    FILE *file = fopen(path, mode);
    if (!file)
        return 0;
    if (!allocate)
        allocate = FUN_00d95b00;
    FileHandle00de9a50 *handle =
        static_cast<FileHandle00de9a50 *>(allocate(user, 0, 0, sizeof(FileHandle00de9a50)));
    if (!handle)
        __builtin_trap();
    handle->file = file;
    handle->allocate = allocate;
    handle->user = user;
    return handle;
}

/* derived name: the next template of a search path from `pos` filled in
 * with the module's name at its '?' (the whole name after a template with
 * none at the path's end), the separators before it (whitespace and ';')
 * skipped; the position after it, or -1 past the path's end */
static size_t nextTemplate(const char *path, size_t pos, const char *name, char *out)
{
    const size_t nameLength = strlen(name);
    if (pos >= strlen(path))
        return size_t(-1);
    const char *p = path + pos;
    while (*p == '\t' || *p == '\n' || *p == '\r' || *p == ' ' || *p == ';')
        ++p;
    const char *start = p;
    while (*p && *p != ';' && *p != '?')
        ++p;
    if (*p == ';') {
        memcpy(out, start, p - start);
        out[p - start] = 0;
        return p - path;
    }
    char *q = out;
    memcpy(q, start, p - start);
    q += p - start;
    memcpy(q, name, nameLength);
    q[nameLength] = 0;
    if (*p) {
        q += nameLength;
        const char *rest = ++p;
        while (*p && *p != ';')
            ++p;
        memcpy(q, rest, p - rest);
        q[p - rest] = 0;
    }
    return p - path;
}

/* derived name: the package library's Lua loader (Lua's loader_Lua): the
 * module named by the first argument, its dots made slashes, searched on
 * package.path; the first file that opens is compiled and its chunk
 * returned; nothing when none opens or it does not compile */
// NONMATCHING: first draft, not worked (14/364, 1486 against 1457 bytes): the base spills the state at
// -0x648 and holds it in rbx (here r15) from the start; the templates' scan not compared
int FUN_00ddd240(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    hksi_lua_getfield(s, LUA_GLOBALSINDEX, "package");
    if (!isTable(s, -1))
        FUN_00dbe320(s, "global 'package' should be a table");
    hksi_lua_getfield(s, -1, "path");
    HksObject *value = s->top - 1;
    const char *path = value >= s->base ? FUN_00db6b20(s, value, 0) : 0;
    if (!path)
        FUN_00dd38c0(s, -1, "string");
    pop(s, 2);
    char module[256];
    memcpy(module, name, strlen(name) + 1);
    for (char *p = module; *p; ++p) {
        if (*p == '.')
            *p = '/';
    }
    char filename[256];
    for (size_t pos = nextTemplate(path, 0, module, filename); pos != size_t(-1);
         pos = nextTemplate(path, pos, module, filename)) {
        if (FileHandle00de9a50 *handle = openFile(s, filename, "r")) {
            fclose(handle->file);
            handle->allocate(handle->user, handle, sizeof(FileHandle00de9a50), 0);
            if (luaL_loadfile(s, filename)) {
                pop(s, 1);
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
