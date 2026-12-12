/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: the state of a chunk's dump (Lua's DumpState as the VM's
 * dumper reads it, FUN_00d9c580 and FUN_00dba580): the writer and its data,
 * whether the sizes are written byte-swapped, the writer's first nonzero
 * result, after which nothing more is written, and the bytes written */
struct HksDumpState { /* derived name */
    lua_State *state;
    int (*writer)(lua_State *state, const void *block, size_t size, void *data); /* +0x8 */
    void *data;                                                                  /* +0x10 */
    /* +0x18, derived name: how much of the debug information is left out:
     * 0 none, 1 the lines, the local variables and the upvalues' names,
     * 2 all of it (FUN_00d9c580) */
    int strip;
    int swapBytes; /* +0x1c */
    int status;    /* +0x20 */
    u8 unknown24[0x4];
    /* +0x28 and +0x30, derived names: the table of the structure types the
     * code names, each id marked true, and whether there is one
     * (FUN_00d9c580) */
    HksTable *structures;
    int usesStructures;
    u8 unknown34[0xc];
    u64 written; /* +0x40 */
};

static inline void dumpBlock(const void *block, size_t size, HksDumpState *dump) /* derived name */
{
    if (dump->status == 0) {
        dump->status = dump->writer(dump->state, block, size, dump->data);
        dump->written += size;
    }
}

/* derived name: Lua's DumpString: the size with its terminator (0 for no
 * string), swapped when the dump swaps, then the characters */
void FUN_00d9c4a0(HksDumpState *dump, const HksString *string) /* derived name */
{
    if (string) {
        size_t size = (string->lengthAndFlags & 0x3fffffffffffffffULL) + 1;
        size_t stored = dump->swapBytes == 0 ? size : __builtin_bswap64(size);
        dumpBlock(&stored, sizeof stored, dump);
        dumpBlock(string->data, size, dump);
    } else {
        size_t size = 0;
        dumpBlock(&size, sizeof size, dump);
    }
}

/* derived names: a size and an int written as DumpString writes its size,
 * swapped when the dump swaps */
static inline void dumpSize(size_t value, HksDumpState *dump) /* derived name */
{
    size_t stored = dump->swapBytes == 0 ? value : __builtin_bswap64(value);
    dumpBlock(&stored, sizeof stored, dump);
}

static inline void dumpInt(u32 value, HksDumpState *dump) /* derived name */
{
    u32 stored = dump->swapBytes == 0 ? value : __builtin_bswap32(value);
    dumpBlock(&stored, sizeof stored, dump);
}

/* derived names: whether the table of the structure types dumped holds the
 * id (as a light userdata, type 2), and the id marked true in it */
static inline bool wasDumped(HksTable *dumped, u16 id) /* derived name */
{
    HksObject key;
    key.value.pointer = reinterpret_cast<void *>(static_cast<size_t>(id));
    key.type = 2;
    return FUN_00d9bf30(dumped, &key).type & 0xf;
}

static inline void markDumped(lua_State *state, HksTable *dumped, u16 id) /* derived name */
{
    HksObject key;
    HksObject value;
    key.value.pointer = reinterpret_cast<void *>(static_cast<size_t>(id));
    value.value.boolean = 1;
    key.type = 2;
    value.type = 1;
    FUN_00d9c0e0(dumped, state, &key, &value);
}

/* derived name: a structure type dumped once: its name, id, meta, whether
 * it allows a backing table and its slots, each slot's name, structure,
 * type, whether internal and its index; then every structure type a slot
 * of type 12 holds, by its id (lua_dump, FUN_00dd70f0) */
void FUN_00dba580(lua_State *state, HksTable *dumped, HksDumpState *dump,
                  const HksStructurePrototype *type) /* derived name */
{
    const u16 id = type->id;
    if (wasDumped(dumped, id))
        return;
    markDumped(state, dumped, id);
    FUN_00d9c4a0(dump, type->name);
    dumpSize(type->id, dump);
    dumpInt(type->meta, dump);
    dumpInt(type->allowsBackingTable, dump);
    dumpSize(type->slotCount, dump);
    for (size_t i = 0; i < type->slotCount; ++i) {
        const HksStructSlot &slot = type->slots[i];
        FUN_00d9c4a0(dump, slot.name);
        dumpSize(slot.structure, dump);
        dumpInt(slot.type, dump);
        dumpInt(slot.internal, dump);
        dumpSize(slot.index, dump);
    }
    for (size_t i = 0; i < type->slotCount; ++i) {
        const HksStructSlot &slot = type->slots[i];
        if (slot.type == 12)
            FUN_00dba580(state, dumped, dump, structureById(state, slot.structure));
    }
}

extern const char D_15ba18a[8]; /* "_______" */

/* derived names: a byte and a number written; the number's bytes swapped
 * when the dump swaps, as dumpInt swaps an int's (the base keeps the number
 * a float across the choice, 0xd9ca30: the swap takes its own copy) */
static inline void dumpByte(u8 value, HksDumpState *dump) /* derived name */
{
    dumpBlock(&value, sizeof value, dump);
}

static inline float swappedNumber(float value) /* derived name */
{
    u32 bits;
    float swapped;
    memcpy(&bits, &value, sizeof bits);
    bits = __builtin_bswap32(bits);
    memcpy(&swapped, &bits, sizeof swapped);
    return swapped;
}

static inline void dumpNumber(float value, HksDumpState *dump) /* derived name */
{
    float stored = dump->swapBytes == 0 ? value : swappedNumber(value);
    dumpBlock(&stored, sizeof stored, dump);
}

