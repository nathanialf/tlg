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

/* Lua's luaH_next (leaf_00db98e0.cpp): the entry after a key */
HksObject FUN_00db98e0(HksTable *table, HksObject *key);

/* derived name: a thread's name (the body is not written) */
const char *FUN_00d964f0(const lua_State *state);

/* derived name: writes a source name into the buffer (the body is not
 * written; 0xdd2f70 hands it a 512-byte buffer and prints what it holds) */
void FUN_00db3a90(char *buffer, const char *source);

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
// NONMATCHING: module only. Equal (197 instructions, 732 bytes) in a mini with hks_assert.cpp (round 1777E:
// hksAssertFailed is in line in the base, its printf at 0xdd2ce3); single-unit the assertion is a call. Found:
// the collected-kind tests are switches at the site like the siblings' (the base lowers four as bit tests of
// 0x17f0 from 0), and the metatable is tested and printed as the visitor's own u64 member (the weakness's
// reload then merges with a constant 0 on the skip path, base `mov esi, 0`). Not a row: the cast below
// is between two models of one table (Table00dd0f90, the visitor's view, and HksTable): the visitor's
// record merged into HksTable removes it.
void Object016bba90::enterTable00dd0f90(const Table00dd0f90 *table)
{
    HksTable *hash = reinterpret_cast<HksTable *>(const_cast<Table00dd0f90 *>(table));
    FUN_00dd2590(D_15bccf7, table, D_15bcdfd);
    if (table->unknown10)
        FUN_00dd2590(D_15bcd4c, table->unknown10, D_15bce07);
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
// NONMATCHING: 235 bytes for 236, 27/67 single-unit (round 911E, 2 compiles; three before). With a 64-bit
// signed counter the pointer walk, the 64-bit compare with the sign-extended count and the field number as a
// 32-bit add of its own are the base's. One residual: the base steps the counter in the loop's first block
// (`mov rdx, r12; lea r12, [rdx+1]` at 0xdd2dd3, the old value kept for `inc edx` in the arm), this build in
// the last (`lea edx, [r12+1]` in the arm, `inc r12` after the call). Measured: an int counter with `i + 1`
// in the arm gives the increment in both arms (238 bytes); an int counter with a second int counted beside
// it shares the 64-bit increment (`inc rbx` first, `mov edx, ebx`, 233 bytes). Lead: what puts the 64-bit
// increment in the first block without the field number reading it.
void Object016bba90::enterCFunction(const Record00dd13d0 *function)
{
    FUN_00dd2590(D_15bccf7, function, D_15bce31);
    FUN_00dd2590(D_15bce3c, function->count);
    for (s64 i = 0; i < function->count; ++i) {
        const HksObject *value = &function->values[i];
        switch (value->type & 0xf) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
            FUN_00dd2590(D_15bcd1a, static_cast<int>(i) + 1, value->value.pointer, D_14b31f3);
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

/* derived names: slot 89, 0xdd2f70: a method's tag, its name and its source
 * from its debug record ("unnamed" and "unknown" without one), the source
 * written into a buffer first, a link (numbered from 3) to each pointer it
 * holds, the closing tag */
// NONMATCHING: the base checks the canary before its last print and makes
// that print a sibling call. Two things stop it here (round 603E, scratch
// e603/lt.ll: with both changed in the linked module the function is equal):
// the print is not marked `tail` (the unit's TailCallElim sees the buffer
// escape into FUN_00db3a90, defined in another unit), and the buffer's
// llvm.lifetime.end follows it, which code generation will not move past
// (isInTailCallPosition, CodeGen/Analysis.cpp:507-520). So the buffer is not
// this function's local in the unit: a helper's, which the unit does not
// inline and the link does. TailCallElim at the link is not the base's (22
// rows lost, e603/notes.md). Round 605E, read, not compiled: a helper of this
// unit holding the buffer is inlined here before this function's TailCallElim
// runs (static: the last-call credit; external: its cost is far under 225),
// and the declared FUN_00db3a90 is then an escape point
// (TailRecursionElimination.cpp:233-244, 296-338); the base has no such helper
// out of line (0xdb3a90's callers are 0xd908f0, 0xdb3930 and this). What is
// left: FUN_00db3a90's buffer known nocapture in this unit, which needs it and
// FUN_00d95b60 (its print, to the import at 0x14b1bb8) defined here: one
// script unit from 0xd95b60 to here, not shown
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
    FUN_00dd2590(D_15bce9b);
    char buffer[512];
    FUN_00db3a90(buffer, source);
    FUN_00dd2590(buffer);
    FUN_00dd2590(D_15bcea6);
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
