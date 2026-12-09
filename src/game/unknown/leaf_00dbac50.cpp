/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"
#include "tlg_hks_memory.h"
#include "tlg_libc.h"

void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type);
void *FUN_00d9c340(lua_State *state, int arrayCount, int hashCount);

/* derived names: a new instance of a structure (kind 0x14), its words up
 * to the last slot's index: the tags' word cleared, the prototype in word
 * 1, the rest cleared. With an array or a hash size it gets a backing
 * table of those sizes, which the prototype must allow (an error
 * otherwise): the table is kept alive by the collector while the instance
 * is allocated (the allocation inline here) and stored in word 3 */
// NONMATCHING: 779/779 bytes, 183/188 in a module with hks_assert.cpp (round 1626E, 4 compiles; the
// word count a size_t, so the base's `shl r15, 3` is shared by the size and the clearing). Every block
// and register is the base's but two classes shared with FUN_00d98ac0: (1) the threshold's load folded
// into the compare (`cmp rax, [r14+0x180]`, the base `mov rcx, [r14+0x180]; cmp [rax+0x18], rcx`); (2)
// the head's `or`: the base ors the size's shift with the white first (source order), here the white
// with the shift (stage-1 Reassociate by rank); an allocateObject out of line in FUN_00d98ac0's unit is
// not inlined at all (above the link's 175).
HksStruct *FUN_00dbac50(lua_State *s, HksStructurePrototype *prototype, int arraySize, int hashSize)
{
    if (arraySize == 0 && hashSize == 0) {
        const size_t last = prototype->slots[prototype->slotCount - 1].index;
        HksStruct *object = static_cast<HksStruct *>(
            FUN_00d98ac0(s, offsetof(HksStruct, words) + (last + 1) * sizeof(u64), 0x14));
        object->words[0] = 0;
        object->type = prototype;
        memset(&object->metatable, 0, (last - 1) * sizeof(u64));
        return object;
    }
    if (!prototype->allowsBackingTable)
        FUN_00d9cfb0(
            s, "Attempt to create a struct instance with a backing table, which isn't enabled in "
               "the prototype.");
    HksTable *table = static_cast<HksTable *>(FUN_00d9c340(s, arraySize, hashSize));
    HksObject &kept = s->global->collector.keptValue;
    kept.value.table = table;
    kept.type = 5;
    const size_t last = prototype->slots[prototype->slotCount - 1].index;
    HksStruct *object = static_cast<HksStruct *>(
        allocateObject(s, offsetof(HksStruct, words) + (last + 1) * sizeof(u64), 0x14));
    object->words[0] = 0;
    object->type = prototype;
    memset(&object->metatable, 0, (last - 1) * sizeof(u64));
    object->table = table;
    s->global->collector.keptValue.type = 0;
    return object;
}
