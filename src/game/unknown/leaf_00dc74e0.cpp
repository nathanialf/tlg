/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the nil value a lookup gives when the key is not there
 * (tlg_game_scriptcode.h declares it by its own model) */
extern const HksObject D_1557370;

/* derived names: a structure's value under the global's key of an event
 * (its metamethod's name): the named slot's word, else its table's value
 * under the key (compared by its pointer and its tag), nil without a table
 * or when the key is not there */
// NONMATCHING: 38/68, 256 bytes for 252 single-unit (round 2116C: the rowed FUN_00db8210's
// structureGetKey form, getKey by value, the nil object without a table). The base's no-table path
// (`lea r8, D+8; xor eax, eax; mov rdx, [r8]` 0xdc75be) is this `return D_1557370` with the tag's
// load folded by the nil object's initializer, known only at the link (the base reads D_1557370
// nowhere but through address phis; its 16 bytes are zero): with D_1557370 defined in a unit that
// does not read it, 42/68 at 252 bytes (left: the prototype's register, rdx in the base, and the
// event's index sign-extended before the prototype's load, 0xdc74e0). Round 2120C (greedy's log on
// the mini's IR): every rcx/rdx swap follows from the slot word's address range (the word phi, r8)
// outranking the key's word in size: formed before the tag's arithmetic in structureWord's slot
// block; the IR with that address formed after the tag's and-15 gives the base's function exactly.
// Lead: structureWord (tlg_hks.h) writing the tag before the word
HksObject FUN_00dc74e0(HksGlobal *global, const HksStruct *structure, int event) /* derived name */
{
    const HksObject key = global->unknown208[event];
    HksObject value;
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        if (type->slots[i].name == key.value.pointer) {
            structureWord(structure, type->slots[i].index, value);
            return value;
        }
    }
    if (const HksTable *table = structure->table)
        return getKey(table, key);
    return D_1557370;
}
