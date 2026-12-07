/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_00d98ac0: a collected object of a size and a kind (an upvalue is
 * kind 0x12, FUN_00df0050), null for size 0: the collector's step checked
 * with a cost of 1, the block allocated, its head the size above bit 10,
 * the kind above bit 2 and the collector's white, linked first in the
 * memory manager's list of objects. A failed allocation asks the collector
 * for memory and tries again; the third failure in a row raises the memory
 * error first, and the tries start over. derived name */
// NONMATCHING: 584 bytes for 563, 19/144 single-unit (round 1375E, 3 compiles): the tries are the base's
// (2 at entry, tested for 0 after a failed allocation, the error then 3, the collection, `dec` on the latch:
// with the assertion's trap replaced by an extern call as a throwaway diagnostic the loop's blocks are the
// base's in order). Left: LoopRotate copies the allocation (an exiting header: the assertion's trap leaves the
// loop, cookbook 17980) and the copies are not tail-merged; the threshold's load folded into the compare
// (`cmp rax, [r12+0x180]`, the base `cmp [rax+0x18], rcx`, as FUN_00dbdce0).
void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type)
{
    if (!size)
        return 0;
    HksGlobal *const global = s->global;
    checkCollector(s, global, 1);
    HksMemory00dc6090 *memory = reinterpret_cast<HksMemory00dc6090 *>(global);
    void *block;
    for (int tries = 2;; --tries) {
        block = allocateBlock(memory, size, type);
        if (block)
            break;
        if (tries == 0) {
            raiseMemoryError(s);
            tries = 3;
        }
        collectForMemory(s);
    }
    HksGcHead *object = static_cast<HksGcHead *>(block);
    object->flags = size << 10 | static_cast<u64>(type) << 2 | static_cast<s64>(memory->white);
    object->next = memory->objects;
    memory->objects = object;
    return object;
}
