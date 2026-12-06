/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the chunk dumper's state as FUN_00dcef50 and FUN_00dcf090
 * read it: its script state and the count of values it has referenced
 * (each kept in the table at the frame's second slot, the value as the key
 * and its count, a light userdata, as the value) */
struct ChunkDumper00dcef50 {
    lua_State *state;
    u8 unknown8[0x8];
    /* +0x10 and +0x20, derived names: Lua's lua_Writer and the data
     * handed to it: nonzero when the block was not written */
    int (*writer)(lua_State *state, const void *block, size_t size, void *data);
    u8 unknown18[0x8];
    void *data;
    u64 referenceCount; /* +0x28 */
};

/* derived name: Lua's luaG_runerror by its arguments (FUN_00d9cfb0) */
int FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* derived name: the reference of the value on the stack's top (its count,
 * as a light userdata), null when it has none */
void *FUN_00dcef50(ChunkDumper00dcef50 *dumper)
{
    hksi_lua_pushvalue(dumper->state, -1);
    hksi_lua_rawget(dumper->state, 2);
    void *reference = toUserdataAt(dumper->state, -1);
    hksi_lua_pop(dumper->state, 1);
    return reference;
}

/* derived name: the value on the stack's top given the next reference
 * (the error when it has one already) */
void FUN_00dcf090(ChunkDumper00dcef50 *dumper)
{
    if (FUN_00dcef50(dumper))
        FUN_00d9cfb0(dumper->state, "A reference to %s already exists",
                     toLString(dumper->state, -1, 0));
    hksi_lua_pushvalue(dumper->state, -1);
    pushLightUserdata(dumper->state, reinterpret_cast<void *>(++dumper->referenceCount));
    hksi_lua_rawset(dumper->state, 2);
}

/* derived name: a block written through the dumper's writer */
static inline void writeBlock(ChunkDumper00dcef50 *dumper, const void *block, size_t size)
{
    if (dumper->writer(dumper->state, block, size, dumper->data))
        FUN_00d9cfb0(dumper->state, "Error writing to file");
}

/* derived name: the record of a value written before: the tag 14 and its
 * reference */
static inline void writeReference(ChunkDumper00dcef50 *dumper, void *reference)
{
    int tag = 14;
    writeBlock(dumper, &tag, sizeof(tag));
    writeBlock(dumper, &reference, sizeof(reference));
}

/* derived name: a record's tag written */
static inline void writeTag(ChunkDumper00dcef50 *dumper, int tag)
{
    writeBlock(dumper, &tag, sizeof(tag));
}

/* derived name: the value on the stack's top written (its body not written) */
void FUN_00dcf1c0(ChunkDumper00dcef50 *dumper);

/* derived name: an upvalue written (the callee of FUN_00dcf1c0 for a
 * closure's upvalues and a thread's open ones): its reference when it was
 * written before, else the tag 18 and its value under a new reference */
void FUN_00dcede0(ChunkDumper00dcef50 *dumper, HksUpvalue *upvalue)
{
    pushLightUserdata(dumper->state, upvalue);
    void *reference = FUN_00dcef50(dumper);
    if (reference) {
        writeReference(dumper, reference);
        hksi_lua_pop(dumper->state, 1);
    } else {
        FUN_00dcf090(dumper);
        writeTag(dumper, 18);
        lua_State *s = dumper->state;
        const HksObject *value = upvalue->value;
        HksObject *top = s->top;
        *top = *value;
        s->top = top + 1;
        FUN_00dcf1c0(dumper);
        hksi_lua_pop(dumper->state, 2);
    }
}
