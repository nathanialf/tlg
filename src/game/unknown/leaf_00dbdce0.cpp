/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_00dbdce0: the three blocks of a new table, its object (0x40 bytes,
 * kind 0, its head the size and the collector's white, linked first in the
 * list of objects at +0x30 of the memory manager), its hash part (kind 1)
 * and its array part (kind 2), each only when its size is not zero. When
 * one is missing the others are given back (the object cleared and left to
 * the collector), the collector asked for memory and the whole tried again;
 * after three tries the memory error is raised and the tries start over.
 * derived name */
// NONMATCHING: 1084 bytes for 1084, 286/288 single-unit (round 1366E, 6 compiles): the retry loop is the
// base's (two loops sharing the tries' test: cookbook 17980), every block and register the base's but one
// compare. The base keeps the threshold in rcx and folds the bytes in use into `cmp [rax+0x18], rcx` (seven
// other sites of the collector's check, 0xd98ac0 to 0xde0b40, have the same); this build folds whichever load
// is the compare's right operand (`used > threshold` folds the threshold, `threshold < used` the bytes with the
// test reversed). Lead: what makes the threshold's load unfoldable in the base (a second use, or a chain
// before the bytes' load).
void FUN_00dbdce0(lua_State *s, size_t hashBytes, size_t arrayBytes, void **blocks)
{
    HksGlobal *const global = s->global;
    checkCollector(s, global, 3);
    HksMemory00dc6090 *memory = reinterpret_cast<HksMemory00dc6090 *>(global);
    for (;;) {
        for (int attempt = 0; attempt < 3; ++attempt) {
            HksGcHead *table = 0;
            if (void *block = allocateBlock(memory, 0x40, 0)) {
                table = static_cast<HksGcHead *>(block);
                table->flags = static_cast<s64>(memory->white) | 0x40 << 10;
                table->next = memory->objects;
                memory->objects = table;
            }
            blocks[0] = table;
            int complete = table != 0;
            if (hashBytes) {
                blocks[1] = allocateBlock(memory, hashBytes, 1);
                complete &= blocks[1] != 0;
            }
            if (arrayBytes) {
                blocks[2] = allocateBlock(memory, arrayBytes, 2);
                complete &= blocks[2] != 0;
            }
            if (complete)
                return;
            if (blocks[0]) {
                memset(reinterpret_cast<u8 *>(blocks[0]) + 0x10, 0, 0x30);
                static_cast<HksGcHead *>(blocks[0])->flags &= ~1ull;
                blocks[0] = 0;
            }
            if (blocks[1]) {
                freeBlock(s, blocks[1], hashBytes, 1);
                blocks[1] = 0;
            }
            if (blocks[2]) {
                freeBlock(s, blocks[2], arrayBytes, 2);
                blocks[2] = 0;
            }
            collectForMemory(s);
        }
        raiseMemoryError(s);
    }
}
