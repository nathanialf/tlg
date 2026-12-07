/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the names of the script VM's types from type -2 ("object",
 * "no value", "nil", ... "struct") */
extern const char *const D_16bc020[];

/* derived names: the object a constant of type 12 points to, as this
 * function reads it: its structure at +0x18 */
struct StructureValue00db0840 { /* derived name */
    u8 unknown0[0x18];
    Structure016bb0c0 *structure; /* +0x18 */
};

/* derived names: checks the value assigned to a slot against the slot's
 * declared type (the messages are facts): 2 when nothing is declared or
 * the value's type is not known, 0 for nil or a value of no type, else 1
 * after an error for a value of another type and one for an instance of
 * another structure. The value's type is its kind's (a boolean, a number,
 * a constant's own type with the structure of an instance) or the one the
 * expression carries */
// NONMATCHING: equal in a mini; the layout refuses it (land949): the string literal read at +0x130 is not a string of the base.
int FUN_00db0840(Object016bb0c0 *self, ScriptString016bb0c0 *name, const Expression016bb0c0 *value,
                 TypeResult016bb0c0 *expected) /* derived name */
{
    if (!expected->valid)
        return 2;
    int type;
    Structure016bb0c0 *structure = 0;
    switch (value->kind) {
    case 1:
        type = 0;
        break;
    case 5:
        type = 3;
        break;
    case 2:
    case 3:
        type = 1;
        break;
    case 4: {
        const Constant016bb0c0 &constant = self->functions.top->constants.at(value->info);
        type = constant.type & 0xf;
        if (type == 12)
            structure = static_cast<StructureValue00db0840 *>(constant.object)->structure;
        break;
    }
    default:
        type = value->type;
        structure = value->structure;
        break;
    }
    if (type == 0)
        return 0;
    if (expected->type == -1)
        return 1;
    if (type == -1)
        return 2;
    if (expected->type != type) {
        char message[0x400];
        FUN_00d95b60(message, sizeof(message),
                     "Attempt to assign a value of invalid type to slot '%s' (expected '%s').",
                     name->chars, D_16bc020[expected->type + 2]);
        self->lexer->error(message);
    }
    if (structure != expected->structure) {
        char message[0x400];
        FUN_00d95b60(message, sizeof(message),
                     "Attempt to assign an instance of '%s' to slot '%s' (expected '%s').",
                     structure->name->chars, name->chars, expected->structure->name->chars);
        self->lexer->error(message);
    }
    return 1;
}
