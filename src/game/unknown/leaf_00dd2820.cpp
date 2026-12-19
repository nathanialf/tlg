/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016bba90.h"
#include "tlg_hks_load.h"
#include "tlg_hks_metatable.h"
#include "tlg_hks_string.h"

extern const char D_15bccf7[35]; /* an object's opening tag: its address and type */
extern const char D_15bcdf1[12]; /* its closing tag */
extern const char D_15bcd1a[50]; /* a link: field, destination, weak */
extern const char D_15bcd4c[40]; /* a link: destination, label */
extern const char D_15bce1c[21]; /* a size */
extern const char D_15bce3c[27]; /* a count of upvalues */
extern const char D_15bce62[27]; /* a count of upvalues, as an attribute */
extern const char D_15bce13[9];  /* "UserData" */
extern const char D_15bce31[11]; /* "c_function" */
extern const char D_15bce57[11]; /* "HksClosure" */
extern const char D_15b94f0[12]; /* "environment" */
extern const char D_15bce7d[7];  /* "method" */
extern const char D_15bce84[8];  /* "upvalue" */
extern const char D_14b31f3[6];  /* "false" */
extern const char D_14b31ee[5];  /* "true" */
extern const char D_15bcdfd[10]; /* "HashTable" */
extern const char D_15bce07[12]; /* "(metatable)" */
extern const char D_15bce8c[7];  /* "Method" */
extern const char D_15bce93[8];  /* "unnamed" */
extern const char D_14b3105[8];  /* "unknown" */
extern const char D_15bcdc8[19]; /* a name */
extern const char D_15bce9b[11]; /* a source's opening tag */
extern const char D_15bcea6[11]; /* its closing tag */
extern const char D_15bcdbe[10]; /* "lua_State" */
extern const char D_15bcddb[9];  /* "Registry" */
extern const char D_15bcde4[13]; /* "Global Table" */

/* derived names: the script compiler's formatter of its messages into a
 * buffer: vsprintf over the arguments after the format; the buffer's size
 * its callers pass is not used (they do not set it: the link drops it).
 * Defined in the writer's unit: the constructor's path buffer is handed to
 * it, and the base's constructor ends in two sibling calls, which the unit's
 * optimiser marks only when it sees this body keep no copy of the buffer
 * (cookbook 13781) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...) /* derived name */
{
    va_list args;
    va_start(args, format);
    int length = vsprintf(buffer, format, args);
    va_end(args);
    return length;
}

extern const char D_15bad89[6];  /* "%s?%s" */
extern const char D_15bad8f[10]; /* "[string \"" */
extern const char D_15bad99[3];  /* "\"]" */
extern const char D_15bad9c[3];  /* "\n\r" */

/* derived name: the size of a chunk's printed name (the buffer
 * enterMethod, 0xdd2f70, hands it) */
static const size_t CHUNK_ID_SIZE = 512;

/* derived name: a string copied into at most `size` bytes, always ended
 * at the last of them (each copy here is followed by its `size - 1` store) */
static inline void copyBounded(char *out, const char *string, size_t size)
{
    const size_t length = strlen(string) + 1;
    memcpy(out, string, length > size ? size : length);
    out[size - 1] = '\0';
}

/* derived names: as Lua 5.1's luaO_chunkid over a buffer of 512: a source
 * from "=" printed as it is, one from "@" (a file) cut to its last part
 * behind "...", any other as [string "..."] up to its first line break;
 * without a source "[string \"?\"]" through FUN_00d95b60 */
/* the null source's size argument is dead in FUN_00d95b60 (it never reads
 * it), so the module passes nothing in rsi; the '@' test first is what puts
 * the '=' compare first in the base's chain (SelectionDAGBuilder moves the
 * case whose block follows the switch to the end) */
