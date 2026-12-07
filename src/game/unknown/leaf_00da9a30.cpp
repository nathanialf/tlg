/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include <new>

/* derived name: a table constructor's record pushed for the table coded at
 * pc, the expression on top (Lua's ConsControl set up in constructor) */
static inline void pushConstructor(Object016bb0c0 *self, int pc)
{
    Constructor016bb0c0 *cc = self->constructors.push();
    Expression016bb0c0 *table = self->functions.top->expressions.top;
    initExpression(&cc->item, 0, 0, -1);
    cc->table = table;
    cc->hashItems = 0;
    cc->listItems = 0;
    cc->toStore = 0;
    cc->key.text.clear();
    cc->pc = pc;
    cc->structure = 0;
}

/* derived names: slot 91 of the vtable at 0x16bb0c0, a table constructor
 * begun (Lua's constructor up to its fields): with structures enabled and
 * a structure referenced last, an instance of it (0x96 then 0x98 with the
 * structure's id) is coded, its record holding the structure, the table of
 * type 12 and the structure taken; else a table (NEWTABLE, 0x34) of type 5;
 * the table, relocatable at its instruction, is put in the next register */
void FUN_00da9a30(Object016bb0c0 *self) /* derived name */
{
    if (self->structures && self->structure) {
        int pc = code(self, 0x96000000);
        code(self, 0x98000000 | (u32)self->structure->id << 8);
        pushConstructor(self, pc);
        self->constructors.top->structure = self->structure;
        new (self->functions.top->expressions.top) Expression016bb0c0(12, pc, 12, self->structure);
        self->structure = 0;
    } else {
        int pc = code(self, 0x68000000);
        pushConstructor(self, pc);
        new (self->functions.top->expressions.top) Expression016bb0c0(12, pc, 5);
    }
    toNextRegister(self, self->functions.top->expressions.top);
}
