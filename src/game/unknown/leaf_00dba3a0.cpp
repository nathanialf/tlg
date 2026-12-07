/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the type tag byte of a structure's word at an index, as
 * structureWord reads it but unmasked (FUN_00db99b0) */
static inline u8 structureTag(const HksStruct *structure, size_t index)
{
    return reinterpret_cast<const u8 *>(structure->words)[index / 8 * 64 + index % 8];
}

/* derived name: a value stored in another's place, the value taken first */
static inline void setObject(HksObject *to, const HksObject from)
{
    *to = from;
}

/* derived names: a step of an iteration over a structure, its place kept
 * in the iterator as a light userdata (nil to start, as bit 30 alone): bit
 * 30 with the place of the slot given last while the named slots are walked (those
 * with a value: the key the slot's name), then the count of entries passed
 * in its table: the array part (the key the index from 1 as a number), then
 * the hash part's nodes; the iterator nil at the end */
void FUN_00dba3a0(HksStruct *structure, HksObject *iterator, HksObject *key,
                  HksObject *value) /* derived name */
{
    size_t i = reinterpret_cast<size_t>(iterator->value.pointer);
    const size_t place = (iterator->type & 0xf) ? i : 0x40000000;
    if (place >> 30 == 1) {
        const HksStructurePrototype *type = structure->type;
        for (size_t n = (place & 0xbfffffff) + 1; n < type->slotCount; ++n) {
            const HksStructSlot &slot = type->slots[static_cast<u32>(n)];
            if (slot.internal == 0 && structureTag(structure, slot.index)) {
                iterator->value.pointer = reinterpret_cast<void *>(n | 0x40000000);
                iterator->type = 2;
                key->value.pointer = slot.name;
                key->type = 4;
                HksObject word;
                word.type = structureTag(structure, slot.index) & 0xf;
                word.value.pointer = reinterpret_cast<void *>(structure->words[slot.index]);
                *value = word;
                return;
            }
        }
        i = 0;
        iterator->value.pointer = 0;
        iterator->type = 2;
    }
    if (const HksTable *table = structure->table) {
        const u32 count = table->mask + table->arraySize + 1;
        for (; i < count; ++i) {
            if (i < table->arraySize) {
                const u32 index = i;
                if (table->array[index].type & 0xf) {
                    ++i;
                    key->value.number = static_cast<float>(i);
                    key->type = 3;
                    setObject(value, table->array[index]);
                    iterator->value.pointer = reinterpret_cast<void *>(i);
                    iterator->type = 2;
                    return;
                }
            } else {
                const u32 index = static_cast<u32>(i) - table->arraySize;
                if (table->nodes[index].value.type & 0xf) {
                    setObject(value, table->nodes[index].value);
                    ++i;
                    setObject(key, table->nodes[index].key);
                    iterator->value.pointer = reinterpret_cast<void *>(i);
                    iterator->type = 2;
                    return;
                }
            }
        }
    }
    iterator->type = 0;
}
