/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: closes a keyed item of the table constructor (Lua's
 * recfield after its value): the value as a register or constant; with
 * structures enabled and a structure built, the key checked against it:
 * a declared slot is stored by its word (0x4d nil, 0x4e any value, 0x4f
 * or 0x50 with the declared type or structure coded after), anything else
 * as a table store (Lua's OP_SETTABLE); the registers given back and the
 * value's expression popped */
// NONMATCHING: 132/139, 591 = 591 in a mini with leaf_013bdca0.cpp and leaf_00da56c0.cpp (a second caller of
// the pop, so the link keeps it a call as the module does; single-unit inlines it): only the table store's
// block (0xdab305): the same eleven instructions in another order: the base shifts the value, loads A's
// byte, then loads keyRK and makes `or ebx, eax` before keyRK's shift (the schedule picks keyRK's shift and
// mask before the first `or`, as at the 0x4e site 0xdab21b, which is equal); this build loads keyRK first
// and makes the two `or`s last. Round 1776S (1 compile): codeABC(...) for code(self, SCRIPT_ABC(...)) at
// this site gives the same code (the IR there: table, info, keyRK loads, then the masks in the macro's
// order a, b, c). Lead: the scheduler's tie between the first `or` and keyRK's mask (ScheduleDAGRRList's
// BURRSort) at this site against the 0x4e site: what differs there in the IR is the B operand (an i32 load
// with a mask here, a byte load there)
void FUN_00dab140(Object016bb0c0 *self) /* derived name */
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
    self->functions.top->freeRegister = cc->freeRegister;
    self->functions.top->expressions.pop();
}
