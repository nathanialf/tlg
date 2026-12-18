/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the name of the slot a structure's meta structure is looked
 * up through (compared by address, as the names are made once) */
extern HksString D_598bc00;

/* derived name: the slot of a name a structure declares, 0 when none */
static inline HksStructSlot *findSlot(HksStructurePrototype *structure, const HksString *name)
{
    for (u64 i = 0; i < structure->slotCount; ++i)
        if (structure->slots[i].name == name)
            return &structure->slots[i];
    return 0;
}

/* derived names: the declared type of a structure's slot of a name, the
 * path to it recorded in the result: 0 when the structure declares it (its
 * type and structure agreeing with any found before), 1 for an error (too
 * long a path, an open structure, a disagreeing type), 2 when it is not
 * declared and the structure has no meta structure; a structure with one
 * is followed through its meta slot to the structure that slot's name
 * gives, and the answer there decides (the records and the type put back
 * when there is none) */
// NONMATCHING: equal in the module; target check: the switch's lookup table (the recursion's answer
// 0, 1 or 2 mapped to 0, 1, 1: `cmp ecx, 2; ja`, then `lea rdx, [rip+...]` and `mov eax, [rdx+rax*4]`
// at 0xdb081c..0xdb082f) is three dwords, 00000000 01000000 01000000 here and at 0x151f1a0 alike;
// layout_link.rodata_table_access takes the table's extent to the next PC-relative target in the
// module's .rodata, 24 bytes, and the twelve after the table (zero here; at 0x151f1ac 00000000 then
// 01010b01 02010c01, data of another object) are not the table's. Not a source difference.
int FUN_00db0520(Object016bb0c0 *self, HksStructurePrototype *structure, HksString *name,
                 TypeResult016bb0c0 *result) /* derived name */
{
    int status;
    if (HksStructSlot *slot = findSlot(structure, name)) {
        if (result->records.full())
            return 1;
        result->records.push(structure, slot, 0);
        int type = slot->type ? slot->type : -1;
        HksStructurePrototype *declared = 0;
        if (type == 12)
            declared = structureById(self->state, slot->structure);
        if (result->type != -1 && (result->type != type || result->structure != declared))
            return 1;
        result->type = type;
        result->structure = declared;
        status = 0;
    } else {
        if (structure->allowsBackingTable)
            return 1;
        if (!structure->meta)
            return 2;
        result->records.push(structure, 0, 0);
        status = 2;
    }
    if (!structure->meta)
        return status;
    int valid = result->valid;
    int type = result->type;
    HksStructurePrototype *declared = result->structure;
    size_t count = result->records.size();
    if (result->records.full())
        return 1;
    HksStructSlot *metaSlot = &structure->slots[1];
    result->records.push(structure, metaSlot, 1);
    if (metaSlot->type != 12)
        return 1;
    HksStructurePrototype *meta = structureById(self->state, metaSlot->structure);
    HksStructSlot *slot = findSlot(meta, &D_598bc00);
    if (!slot) {
        if (meta->allowsBackingTable)
            return 1;
        size_t pushed = result->records.size() - count;
        for (size_t i = 0; i < pushed; ++i)
            result->records.pop();
        result->valid = valid;
        result->structure = declared;
        result->type = type;
        return status;
    }
    if (result->records.full())
        return 1;
    result->records.push(meta, slot, 1);
    if (slot->type != 12)
        return 1;
    switch (FUN_00db0520(self, structureById(self->state, slot->structure), name, result)) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 1;
    }
    return status;
}
