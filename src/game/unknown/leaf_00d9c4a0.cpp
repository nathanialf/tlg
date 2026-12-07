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
    u8 unknown18[0x4];
    int swapBytes; /* +0x1c */
    int status;    /* +0x20 */
    u8 unknown24[0x1c];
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
    key.value.pointer = reinterpret_cast<void *>(static_cast<size_t>(id));
    key.type = 2;
    HksObject value;
    value.type = 1;
    value.value.boolean = 1;
    FUN_00d9c0e0(dumped, state, &key, &value);
}

/* derived name: a structure type dumped once: its name, id, meta, whether
 * it allows a backing table and its slots, each slot's name, structure,
 * type, whether internal and its index; then every structure type a slot
 * of type 12 holds, by its id (lua_dump, FUN_00dd70f0) */
// NONMATCHING: 784 bytes for 784, 216/218 (round 1544E, 5 compiles): structureById gives the base's unsigned
// index (`dec eax`); left is the order of markDumped's three stores before FUN_00d9c0e0, the base writing
// [rbp-0x48] = 1, [rbp-0x40] = 2, [rbp-0x50] = 1 and this build -0x50, -0x40, -0x48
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
