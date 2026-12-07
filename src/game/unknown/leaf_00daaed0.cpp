/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* the messages reported (more than three of the game's strings: docs/LEGAL.md) */
extern const char D_15ba759[83];
extern const char D_15ba83d[64];
extern const char D_15ba87d[20];
extern const char D_15ba891[87];

int FUN_00db0840(Object016bb0c0 *self, HksString *name, const Expression016bb0c0 *value,
                 TypeResult016bb0c0 *expected); /* derived name */

/* derived names: checks a key of a table constructor against the structure
 * the table is an instance of: 4 when there is no structure to check (none,
 * structures disabled, or an open structure the key is not declared in), 3
 * after an error for a key that cannot name a slot; for a string constant
 * the structure declares, the slot's declared type and a record of it go in
 * the result, and the value is checked against it (FUN_00db0840) */
int FUN_00daaed0(Object016bb0c0 *self, HksStructurePrototype *structure, Expression016bb0c0 *key,
                 const Expression016bb0c0 &value, TypeResult016bb0c0 *result) /* derived name */
{
    int structures = self->structures;
    if (!structure || !structures)
        return 4;
    switch (key->kind) {
    case 1:
        self->lexer->error(D_15ba87d);
        return 3;
    case 2:
    case 3:
    case 5: {
        if (structure->allowsBackingTable)
            return 4;
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), D_15ba759, structure->name->data);
        self->lexer->error(message);
        return 3;
    }
    case 4: {
        const Constant016bb0c0 &constant = self->functions.top->constants.at(key->info);
        if ((constant.type & 0xf) != 4)
            break;
        HksString *name = static_cast<HksString *>(constant.object);
        for (u64 i = 0; i < structure->slotCount; ++i) {
            HksStructSlot *slot = &structure->slots[i];
            if (slot->name == name) {
                result->valid = 1;
                int type = slot->type ? slot->type : -1;
                result->type = type;
                if (type == 12)
                    result->structure = structureById(self->state, slot->structure);
                result->records.push(structure, slot, 1);
                return FUN_00db0840(self, name, &value, result);
            }
        }
        if (structure->allowsBackingTable)
            return 4;
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), D_15ba83d, name->data, structure->name->data);
        self->lexer->error(message);
        return 3;
    }
    case 12:
    case 13:
        if (key->type == -1 || key->type == 4)
            return 3;
        break;
    default:
        return 3;
    }
    if (structure->allowsBackingTable)
        return 4;
    char message[0x400];
    FUN_00d95b60(message, sizeof(message), D_15ba891, structure->name->data);
    self->lexer->error(message);
    return 3;
}
