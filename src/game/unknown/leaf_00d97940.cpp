/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"
#include "tlg_hks_memory.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a block read of the script loader (its message "%s: %s in
 * precompiled chunk", as Lua's lundump.c): FUN_013bd670 reads the block, and
 * when the int at +0x34 is set (the chunk's byte order differs) each element
 * of the size (1, 2, 4 or 8: the jump table 0x1559d28 over 1 to 8) has its
 * bytes reversed; any other size pushes "bad size" with FUN_00d96630 (as
 * luaO_pushfstring, with the state at +0x0 and the chunk's name at +0x70 of
 * the stream) and gives 0. Returns 0 when the read fails, else 1. The
 * stream's and the reader's other fields are not traced. */
struct Stream00d97940; /* derived name */

const char *FUN_00d96630(lua_State *s, const char *format, ...); /* derived name */

/* derived names: the reader's source of blocks, called with the value at
 * +0x8 and its data at +0x18: the next block and its size, null or empty
 * at the end */
typedef const u8 *(*ReadFunction00d97940)(void *owner, void *data, size_t *size);

struct Reader00d97940 {        /* derived name */
    Stream00d97940 *stream;    /* +0x0 */
    lua_State *owner;          /* +0x8: the script state, whose heap gives the buffer */
    ReadFunction00d97940 read; /* +0x10 */
    void *data;                /* +0x18 */
    size_t available;          /* +0x20: the bytes left of the block */
    const u8 *cursor;          /* +0x28 */
    int ended;                 /* +0x30: 1 once the source has no more */
    int swap;                  /* +0x34 */
    u32 sizeSize;              /* +0x38: the chunk's size_t width */
    u8 unknown3c[0x4];
    char *buffer;      /* +0x40: a string's characters, from the state's heap */
    size_t bufferSize; /* +0x48 */
    size_t total;      /* +0x50: the bytes read */

    /* derived name: the next block of the source taken, false at its end */
    bool fill()
    {
        size_t size;
        const u8 *block = read(owner, data, &size);
        if (!block || !size) {
            ended = 1;
            return false;
        }
        available = size;
        cursor = block;
        return ended != 1;
    }

    inline void endError();
    inline bool skip(size_t bytes);
    template <typename T> inline int view(T **at, size_t count);
};

/* derived names: the header of the chunk as the loader reads it: how a
 * function's instructions are stored (+0x18: 0 copied, 1 in place in the
 * source's block, 2 an address) and its options (+0x1c: bit 0 allows a
 * light userdata constant) */
struct ChunkHeader00d97c30 { /* derived name */
    u8 unknown0[0x18];
    int codeMode; /* +0x18 */
    u32 flags;    /* +0x1c */
};

/* derived names: the loader of a precompiled chunk (as Lua's LoadState):
 * its state, the reader of its bytes at +0x10, the depth of the functions
 * being loaded (+0x68), the chunk's name (+0x70) and its header (+0x80) */
struct Stream00d97940 { /* derived name */
    lua_State *state;   /* +0x0 */
    u8 unknown8[0x8];
    Reader00d97940 reader; /* +0x10 */
    u32 depth;             /* +0x68 */
    u8 unknown6c[0x4];
    const char *name; /* +0x70 */
    u8 unknown78[0x8];
    ChunkHeader00d97c30 *header; /* +0x80 */
};

static_assert(offsetof(Stream00d97940, reader) == 0x10 && offsetof(Stream00d97940, depth) == 0x68 &&
                  offsetof(Stream00d97940, header) == 0x80,
              "Stream00d97940::header");

/* derived name: `bytes` bytes of the chunk copied to `data`, across the
 * source's blocks; "unexpected end" pushed (as FUN_00d97940's message) and
 * 0 when the source ends first, else 1 */
int FUN_013bd670(Reader00d97940 *self, u8 *data, size_t bytes) /* derived name */
{
    if (self->available >= bytes) {
        memcpy(data, self->cursor, bytes);
        self->available -= bytes;
        self->cursor += bytes;
        self->total += bytes;
        return 1;
    }
    while (bytes) {
        if (self->available) {
            size_t count = self->available > bytes ? bytes : self->available;
            memcpy(data, self->cursor, count);
            self->available -= count;
            self->cursor += count;
            self->total += count;
            bytes -= count;
            if (!bytes)
                break;
            data += count;
        }
        if (!self->fill()) {
            FUN_00d96630(self->stream->state, "%s: %s in precompiled chunk", self->stream->name,
                         "unexpected end");
            return 0;
        }
    }
    return 1;
}

int FUN_00d97940(Reader00d97940 *self, u8 *data, size_t bytes, size_t size) /* derived name */
{
    if (!FUN_013bd670(self, data, bytes))
        return 0;
    if (!self->swap)
        return 1;
    switch (size) {
    case 1:
        break;
    case 2:
        for (u8 *p = data; bytes != 0; bytes -= 2, p += 2) {
            u8 t = p[0];
            p[0] = p[1];
            p[1] = t;
        }
        break;
    case 4:
        for (u8 *p = data; bytes != 0; bytes -= 4, p += 4) {
            u8 t = p[0];
            p[0] = p[3];
            p[3] = t;
            t = p[1];
            p[1] = p[2];
            p[2] = t;
        }
        break;
    case 8:
        for (u8 *p = data; bytes != 0; bytes -= 8, p += 8) {
            u8 t = p[0];
            p[0] = p[7];
            p[7] = t;
            t = p[1];
            p[1] = p[6];
            p[6] = t;
            t = p[2];
            p[2] = p[5];
            p[5] = t;
            t = p[3];
            p[3] = p[4];
            p[4] = t;
        }
        break;
    default:
        FUN_00d96630(self->stream->state, "%s: %s in precompiled chunk", self->stream->name,
                     "bad size");
        return 0;
    }
    return 1;
}

/* derived name: Lua's LoadString (lundump.c): a string of the chunk, its
 * size first (the chunk's size_t width; a 4-byte one read as FUN_00d97940
 * reads it, inlined), then its characters (the trailing nul counted in the
 * size) into the reader's buffer, grown to the size and 16 more (the old
 * one given back, tag 12), and made a string of the state; a size of 0 is
 * a null string. 0 when a read fails */
int FUN_00d97a60(Reader00d97940 *self, HksString **string) /* derived name */
{
    size_t size;
    int ok;
    const size_t width = self->sizeSize;
    if (width == 4) {
        u32 size32;
        ok = FUN_00d97940(self, reinterpret_cast<u8 *>(&size32), 4, 4);
        size = size32;
    } else {
        size_t sizeWide;
        ok = FUN_00d97940(self, reinterpret_cast<u8 *>(&sizeWide), width, width);
        size = sizeWide;
    }
    if (size == 0 && ok) {
        *string = 0;
        return 1;
    }
    if (size > self->bufferSize) {
        if (self->buffer)
            externalFree(self->owner, self->buffer, self->bufferSize, 12);
        self->bufferSize = size + 16;
        self->buffer = static_cast<char *>(FUN_013bd790(self->owner, size + 16, 12));
    }
    if (!ok || !FUN_013bd670(self, reinterpret_cast<u8 *>(self->buffer), size))
        return 0;
    *string = FUN_00dd0a60(&self->owner->global->strings, self->owner, self->buffer, size - 1);
    return 1;
}

/* the loader's messages (Lua's lundump.c error() and its reasons) */
extern const char D_15b9c61[28]; /* "%s: %s in precompiled chunk" */
extern const char D_15b9c7d[15]; /* "unexpected end" */
extern const char D_15b9d57[66]; /* the light userdata constant refused */
extern const char D_15b9d99[13]; /* "bad constant" */
extern const char D_15b9da6[3];  /* "=?" */
extern const char D_15b9da9[14]; /* "code too deep" */

/* derived name: Lua's lundump.c error(): the reason pushed as the
 * loader's message */
static inline void loadError(Stream00d97940 *loader, const char *why)
{
    FUN_00d96630(loader->state, D_15b9c61, loader->name, why);
}

inline void Reader00d97940::endError()
{
    loadError(stream, D_15b9c7d);
}

/* derived name: `bytes` bytes of the chunk stepped over in place (as
 * FUN_013bd670 reads them, nothing copied); false when the source ends
 * first */
inline bool Reader00d97940::skip(size_t bytes)
{
    if (available >= bytes) {
        available -= bytes;
        cursor += bytes;
        total += bytes;
        return true;
    }
    while (bytes) {
        if (available) {
            size_t count = available > bytes ? bytes : available;
            available -= count;
            cursor += count;
            total += count;
            bytes -= count;
            if (!bytes)
                break;
        }
        if (!fill()) {
            endError();
            return false;
        }
    }
    return true;
}

/* derived name: `count` values of the chunk used where they lie in the
 * source's block, `*at` their start; 0 when the source ends first or
 * there is no block */
template <typename T> inline int Reader00d97940::view(T **at, size_t count)
{
    const u8 *start = 0;
    if (available || fill())
        start = cursor;
    else
        endError();
    if (!skip(count * sizeof(T)))
        return 0;
    *at = reinterpret_cast<T *>(const_cast<u8 *>(start));
    return start != 0;
}

/* derived name: an int of the chunk (4 bytes, in the chunk's order) */
static inline int loadInt(Reader00d97940 *reader, int *value)
{
    return FUN_00d97940(reader, reinterpret_cast<u8 *>(value), 4, 4);
}

/* derived name: a size of the chunk, in the chunk's size_t width */
static inline int loadSize(Reader00d97940 *reader, size_t *value)
{
    const size_t width = reader->sizeSize;
    int ok;
    if (width == 4) {
        u32 value32;
        ok = FUN_00d97940(reader, reinterpret_cast<u8 *>(&value32), 4, 4);
        *value = value32;
    } else {
        size_t valueWide;
        ok = FUN_00d97940(reader, reinterpret_cast<u8 *>(&valueWide), width, width);
        *value = valueWide;
    }
    return ok;
}

/* derived name: the chunk's position brought to a multiple of 4, the
 * padding read */
static inline void alignTo4(Reader00d97940 *reader)
{
    size_t padding;
    FUN_013bd670(reader, reinterpret_cast<u8 *>(&padding),
                 ((reader->total + 3) & ~static_cast<size_t>(3)) - reader->total);
}

/* derived name: a function's debug information with room for its line
 * numbers, its local variables and its upvalues' names after it */
static inline HksDebugInfo *newDebugInfo(lua_State *s, unsigned lines, unsigned locals,
                                         unsigned upvalues)
{
    HksDebugInfo *debugInfo = static_cast<HksDebugInfo *>(
        FUN_013bd790(s,
                     sizeof(HksDebugInfo) + lines * sizeof(int) +
                         locals * sizeof(HksLocalVariable) + upvalues * sizeof(HksString *),
                     0x25));
    debugInfo->lineInfoCount = lines;
    debugInfo->localVariableCount = locals;
    debugInfo->upvalueNameCount = upvalues;
    return debugInfo;
}

/* derived name: the profiler's record of a loaded function
 * (leaf_00dcaba0.cpp) */
void FUN_00dcb620(Writer00dcaee0 *writer, HksProto *proto);

/* derived name: a collected object of a size and a kind (leaf_00d98ac0.cpp) */
void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type);

