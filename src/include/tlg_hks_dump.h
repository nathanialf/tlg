/* Havok Script: the chunk dumper's state (FUN_00dcef50, FUN_00dcf090,
 * FUN_00dcede0, FUN_00dcf1c0) and the buffer a dump into memory collects
 * (FUN_013c8890 the writer, FUN_00de3860 its user). */
#ifndef TLG_HKS_DUMP_H
#define TLG_HKS_DUMP_H

#include "tlg_game_chunkstack.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the chunk dumper's state as FUN_00dcef50 and FUN_00dcf090
 * read it: its script state and the count of values it has referenced
 * (each kept in the table at the frame's second slot, the value as the key
 * and its count, a light userdata, as the value); 0x48 bytes (FUN_00de3860
 * builds one in its frame: the words from +0x28 cleared in one 32-byte
 * store) */
struct ChunkDumper00dcef50 {
    lua_State *state;
    void *unknown8;
    /* +0x10 and +0x20, derived names: Lua's lua_Writer and the data
     * handed to it: nonzero when the block was not written */
    int (*writer)(lua_State *state, const void *block, size_t size, void *data);
    void *unknown18;
    void *data;
    u64 referenceCount; /* +0x28 */
    void *unknown30;
    void *unknown38;
    void *unknown40;
};

/* derived name: the value on the stack's top written (its body not written) */
void FUN_00dcf1c0(ChunkDumper00dcef50 *dumper);

/* derived names: the bytes a dump collects: the block at +0x0, its capacity
 * at +0x8, the count at +0x10 and the state whose allocator gives the block
 * at +0x18 */
struct DumpBuffer013c8890 {  /* derived name */
    char *data;              /* +0x0 */
    size_t capacity;         /* +0x8 */
    size_t size;             /* +0x10 */
    HksState00dd1740 *state; /* +0x18 */

    /* appends a byte; a full buffer first doubles its capacity (a new
     * block from FUN_013bd790 with the tag 21, the bytes copied, the old
     * block freed through the allocator) */
    void push(const char &c) /* derived name */
    {
        if (size == capacity) {
            const size_t doubled = capacity * 2;
            char *block = static_cast<char *>(FUN_013bd790(state, doubled, 21));
            memcpy(block, data, capacity);
            externalFree(state, data, capacity, 21);
            data = block;
            capacity = doubled;
        }
        data[size] = c;
        ++size;
    }
};

/* FUN_013c8890: a writer in lua_Writer's form, appending to a
 * DumpBuffer013c8890 */
int FUN_013c8890(lua_State *, const void *bytes, size_t size, void *user); /* derived name */

#endif