void FUN_00db3a90(char *out, const char *source) /* derived name */
{
    if (!source) {
        FUN_00d95b60(out, CHUNK_ID_SIZE, D_15bad89, D_15bad8f, D_15bad99);
        return;
    }
    if (*source == '@') {
        const size_t length = strlen(source);
        if (length >= CHUNK_ID_SIZE - 6) {
            copyBounded(out, "...", 4);
            copyBounded(out + 3, source + (length - (CHUNK_ID_SIZE - 8)), CHUNK_ID_SIZE - 3);
        } else {
            copyBounded(out, source + 1, CHUNK_ID_SIZE);
        }
    } else if (*source == '=') {
        const size_t length = strlen(source);
        const size_t size = length > CHUNK_ID_SIZE ? CHUNK_ID_SIZE : length;
        copyBounded(out, source + 1, size);
    } else {
        copyBounded(out, "[string \"", 10);
        char *text = out + 9;
        const size_t line = strcspn(source, D_15bad9c);
        const size_t length = strlen(source);
        size_t end;
        if (line >= CHUNK_ID_SIZE - 16) {
            copyBounded(text, source, CHUNK_ID_SIZE - 13);
            copyBounded(out + CHUNK_ID_SIZE - 8, "...", 4);
            end = CHUNK_ID_SIZE - 14;
        } else {
            copyBounded(text, source, line + 1);
            end = line;
            if (line < length) {
                copyBounded(text + end, "...", 4);
                end += 3;
            }
        }
        copyBounded(text + end, "\"]", 3);
    }
}

/* Lua's luaH_next (leaf_00db98e0.cpp): the entry after a key */
HksObject FUN_00db98e0(HksTable *table, HksObject *key);

/* derived name: a thread's name (the body is not written) */
const char *FUN_00d964f0(const lua_State *state);

/* derived names: 0xdd2590, the writer's print: the format and its arguments
 * to the file of its handle */
void Object016bba90::FUN_00dd2590(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vfprintf(handle18->file, format, args);
    va_end(args);
}

/* derived names: 0xdd2650, the writer's constructor (graphheap's,
 * FUN_00de4790): the file the name gives opened for writing, a relative
 * name under "/hostapp/"; the handle made through the VM's allocation
 * function, the opening tag written and the state's thread walked
 * (FUN_013bf510); without the file the handle is null and the error "Error
 * opening %s in HeapVisualizer" is raised. The walker's state and this
 * class's are the lua_State under the types their slots read. The two last
 * calls are sibling calls with the canary checked first: the path buffer
 * goes only to FUN_00d95b60 (defined above) and fopen, neither of which
 * keeps it. */
Object016bba90::Object016bba90(lua_State *s, const char *name) : Object013c8500(s), thread(s)
{
    void *user;
    void *(*allocate)(void *, void *, size_t, size_t) = hksi_lua_getallocf(s, &user);
    handle18 = openFile(allocate, user, name, "w");
    if (!handle18) {
        FUN_00d9cfb0(thread, "Error opening %s in HeapVisualizer", name);
        return;
    }
    FUN_00dd2590("<havokscriptheap>\n");
    visit(reinterpret_cast<const Record00dd0ce0 *>(thread));
}

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16bba90 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00dd2650), a writer of the script heap's dump: it writes the closing
 * tag (the string at 0x15bcdaa, "</havokscriptheap>" and a newline) through
 * its own FUN_00dd2590 (variadic: `xor eax, eax` before the call), closes
 * the file of its handle at +0x18 and frees the handle through its
 * allocation function, then runs its base's destructor (tlg_game_object013c8500.h,
 * inlined in the module). FUN_00dd2890, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
extern const char D_15bcdaa[20];

Object016bba90::~Object016bba90()
{
    FUN_00dd2590(D_15bcdaa);
    FileHandle00de9a50 *handle = handle18;
    fclose(handle->file);
    handle->allocate(handle->user, handle, sizeof(FileHandle00de9a50), 0);
}

/* derived names: slot 81, 0xdd2900: a thread's tag, its name, the links to
 * the registry and to its global table, a link to each value of a collected
 * kind from the bottom of its stack to its top (read again at each step),
 * the links numbered from 1, the closing tag */
void Object016bba90::enterThread(const lua_State *state)
{
    FUN_00dd2590(D_15bccf7, state, D_15bcdbe);
    FUN_00dd2590(D_15bcdc8, FUN_00d964f0(state));
    FUN_00dd2590(D_15bcd4c, state->global->registry.value.pointer, D_15bcddb);
    FUN_00dd2590(D_15bcd4c, state->globalTable.value.pointer, D_15bcde4);
    int field = 1;
    for (const HksObject *value = state->stack; value < state->top; ++value) {
        switch (value->type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            FUN_00dd2590(D_15bcd1a, field, value->value.pointer, D_14b31f3);
            ++field;
            break;
        }
    }
    FUN_00dd2590(D_15bcdf1);
}