/* derived name: Lua's LoadFunction (lundump.c): a function's code read
 * from the chunk into `proto`: its counts and flags, its instructions (as
 * the header stores them), its constants, its debug information (the
 * source the parent's when the chunk names none) and the functions it
 * defines, each loaded in turn; then the debugger and the profiler told.
 * 0 when a read fails */
// NONMATCHING: 3571 bytes for 3714, 525/1004 in an aligned diff single-unit (round 1462E, 2 compiles,
// written only). Every block and call is the base's in order; left: (1) the stack slots (base: the
// debug flag at -0x4c, the constants' count at -0x3c, the type byte at -0x40); (2) the code section
// tests ok before the count and the debug section ok before the flag (the base the other way);
// (3) the registers follow (loader r12, proto r14, parent source r15 in the base)
int FUN_00d97c30(Stream00d97940 *loader, HksProto *proto, HksString *source) /* derived name */
{
    if (++loader->depth > 0x80) {
        loadError(loader, D_15b9da9);
        return 0;
    }
    Reader00d97940 *reader = &loader->reader;
    int value = 0;
    int ok = loadInt(reader, &value);
    proto->upvalueCount = value;
    ok = ok && loadInt(reader, &value);
    proto->numParams = value;
    ok = ok && FUN_00d97940(reader, &proto->flags, 1, 1);
    const int mode = loader->header->codeMode;
    if (mode == 1)
        proto->flags |= 8;
    else if (mode == 2)
        proto->flags |= 0x18;
    ok = ok && loadInt(reader, &value);
    proto->unknown12 = value;

    size_t codeSize = 0;
    ok = ok && loadSize(reader, &codeSize);
    proto->codeSize = codeSize;
    proto->code = 0;
    if (proto->codeSize != 0 && ok) {
        switch (loader->header->codeMode) {
        case 0:
            proto->code =
                static_cast<u32 *>(FUN_013bd790(loader->state, proto->codeSize * sizeof(u32), 10));
            alignTo4(reader);
            ok = FUN_00d97940(reader, reinterpret_cast<u8 *>(proto->code),
                              proto->codeSize * sizeof(u32), 4);
            break;
        case 1:
            alignTo4(reader);
            ok = reader->view(&proto->code, proto->codeSize);
            break;
        case 2: {
            size_t address;
            ok = loadSize(reader, &address);
            if (ok) {
                proto->code = reinterpret_cast<u32 *>(address);
                ok = proto->code != 0;
            }
            break;
        }
        }
    }

    if (ok) {
        int count = 0;
        ok = loadInt(reader, &count);
        proto->constantCount = count;
        if (ok && count) {
            proto->constants = static_cast<HksObject *>(
                FUN_013bd790(loader->state, static_cast<unsigned>(count) * sizeof(HksObject), 6));
            memset(proto->constants, 0,
                   static_cast<unsigned>(proto->constantCount) * sizeof(HksObject));
            for (unsigned i = 0; ok && i < static_cast<unsigned>(proto->constantCount); ++i) {
                HksObject *constant = &proto->constants[i];
                u8 type = 14;
                ok = FUN_00d97940(reader, &type, 1, 1);
                switch (type) {
                case 0:
                    constant->type = 0;
                    break;
                case 1: {
                    u8 boolean = 0;
                    if (ok)
                        ok = FUN_00d97940(reader, &boolean, 1, 1);
                    constant->value.boolean = boolean;
                    constant->type = 1;
                    break;
                }
                case 2:
                    if (loader->header->flags & 1) {
                        size_t pointer = 0;
                        if (ok)
                            ok = loadSize(reader, &pointer);
                        constant->value.pointer = reinterpret_cast<void *>(pointer);
                        constant->type = 2;
                    } else {
                        loadError(loader, D_15b9d57);
                    }
                    break;
                case 3: {
                    float number = 0;
                    if (ok)
                        ok = FUN_00d97940(reader, reinterpret_cast<u8 *>(&number), 4, 4);
                    constant->value.number = number;
                    constant->type = 3;
                    break;
                }
                case 4: {
                    HksString *string = 0;
                    if (ok)
                        ok = FUN_00d97a60(reader, &string);
                    constant->value.pointer = string;
                    constant->type = 4;
                    break;
                }
                default:
                    loadError(loader, D_15b9d99);
                    ok = 0;
                    break;
                }
            }
        } else {
            proto->constants = 0;
        }
    }

    int hasDebugInfo;
    loadInt(reader, &hasDebugInfo);
    if (hasDebugInfo && ok) {
        int lines = 0;
        int locals = 0;
        int upvalues = 0;
        const bool counted =
            loadInt(reader, &lines) && loadInt(reader, &locals) && loadInt(reader, &upvalues);
        HksDebugInfo *debugInfo = newDebugInfo(loader->state, lines, locals, upvalues);
        proto->debugInfo = debugInfo;
        int line = 0;
        ok = counted && loadInt(reader, &line);
        debugInfo->lineDefined = line;
        ok = ok && loadInt(reader, &line);
        debugInfo->lastLineDefined = line;
        if (ok && FUN_00d97a60(reader, &debugInfo->source)) {
            if (!debugInfo->source)
                debugInfo->source = source ? source
                                           : FUN_00dd0a60(&loader->state->global->strings,
                                                          loader->state, D_15b9da6, 2);
            ok = FUN_00d97a60(reader, &debugInfo->name);
            if (ok && lines) {
                debugInfo->lineInfo = reinterpret_cast<int *>(debugInfo + 1);
                ok = FUN_00d97940(reader, reinterpret_cast<u8 *>(debugInfo->lineInfo),
                                  debugInfo->lineInfoCount * sizeof(int), 4);
            }
            if (ok && locals) {
                debugInfo->localVariables = reinterpret_cast<HksLocalVariable *>(
                    reinterpret_cast<u8 *>(debugInfo + 1) + debugInfo->lineInfoCount * sizeof(int));
                for (unsigned i = 0; i < static_cast<unsigned>(debugInfo->localVariableCount);
                     ++i) {
                    HksLocalVariable *variable = &debugInfo->localVariables[i];
                    if (!FUN_00d97a60(reader, &variable->name) ||
                        !loadInt(reader, &variable->startPc) ||
                        !loadInt(reader, &variable->endPc)) {
                        ok = 0;
                        break;
                    }
                }
            }
            if (ok && upvalues > 0) {
                debugInfo->upvalueNames = reinterpret_cast<HksString **>(
                    reinterpret_cast<u8 *>(debugInfo + 1) + debugInfo->lineInfoCount * sizeof(int) +
                    static_cast<unsigned>(debugInfo->localVariableCount) *
                        sizeof(HksLocalVariable));
                for (unsigned i = 0; ok && i < static_cast<unsigned>(debugInfo->upvalueNameCount);
                     ++i)
                    ok = FUN_00d97a60(reader, &debugInfo->upvalueNames[i]);
            }
        } else {
            ok = 0;
        }
    }

    int protoCount = 0;
    ok = ok && loadInt(reader, &protoCount);
    if (ok && protoCount > 0) {
        proto->protos = static_cast<HksProto **>(
            FUN_013bd790(loader->state, protoCount * sizeof(HksProto *), 11));
        memset(proto->protos, 0, protoCount * sizeof(HksProto *));
        for (int i = 0; i < protoCount; ++i) {
            HksProto *child =
                static_cast<HksProto *>(FUN_00d98ac0(loader->state, sizeof(HksProto), 5));
            memset(&child->upvalueCount, 0, sizeof(HksProto) - offsetof(HksProto, upvalueCount));
            proto->protos[i] = child;
            proto->protoCount = i + 1;
            ok = FUN_00d97c30(loader, child, proto->debugInfo ? proto->debugInfo->source : 0);
            if (!ok)
                break;
        }
    }

    --loader->depth;
    lua_State *state = loader->state;
    if (HksDebugger *debugger = state->global->debugger) {
        ++debugger->depth;
        static_cast<Stepper00d91040 *>(debugger->user)->slot13(debugger, state, proto);
        --debugger->depth;
    }
    if (Writer00dcaee0 *profiler = loader->state->global->profiler)
        FUN_00dcb620(profiler, proto);
    return ok;
}
