/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_table.h"
#include "tlg_libc.h"

/* derived name: the floor of the base-2 logarithm of the bytes 0 to 255,
 * plus one (Lua 5.1's log_2 of luaO_log2) */
extern const u8 D_151f0a0[256];

/* derived name: the smallest power-of-two exponent at least x's (Lua's
 * ceillog2 over luaO_log2) */
static inline int ceilLog2(unsigned x)
{
    x -= 1;
    int l = 0;
    while (x >= 256) {
        l += 8;
        x >>= 8;
    }
    return l + D_151f0a0[x];
}

/* derived names: a new table with room for its array and hash parts (Lua's
 * luaH_new): the hash part a power of two of nodes (none for no hash
 * count), each node with its link before the nodes (FUN_00db9130), the
 * three blocks from FUN_00dbdce0, each part cleared, the object cleared
 * past its head and given the next seed */
void *FUN_00d9c340(lua_State *state, int arrayCount, int hashCount)
{
    ++state->global->tableCount;
    const unsigned size = hashCount ? 1u << ceilLog2(hashCount) : 0;
    const size_t hashBytes = size_t(size) * (sizeof(void *) + sizeof(HksNode));
    const unsigned arrayBytes = arrayCount * unsigned(sizeof(HksObject));
    void *blocks[3] = {0, 0, 0};
    FUN_00dbdce0(state, hashBytes, arrayBytes, blocks);
    HksTable *table = static_cast<HksTable *>(blocks[0]);
    memset(reinterpret_cast<u8 *>(table) + 0x10, 0, 0x30);
    state->global->tableSeed += 2;
    table->seed = state->global->tableSeed << 4;
    table->mask = size - 1;
    if (void *hash = blocks[1]) {
        memset(hash, 0, hashBytes);
        const unsigned count = table->mask + 1;
        table->nodes = reinterpret_cast<HksNode *>(static_cast<void **>(hash) + count);
        table->lastFree = table->nodes + count;
    } else {
        table->nodes = 0;
        table->lastFree = 0;
    }
    table->array = static_cast<HksObject *>(blocks[2]);
    if (arrayBytes && table->array)
        memset(table->array, 0, arrayBytes);
    table->arraySize = arrayCount;
    return table;
}
