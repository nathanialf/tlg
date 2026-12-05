/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the nil value a lookup gives when the key is not there
 * (tlg_game_scriptcode.h declares it by its own model) */
extern const HksObject D_1557370;

/* derived names: a structure's value under the global's key of an event
 * (its metamethod's name): the named slot's word, else its table's value
 * under the key (compared by its pointer and its tag), nil without a table
 * or when the key is not there */
// NONMATCHING: the base returns the value word through one pointer phi over every path (the slot's
// word, the node's, the nil value's, and the nil value's again for no table, with the type 0
// there) and the type through a second one (lea D_1557378 before lea D_1557370: the D_1557370
// class of FUN_00d96dd0); the build loads each path's words apart
HksObject FUN_00dc74e0(HksGlobal *global, const HksStruct *structure, int event) /* derived name */
{
    const HksObject key = global->unknown208[event];
    const HksStructType *type = structure->type;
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
    const HksObject *found = &D_1557370;
    if (HksNode *nodes = table->nodes) {
        const u64 pointer = reinterpret_cast<u64>(key.value.pointer);
        HksNode *node = &nodes[table->mask & (pointer ^ (pointer >> 5) ^ (pointer >> 8))];
        do {
            if (node->key.value.pointer == key.value.pointer &&
                (node->key.type & 0xf) == (key.type & 0xf)) {
                found = &node->value;
                break;
            }
            node = reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
        } while (node);
    }
    return *found;
}
