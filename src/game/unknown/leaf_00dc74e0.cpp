/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the nil value a lookup gives when the key is not there
 * (tlg_game_scriptcode.h declares it by its own model) */
extern const HksObject D_1557370;

/* derived names: a structure's value under the global's key of an event
 * (its metamethod's name): the named slot's word, else its table's value
 * under the key (compared by its pointer and its tag), nil without a table
 * or when the key is not there */
/* the base's no-table path (`lea r8, D+8; xor eax, eax; mov rdx, [r8]` 0xdc75be) is the
 * `return D_1557370` with the tag's load folded by the nil object's initializer at the link; the
 * slot's word is addressed after its tag's arithmetic (structureWord writes the tag first) */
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
