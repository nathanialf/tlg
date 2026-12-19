/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the entry after a key of a table (leaf_00db9700.cpp) */
HksObject FUN_00db98e0(HksTable *table, HksObject *key);

/* derived name: the type tag byte of a structure's word at an index, as
 * structureWord reads it but unmasked */
static inline u8 structureTag(const HksStruct *structure, size_t index)
{
    return reinterpret_cast<const u8 *>(structure->words)[index / 8 * 64 + index % 8];
}

/* derived names: the entry after a key of a structure: its named slots
 * first (from the start for a nil key, after the slot a string key names),
 * those with a value, the key replaced by the slot's name and the value
 * returned; past the last slot the key is nil and its table's entries
 * follow; nil (both words 0) without a table */
// The result is one object, written in place on each way out (the slot's
// word and tag stored straight into it): its two halves are then promoted
// before the inliner runs, which keeps the join's tag ahead of its word
// (`xor eax, eax; mov edx, 0`, 0xdb9a86).
HksObject FUN_00db99b0(HksStruct *structure, HksObject *key) /* derived name */
{
    const HksStructurePrototype *type = structure->type;
    HksObject value;
    size_t i;
    if ((key->type & 0xf) == 4) {
        for (size_t n = 0; n < type->slotCount; ++n) {
            if (type->slots[n].name == key->value.pointer) {
                i = type->slots[n].position + 1;
                goto slots;
            }
        }
        goto table;
    } else if ((key->type & 0xf) == 0) {
        i = 0;
    } else {
        goto table;
    }
    slots:
    for (; i < type->slotCount; ++i) {
        const HksStructSlot &slot = type->slots[static_cast<u8>(i)];
        if (slot.internal == 0 && structureTag(structure, slot.index)) {
            key->value.pointer = slot.name;
            key->type = 4;
            value.value.pointer = reinterpret_cast<void *>(structure->words[slot.index]);
            value.type = structureTag(structure, slot.index) & 0xf;
            return value;
        }
    }
    key->type = 0;
table:
    if (HksTable *table = structure->table) {
        value = FUN_00db98e0(table, key);
    } else {
        value.value.pointer = 0;
        value.type = 0;
    }
    return value;
}
