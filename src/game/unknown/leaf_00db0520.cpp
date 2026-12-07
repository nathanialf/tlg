/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the name of the slot a structure's meta structure is looked
 * up through (compared by address, as the names are made once) */
extern ScriptString016bb0c0 D_598bc00;

/* derived name: the slot of a name a structure declares, 0 when none */
static inline StructureSlot016bb0c0 *findSlot(Structure016bb0c0 *structure,
                                              const ScriptString016bb0c0 *name)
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
// NONMATCHING: the records put back: the base keeps the size before the meta push in 64 bits (sar/imul r64,
// shared with the full test) and pops umax(zext(size) - zext(count), 1) after a 32-bit != test (here the count in
// 32 bits); next the recursive call's answer, `cmp 2; ja` in the base for `cmp 3; jae`
int FUN_00db0520(Object016bb0c0 *self, Structure016bb0c0 *structure, ScriptString016bb0c0 *name,
                 TypeResult016bb0c0 *result) /* derived name */
{
    int status;
    if (StructureSlot016bb0c0 *slot = findSlot(structure, name)) {
        if (result->records.full())
            return 1;
        result->records.push(structure, slot, 0);
        int type = slot->type ? slot->type : -1;
        Structure016bb0c0 *declared = 0;
        if (type == 12)
            declared = structureById(self->state, slot->structure);
        if (result->type != -1 && (result->type != type || result->structure != declared))
            return 1;
        result->type = type;
        result->structure = declared;
        status = 0;
    } else {
        if (structure->open)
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
    Structure016bb0c0 *declared = result->structure;
    u32 count = result->records.size();
    if (result->records.full())
        return 1;
    StructureSlot016bb0c0 *metaSlot = &structure->slots[1];
    result->records.push(structure, metaSlot, 1);
    if (metaSlot->type != 12)
        return 1;
    Structure016bb0c0 *meta = structureById(self->state, metaSlot->structure);
    if (StructureSlot016bb0c0 *slot = findSlot(meta, &D_598bc00)) {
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
    if (meta->open)
        return 1;
    u32 pushed = result->records.size() - count;
    for (u32 i = 0; i < pushed; ++i)
        result->records.pop();
    result->valid = valid;
    result->structure = declared;
    result->type = type;
    return status;
}
