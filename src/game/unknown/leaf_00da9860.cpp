/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the names of the script VM's types from type -2, the last
 * entry null; generated from the base by tools/gen_data_inc.py,
 * docs/DECISIONS.md D18. Defined here: the unit of the lowest function that
 * reads it */
extern const char *const D_16bc020[16];
const char *const D_16bc020[16] = {
#include "gen/D_16bc020.inc"
};

/* the pop kept as a function of its own (leaf_013bde50.cpp) */
extern template void ChunkStack<Slot016bb0c0, 4>::pop();

/* derived names: checks a value assigned to a typed local against the
 * local's declared type (the message is a fact): the type popped from the
 * second stack of the pending record on top when the record is active; a
 * value of no known type is checked when the code runs (opcode 0x53 with
 * the structure's id for a structure, else 0x52 with the type, A the
 * value's register), a value of another type (or of another structure) is
 * an error */
void FUN_00da9860(Object016bb0c0 *self, Expression016bb0c0 *e) /* derived name */
{
    Pending016bb0c0 *pending = self->functions.top->pending.top;
    if (!pending->unknowna8)
        return;
    Slot016bb0c0 *slot = pending->second.top;
    pending->second.pop();
    int type = slot->type;
    if (type == -1 || type == 0)
        return;
    HksStructurePrototype *structure = slot->structure;
    if (e->type != -1) {
        if (e->type == 0)
            return;
        if (e->type == type && (type != 12 || e->structure == structure))
            return;
        char message[0x400];
        FUN_00d95b60(message, sizeof(message),
                     "Attempting to set local variable of type '%s%s' to type '%s%s'",
                     type == 12 ? "struct " : D_16bc020[type + 2],
                     type == 12 ? structure->name->data : "",
                     e->type == 12 ? "struct " : D_16bc020[e->type + 2],
                     e->type == 12 ? e->structure->name->data : "");
        self->lexer->error(message);
    } else {
        if (type == 12)
            codeABx(self, 0x53, e->info, structure->id);
        else
            codeABx(self, 0x52, e->info, type);
    }
}