/* derived name: Lua's DumpFunction as the VM writes a script function
 * (lua_dump, FUN_00dd70f0, and itself for the functions defined in it;
 * parentSource is the enclosing function's source, whose name is then not
 * written again). First the structure types the code names are marked in
 * the dump's table (the id in the instruction after a 0x4b, a 0x50 or a
 * 0x51 whose bits 21 to 24 are 12, or in a 0x53 or 0x59 itself). Then the
 * header (the upvalues, the parameters, the flags without bits 3 and 4,
 * +0x12), the code (its size and address where the global's vmLoop is
 * set; else its size, padding to four bytes and the instructions), the
 * constants by type, the debug information by the dump's strip level and
 * the functions defined in it */
void FUN_00d9c580(HksDumpState *dump, const HksProto *function,
                  const HksString *parentSource) /* derived name */
{
    for (const u32 *pc = function->code; pc < function->code + function->codeSize; ++pc) {
        u32 instruction = *pc;
        switch (instruction >> 25) {
        case 0x51:
            if ((instruction & 0x1e00000) != 0x1800000)
                break;
        case 0x4b:
        case 0x50:
            instruction = pc[1];
        case 0x53:
        case 0x59: {
            HksObject key;
            HksObject value;
            key.value.pointer =
                reinterpret_cast<void *>(static_cast<size_t>((instruction >> 8) & 0x1ffff));
            value.value.boolean = 1;
            key.type = 2;
            value.type = 1;
            FUN_00d9c0e0(dump->structures, dump->state, &key, &value);
            dump->usesStructures = 1;
        } break;
        }
    }

    dumpInt(function->upvalueCount, dump);
    dumpInt(function->numParams, dump);
    dumpByte(function->flags & 0xe7, dump);
    dumpInt(function->unknown12, dump);

    if (dump->state->global->vmLoop != 0) {
        dumpSize(function->codeSize, dump);
        dumpSize(reinterpret_cast<size_t>(function->code), dump);
    } else {
        const u32 *code = function->code;
        const size_t codeSize = function->codeSize;
        dumpSize(codeSize, dump);
        dumpBlock(D_15ba18a, ((dump->written + 3) & ~size_t(3)) - dump->written, dump);
        if (dump->swapBytes != 0) {
            for (size_t i = 0; i < codeSize; ++i) {
                u32 swapped = __builtin_bswap32(code[i]);
                dumpBlock(&swapped, sizeof swapped, dump);
            }
        } else {
            dumpBlock(code, codeSize * sizeof(u32), dump);
        }
    }

    const u32 constantCount = function->constantCount;
    const HksObject *constants = function->constants;
    dumpInt(constantCount, dump);
    for (u32 i = 0; i < constantCount; ++i) {
        const HksObject *constant = &constants[i];
        switch (constant->type & 0xf) {
        case 0:
            dumpByte(0, dump);
            break;
        case 1:
            dumpByte(1, dump);
            dumpByte(constant->value.boolean, dump);
            break;
        case 2:
            dumpByte(2, dump);
            dumpSize(reinterpret_cast<size_t>(constant->value.pointer), dump);
            break;
        case 3:
            dumpByte(3, dump);
            dumpNumber(constant->value.number, dump);
            break;
        case 4:
            dumpByte(4, dump);
            FUN_00d9c4a0(dump, static_cast<const HksString *>(constant->value.pointer));
            break;
        default:
            dumpByte(0, dump);
            break;
        }
    }

    if (function->debugInfo == nullptr || dump->strip == 2) {
        dumpInt(0, dump);
    } else {
        const int strip = dump->strip;
        dumpInt(1, dump);
        if (strip == 1) {
            dumpInt(0, dump);
            dumpInt(0, dump);
            dumpInt(0, dump);
            dumpInt(function->debugInfo->lineDefined, dump);
            dumpInt(function->debugInfo->lastLineDefined, dump);
            FUN_00d9c4a0(dump, parentSource == nullptr ? function->debugInfo->source : nullptr);
            FUN_00d9c4a0(dump, function->debugInfo->name);
        } else {
            const u32 lineInfoCount = function->debugInfo->lineInfoCount;
            dumpInt(lineInfoCount, dump);
            const u32 localVariableCount = function->debugInfo->localVariableCount;
            dumpInt(localVariableCount, dump);
            const u32 upvalueNameCount = function->debugInfo->upvalueNameCount;
            dumpInt(upvalueNameCount, dump);
            dumpInt(function->debugInfo->lineDefined, dump);
            dumpInt(function->debugInfo->lastLineDefined, dump);
            FUN_00d9c4a0(dump, parentSource == nullptr ? function->debugInfo->source : nullptr);
            FUN_00d9c4a0(dump, function->debugInfo->name);
            for (u32 i = 0; i < lineInfoCount; ++i)
                dumpInt(function->debugInfo->lineInfo[i], dump);
            for (u32 i = 0; i < localVariableCount; ++i) {
                FUN_00d9c4a0(dump, function->debugInfo->localVariables[i].name);
                dumpInt(function->debugInfo->localVariables[i].startPc, dump);
                dumpInt(function->debugInfo->localVariables[i].endPc, dump);
            }
            for (u32 i = 0; i < upvalueNameCount; ++i)
                FUN_00d9c4a0(dump, function->debugInfo->upvalueNames[i]);
        }
    }

    const HksString *source =
        function->debugInfo != nullptr ? function->debugInfo->source : nullptr;
    dumpInt(function->protoCount, dump);
    for (u32 i = 0; i < u32(function->protoCount); ++i)
        FUN_00d9c580(dump, function->protos[i], source);
}
