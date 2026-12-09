/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the name a meta structure's parent slot is looked up under
 * (only FUN_00db1200 reaches it: its address, `lea` at 0xdb13ce) */
static HksString D_598bbc8;

/* derived names: the declared type of a structure's slot of a name, put in
 * the result with a record of the slot: 0 when the structure declares it.
 * Otherwise 1 (no type) for a structure that allows a backing table, 2 for
 * one that is not a meta structure; a meta structure gets a record of
 * itself and answers 2 unless its parent does. A meta structure's parent is
 * the structure of its second slot's parent slot: the name is looked up
 * there, and when the parent does not declare it either (2) the records and
 * the type are put back as they were. 1 also when the records are full or
 * a slot on the way is not a structure. */
// NONMATCHING: 217/222 single-unit, 891 bytes for 892 (round 1626E). The records' pops are a counted
// loop over the size now less the saved size, the saved size a size_t holding the u32 size() (the base's
// zero-extended `sub; je` then umax(n, 1): a rotated `i < n` loop; 151 -> 200). The still-valid flag is
// branch-free with the type's comparison and the old flag in a bool local first, the structure's
// comparison joined to it (SimplifyCFG's FoldTwoEntryPHINode refuses an i1 phi whose condition is
// already an `and`, SimplifyCFG.cpp:1849; the operand computed first ranks lowest, cookbook 36944: the
// base's ((type, valid), structure); 200 -> 217). Left: the recursion's result tested 0, 2, 1: the
// base sends the last test's other edge (not 1) to the shared `mov eax, r15d` block of every return of
// `found` (0xdb1450) and the 1 straight to the return; here that edge carries `found` straight to the
// return (the copy before `cmp ecx, 1`) and the 1 has a block. Writing the pops under `if (parent == 2)`
// with one `return found` after them gives the same bytes (one IR).
// Round 1635E: the 1 folded into found before one `return found` (`if (parent == 2) {pops} else if
// (parent == 1) found = 1;`) tests 0, 1, 2 and joins through `mov r15d, 1`: 888 bytes, 171/221, taken back.
int FUN_00db1200(Object016bb0c0 *self, HksStructurePrototype *structure, void *name,
                 TypeResult016bb0c0 &result)
{
    int found = 2;
    HksStructSlot *slot = 0;
    for (size_t i = 0; i < structure->slotCount; ++i) {
        if (structure->slots[i].name == name) {
            slot = &structure->slots[i];
            break;
        }
    }
    if (slot) {
        if (result.records.full()) {
            result.type = -1;
            return 1;
        }
        result.records.push(structure, slot, 0);
        const int type = slot->type ? slot->type : -1;
        HksStructurePrototype *typeStructure =
            type == 12 ? structureById(self->state, slot->structure) : 0;
        if (result.type != -1) {
            const bool same = result.type == type && result.valid;
            result.valid = same && result.structure == typeStructure;
        }
        result.type = type;
        result.structure = typeStructure;
        found = 0;
    } else {
        if (structure->allowsBackingTable) {
            result.type = -1;
            return 1;
        }
        if (!structure->meta) {
            result.type = -1;
            return 2;
        }
        result.records.push(structure, 0, 0);
    }
    if (!structure->meta)
        return found;

    const int valid = result.valid;
    const int type = result.type;
    HksStructurePrototype *typeStructure = result.structure;
    const size_t size = result.records.size();
    if (result.records.full()) {
        result.type = -1;
        return 1;
    }
    HksStructSlot *metaSlot = &structure->slots[1];
    result.records.push(structure, metaSlot, 1);
    if (metaSlot->type != 12) {
        result.type = -1;
        return 1;
    }
    HksStructurePrototype *meta = structureById(self->state, metaSlot->structure);
    for (size_t i = 0; i < meta->slotCount; ++i) {
        HksStructSlot *parentSlot = &meta->slots[i];
        if (parentSlot->name != &D_598bbc8)
            continue;
        if (result.records.full()) {
            result.type = -1;
            return 1;
        }
        result.records.push(meta, parentSlot, 1);
        if (parentSlot->type != 12) {
            result.type = -1;
            return 1;
        }
        const int parent =
            FUN_00db1200(self, structureById(self->state, parentSlot->structure), name, result);
        if (parent == 0)
            return 0;
        if (parent == 1)
            return 1;
        if (parent != 2)
            return found;
        for (size_t i = 0, n = result.records.size() - size; i < n; ++i)
            result.records.pop();
        result.valid = valid;
        result.structure = typeStructure;
        result.type = type;
        return found;
    }
    if (meta->allowsBackingTable) {
        result.type = -1;
        return 1;
    }
    for (size_t i = 0, n = result.records.size() - size; i < n; ++i)
        result.records.pop();
    result.valid = valid;
    result.structure = typeStructure;
    result.type = type;
    return found;
}
