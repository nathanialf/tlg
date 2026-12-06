/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the register a table constructor's keyed item started
 * from, at +0x84 of Constructor016bb0c0 (FOR THE HEADER PASS: the field
 * belongs in the header as Constructor016bb0c0's) */
struct ConstructorRegister00dab140 { /* derived name */
    u8 unknown0[0x84];
    u32 freeRegister; /* +0x84 */
};

/* derived names: closes a keyed item of the table constructor (Lua's
 * recfield after its value): the value as a register or constant; with
 * structures enabled and a structure built, the key checked against it:
 * a declared slot is stored by its word (0x4d nil, 0x4e any value, 0x4f
 * or 0x50 with the declared type or structure coded after), anything else
 * as a table store (Lua's OP_SETTABLE); the registers given back and the
 * value's expression popped */
// NONMATCHING: 132/139 591 = 591 in a mini with leaf_013bdca0.cpp (the pop out of line, as the module keeps it;
// single-unit inlines it): only the table store's block, where the base loads keyRK after `or ebx, eax`
void FUN_00dab140(CodeGen016bb0c0 *self) /* derived name */
{
    Constructor016bb0c0 *cc = self->constructors.top;
    int value = FUN_00daadc0(self, self->functions.top->expressions.top);
    int check = 4;
    if (self->structures && cc->structure) {
        TypeResult016bb0c0 result;
        check = FUN_00daaed0(self, cc->structure, &cc->key, *self->functions.top->expressions.top,
                             &result);
        if (check != 4) {
            --cc->hashItems;
            switch (check) {
            case 0:
                code(self, SCRIPT_ABC(0x4d, cc->table->info, 0, result.records.start->slot->index));
                break;
            case 1:
                code(self,
                     SCRIPT_ABC(0x4e, cc->table->info, result.records.start->slot->index, value));
                break;
            case 2:
                if (result.type == 12) {
                    code(self, SCRIPT_ABC(0x50, cc->table->info, result.records.start->slot->index,
                                          value));
                    code(self, SCRIPT_ABX(0x4c, 0, result.structure->id));
                } else {
                    code(self, SCRIPT_ABC(0x4f, cc->table->info, result.records.start->slot->index,
                                          value));
                    code(self, SCRIPT_ABX(0x4c, 0, result.type));
                }
                break;
            }
        }
    }
    if (check == 3 || check == 4)
        code(self, SCRIPT_ABC(0x14, cc->table->info, cc->keyRK, value));
    self->functions.top->freeRegister =
        reinterpret_cast<ConstructorRegister00dab140 *>(cc)->freeRegister;
    self->functions.top->expressions.pop();
}
