/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the nil value a lookup gives when the key is not there
 * (tlg_game_scriptcode.h declares it by its own model) */
extern const HksObject D_1557370;

/* derived names: a structure's value under the global's key of an event
 * (its metamethod's name): the named slot's word, else its table's value
 * under the key (compared by its pointer and its tag), nil without a table
 * or when the key is not there */
// NONMATCHING: 17/68 (226 bytes for 252): the base returns the value word through one pointer phi over every
// path (the slot's word, the node's, the nil value's, undefined for no table, with the type 0 there) and
// the type through a second one for the node and the nil value (FoldPHIArgLoadIntoPHI over one return
// block); the build returns each path apart. The tag compare is the base's `and ecx, 0xf` (the two
// key compares joined by `&`, as FUN_00db9f20)
HksObject FUN_00dc74e0(HksGlobal *global, const HksStruct *structure, int event) /* derived name */
{
    const HksObject key = global->unknown208[event];
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        if (type->slots[i].name == key.value.pointer) {
            HksObject value;
            structureWord(structure, type->slots[i].index, value);
            return value;
        }
    }
    const HksTable *table = structure->table;
    if (!table) {
        HksObject nil;
        nil.type = 0;
        return nil;
    }
    if (const HksNode *nodes = table->nodes) {
        const u64 pointer = reinterpret_cast<u64>(key.value.pointer);
        const HksNode *node = &nodes[table->mask & (pointer ^ (pointer >> 5) ^ (pointer >> 8))];
        do {
            if ((node->key.value.pointer == key.value.pointer) &
                ((node->key.type & 0xf) == (key.type & 0xf)))
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}