/* derived names: slot 86, 0xdd2a10: a table's tag, the link to its
 * metatable, then for each entry (Lua's next) whose key or value is of a
 * collected kind a link to each such one, numbered from 1, weak by the
 * metatable's mode ('k' the keys, 'v' the values), the closing tag */
void Object016bba90::enterTable00dd0f90(const HksTable *table)
{
    HksTable *hash = const_cast<HksTable *>(table);
    FUN_00dd2590(D_15bccf7, table, D_15bcdfd);
    if (hash->metatable)
        FUN_00dd2590(D_15bcd4c, hash->metatable, D_15bce07);
    HksObject key;
    key.type = 0;
    const int weakness = getTableWeakness(thread, hash);
    const char *weakValues = weakness & 1 ? D_14b31ee : D_14b31f3;
    const char *weakKeys = weakness & 2 ? D_14b31ee : D_14b31f3;
    int field = 1;
    for (;;) {
        const HksObject value = FUN_00db98e0(hash, &key);
        if (!(value.type & 0xf))
            break;
        /* an entry with neither its key nor its value of a collected kind
         * (a string, a table, a function, a userdata, a thread or a
         * structure) is skipped */
        switch (key.type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            break;
        default:
            switch (value.type & 0xf) {
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 12:
                break;
            default:
                continue;
            }
        }
        switch (key.type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            FUN_00dd2590(D_15bcd1a, field, key.value.pointer, weakKeys);
            break;
        }
        switch (value.type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            FUN_00dd2590(D_15bcd1a, field, value.value.pointer, weakValues);
            break;
        }
        ++field;
    }
    FUN_00dd2590(D_15bcdf1);
}

/* derived names: slot 86, 0xdd2cf0: a userdata's tag, its size, the link to
 * its environment unless it is the state's, the closing tag */
void Object016bba90::enterUserData(const UserData00dd2cf0 *userData)
{
    FUN_00dd2590(D_15bccf7, userData, D_15bce13);
    FUN_00dd2590(D_15bce1c, (userData->header >> 10) - 0x20);
    if (userData->environment != thread->globalTable.value.pointer)
        FUN_00dd2590(D_15bcd4c, userData->environment, D_15b94f0);
    FUN_00dd2590(D_15bcdf1);
}

/* derived names: slot 87, 0xdd2d70: a C function's tag, its count of
 * upvalues, a link (numbered from 1) to each upvalue of a collected kind
 * (4 to 10 and 12), the
 * link to its environment unless it is the state's, the closing tag */
void Object016bba90::enterCFunction(const Record00dd13d0 *function)
{
    FUN_00dd2590(D_15bccf7, function, D_15bce31);
    FUN_00dd2590(D_15bce3c, function->count);
    for (s64 i = 0; i < function->count;) {
        const HksObject *value = &function->values[i++];
        switch (value->type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            FUN_00dd2590(D_15bcd1a, static_cast<int>(i), value->value.pointer, D_14b31f3);
            break;
        }
    }
    if (function->environment != thread->globalTable.value.pointer)
        FUN_00dd2590(D_15bcd4c, function->environment, D_15b94f0);
    FUN_00dd2590(D_15bcdf1);
}

/* derived names: slot 88, 0xdd2e60: a closure's tag, its function's count of
 * upvalues, the link to its function, a link to each upvalue's value of a
 * collected kind, the link to its environment unless it is the state's, the
 * closing tag */
void Object016bba90::enterClosure(const Record00dd1460 *closure)
{
    FUN_00dd2590(D_15bccf7, closure, D_15bce57);
    FUN_00dd2590(D_15bce62, closure->function->count);
    FUN_00dd2590(D_15bcd4c, closure->function, D_15bce7d);
    for (int i = 0; i < closure->function->count; ++i) {
        const HksObject *value = closure->pointers[i]->value;
        switch (value->type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            FUN_00dd2590(D_15bcd4c, value->value.pointer, D_15bce84);
            break;
        }
    }
    if (closure->environment != thread->globalTable.value.pointer)
        FUN_00dd2590(D_15bcd4c, closure->environment, D_15b94f0);
    FUN_00dd2590(D_15bcdf1);
}

/* derived name: a source's element: its chunk name (FUN_00db3a90) written
 * into a buffer of its own and printed between the opening and closing tags
 * (the buffer's life ends with the element: cookbook 11550) */
static void writeSource(Object016bba90 *writer, const char *source)
{
    writer->FUN_00dd2590(D_15bce9b);
    char buffer[CHUNK_ID_SIZE];
    FUN_00db3a90(buffer, source);
    writer->FUN_00dd2590(buffer);
    writer->FUN_00dd2590(D_15bcea6);
}

