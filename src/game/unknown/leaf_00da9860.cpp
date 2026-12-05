/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the names of the script VM's types from type -2 */
extern const char *const D_16bc020[];

void FUN_013bde50(void *field); /* derived name: pops a stack of declared types */

/* derived names: checks a value assigned to a typed local against the
 * local's declared type (the message is a fact): the type popped from the
 * second stack of the pending record on top when the record is active; a
 * value of no known type is checked when the code runs (opcode 0x53 with
 * the structure's id for a structure, else 0x52 with the type, A the
 * value's register), a value of another type (or of another structure) is
 * an error */
// NONMATCHING: the value's type tests: this build folds `== -1` and `== 0` into a switch whose lowering
// tests 0 first (and swaps r12/r13); the base tests -1 first on the sign-extended type, then 0
void FUN_00da9860(CodeGen016bb0c0 *self, Expression016bb0c0 *e) /* derived name */
{
    Pending016bb0c0 *pending = self->functions.top->pending.top;
    if (!pending->unknowna8)
        return;
    Slot016bb0c0 *slot = pending->second.top;
    FUN_013bde50(&pending->second);
    int type = slot->type;
    if (type == -1 || type == 0)
        return;
    Structure016bb0c0 *structure = slot->structure;
    if (e->type == -1) {
        if (type == 12)
            codeABx(self, 0x53, e->info, structure->id);
        else
            codeABx(self, 0x52, e->info, type);
        return;
    }
    if (e->type == 0)
        return;
    if (e->type == type && (type != 12 || e->structure == structure))
        return;
    char message[0x400];
    FUN_00d95b60(
        message, sizeof(message), "Attempting to set local variable of type '%s%s' to type '%s%s'",
        type == 12 ? "struct " : D_16bc020[type + 2], type == 12 ? structure->name->chars : "",
        e->type == 12 ? "struct " : D_16bc020[e->type + 2],
        e->type == 12 ? e->structure->name->chars : "");
    self->lexer->error(message);
}