/* derived names: slot 89, 0xdd2f70: a method's tag, its name and its source
 * from its debug record ("unnamed" and "unknown" without one), the source
 * written into a buffer first, a link (numbered from 3) to each pointer it
 * holds, the closing tag */
// The base checks the canary before its last print and makes that print a
// sibling call: FUN_00db3a90 is defined in this unit (its buffer parameter
// nocapture at the unit's stage, cookbook 13781's lever) and the buffer is
// writeSource's, its life ended before the links' loop (cookbook 11550).
void Object016bba90::enterMethod(const Record00dd1510 *method)
{
    FUN_00dd2590(D_15bccf7, method, D_15bce8c);
    const char *source;
    const char *name;
    if (const Record00dd2190 *debug = method->debug) {
        name = debug->name->data;
        source = debug->source->data;
    } else {
        name = D_15bce93;
        source = D_14b3105;
    }
    FUN_00dd2590(D_15bcdc8, name);
    writeSource(this, source);
    for (u32 i = 0; i < method->items.count; ++i)
        FUN_00dd2590(D_15bcd1a, i + 3, method->items.items[i], D_14b31f3);
    FUN_00dd2590(D_15bcdf1);
}

/* derived names: lua_newuserdata (FUN_00dba890), luaL_getmetatable
 * (leaf_00dd4020.cpp), luaL_checkudata (leaf_00dd3dd0.cpp) and
 * lua_pushfstring (FUN_00d97520) by their arguments, as leaf_00de8760.cpp
 * declares them */
void *FUN_00dba890(lua_State *state, unsigned long size);
void FUN_00dd4020(lua_State *s, const char *name);
void *FUN_00dd3dd0(lua_State *s, const char *name);
const char *FUN_00d97520(lua_State *state, const char *format, ...);

/* derived names: the io library's default file of a kind (Lua's g_iofile:
 * io.input passes 1 and "r", FUN_00de8550; io.output 2 and "w",
 * FUN_00de8570), kept in the running function's environment under the
 * kind. With an argument, a file name (a string or a number) is opened in
 * the mode as io.open opens it (FUN_00de8760) and its box made the default,
 * or a file's box already on the stack is; the error is raised when the
 * file does not open or the argument is neither. Without one the default
 * is pushed. The caller returns the one value left on the stack. In the
 * formatter's unit (FUN_00d95b60 above): the base's two error calls are
 * sibling calls after openFile's path buffer went to it (cookbook 13781). */
/* equal in the whole module (round 1597E): the default pushed first, its
 * early return before the argument's paths, keeps the failed allocation's
 * trap (openFile's store through a null handle) a block of its own at the
 * end (0xde8e2c); with the default last BranchFolding merged it into the
 * assertion's traps. */
void FUN_00de89f0(lua_State *s, int which, const char *mode)
{
    if (argumentCount(s) == 0) {
        hksi_lua_rawgeti(s, LUA_ENVIRONINDEX, which);
        return;
    }
    const HksObject *argument = s->base;
    const int type = argument < s->top ? argument->type & 0xf : -1;
    if (type == 3 || type == 4) {
        void *user;
        void *(*allocate)(void *, void *, size_t, size_t) = hksi_lua_getallocf(s, &user);
        const char *filename = toLString(s, 1, 0);
        FileHandle00de9a50 *handle = openFile(allocate, user, filename, mode);
        if (!handle) {
            const int error = errno;
            const char *message = strerror(error);
            if (filename)
                FUN_00d97520(s, "%s: %s", filename, message);
            else
                pushString(s, message);
            pushInteger(s, error);
            FUN_00dbe320(s, toLString(s, -2, 0));
            return;
        }
        setTop(s, 0);
        FileBox00de9a00 *box =
            static_cast<FileBox00de9a00 *>(FUN_00dba890(s, sizeof(FileBox00de9a00)));
        box->handle = handle;
        box->kind = 0;
        FUN_00dd4020(s, "FILE*");
        hksi_lua_setmetatable(s, -2);
        hksi_lua_pushvalue(s, -1);
        hksi_lua_rawseti(s, LUA_ENVIRONINDEX, which);
    } else {
        if (!FUN_00dd3dd0(s, "FILE*")) {
            setTop(s, 0);
            FUN_00dbe320(s, "wrong # 1 argument (file handle or filename");
            return;
        }
        hksi_lua_pushvalue(s, -1);
        hksi_lua_rawseti(s, LUA_ENVIRONINDEX, which);
        setTop(s, 1);
    }
}

/* derived names: Lua's getF (lauxlib), the file reader of hksL_loadfile
 * (FUN_00dde610, not written): one newline first when the skipped first
 * line was counted, then the file in pieces of 2048 bytes */
struct LoadFile00dde610 {
    int extraline;              /* +0x0 */
    FileHandle00de9a50 *handle; /* +0x8 */
    char buffer[0x800];         /* +0x10 */
};

const char *FUN_00dde610(lua_State *s, void *data, size_t *size);
int getc(FILE *stream);

/* hksL_loadfile (the name from its assertion messages, vm-aux.cpp lines 722
 * and 727): a file compiled as a chunk under the compiler's settings, the
 * call timed. The file opened as the VM's io opens it (a relative name under
 * "/hostapp/"), the error "cannot open" pushed and -5 returned when it does
 * not open. The chunk is named "@" and the file name, a "./" dropped and
 * every other run of dots kept (hksi_hksL_loadbuffer's rule); a first line
 * starting with "#" is skipped, its length counted for the reader, which
 * gives a newline in its place; otherwise the file is read from its start.
 * The name is taken off the stack after the load, the file closed and its
 * handle freed. derived names below. */
// NONMATCHING: 1302 bytes for 1279, 48/297 in a module with hks_assert.cpp, leaf_00d95b00.cpp and
// leaf_00dbe120.cpp (round 1635E, 3 compiles; the frame 0x978 is the base's). With the default allocator
// external (a GOT operand) the first 80 instructions and the size are the base's; with it defined (the
// whole module's case) register allocation moves. Left: the chunk name's copy loop, hksi_hksL_loadbuffer's
// open class (FUN_00dd4dd0): the base's loop is not rotated (the character tested, then `cmp r15d, 0x103;
// je` on the post-incremented index), here rotated with the index tested in the latch; then registers.
// getc (the import at 0x14b1be8) is not named by its NID in config/imports.base.txt.
int FUN_00dd48d0(lua_State *s, HksGlobal::HksCompilerSettings *settings, const char *filename)
{
    if (!(s != 0)) {
        hksAssertFailed(0x1e6734a2, "s != NULL", "hksL_loadfile",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 722);
    }
    HksApiTimer timer(s);
    if (!(filename != 0)) {
        hksAssertFailed(0xdbc0bd01, "filename != NULL", "hksL_loadfile",
                        "Parameter 'filename' must not be NULL", HKS_VM_AUX_FILE, 727);
    }
    void *user;
    void *(*allocate)(void *, void *, size_t, size_t) = hksi_lua_getallocf(s, &user);
    FileHandle00de9a50 *handle = openFile(allocate, user, filename, "rb");
    if (!handle) {
        const int error = errno;
        FUN_00d97520(s, "cannot open %s: %s", filename, strerror(error));
        return -5;
    }
    char chunkname[260];
    char *out = chunkname;
    unsigned dots = 0;
    for (unsigned i = 0; filename[i] != 0 && i != sizeof(chunkname) - 2; ++i) {
        if (filename[i] == '.') {
            ++dots;
        } else if (dots == 1 && (filename[i] == '/' || filename[i] == '\\')) {
            dots = 0;
        } else {
            for (; dots != 0; --dots)
                *out++ = '.';
            *out++ = filename[i];
        }
    }
    *out = 0;
    const char *source = FUN_00d97520(s, "@%s", chunkname);
    const int nameIndex = argumentCount(s);
    LoadFile00dde610 load;
    load.handle = handle;
    int extraline = 0;
    int c = getc(handle->file);
    if (c == '#') {
        extraline = 1;
        while (c != -1 && c != '\n') {
            ++extraline;
            c = static_cast<char>(getc(handle->file));
        }
    } else {
        fpos_t position;
        fgetpos(handle->file, &position);
        fseek(handle->file, 0, SEEK_SET);
    }
    load.extraline = extraline;
    const int status = FUN_00dcdf60(s, settings, FUN_00dde610, &load, source);
    hksi_lua_remove(s, nameIndex);
    fclose(handle->file);
    handle->allocate(handle->user, handle, sizeof(FileHandle00de9a50), 0);
    return status;
}
