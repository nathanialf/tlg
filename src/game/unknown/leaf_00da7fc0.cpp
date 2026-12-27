/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived name: the declared type of a structure's slot of a name: 0 when
 * the structure declares it, 2 when its instances cannot be indexed with
 * it (leaf_00da88a0.cpp) */
int FUN_00db1200(Object016bb0c0 *self, HksStructurePrototype *structure, void *name,
                 TypeResult016bb0c0 *result);

/* derived name: gives back a register an expression's value or key is in
 * (Lua's freereg) */
static inline void freeRegister(Object016bb0c0 *self, int reg)
{
    if (!(reg & 0x100) && self->functions.top->activeCount <= (u32)reg)
        --self->functions.top->freeRegister;
}

/* derived names: makes a variable a value (Lua's luaK_dischargevars): a
 * local a value in its register (13); an upvalue, a global or an indexed
 * value read by an instruction it is then the result of (12): a global
 * through the function's cache of globals when the flag at +0x34 is clear
 * (the global's slot found in the function's table, else two constants
 * pushed for it and its index set there; opcode 0x4c with A 0x14 and the
 * slot), a structure's slot by its records (0x54 with the one record's
 * word, else 0x55 with their count by threes and a 0x4c for each three and
 * for the last; a name the instances cannot be indexed with reported), any
 * other index by opcode 0x0c and two words after it; a call or varargs
 * made one value (FUN_00da77f0) */
void FUN_00da7fc0(Object016bb0c0 *self, Expression016bb0c0 *e)
{
    switch (e->kind) {
    case 6:
        e->kind = 13;
        break;
    case 7:
        e->info = code(self, SCRIPT_ABC(0x26, 0, e->info, 0));
        e->kind = 12;
        break;
    case 8: {
        u32 index = e->info;
        if (self->unknown34) {
            e->info = codeABx(self, 6, 0, index);
            e->kind = 12;
            break;
        }
        e->info = codeABx(self, self->unknown30 ? 0x5b : 6, 0, index);
        codeABx(self, 0x4c, 0x14, globalSlot(self, index));
        e->kind = 12;
        break;
    }
    case 9:
        freeRegister(self, e->info);
        freeRegister(self, e->aux);
        if ((e->keyConstant.type & 0xf) == 4) {
            HksString *name = static_cast<HksString *>(e->keyConstant.value.pointer);
            TypeResult016bb0c0 result;
            int check = FUN_00db1200(self, e->keyStructure, name, &result);
            if (check == 0) {
                if (result.records.size() == 1) {
                    HksStructSlot *slot = result.records.start->slot;
                    e->info = codeABC(self, 0x54, 0, e->info, slot->index);
                    e->kind = 12;
                    break;
                }
                e->info = codeABC(self, 0x55, 0, e->info, result.records.size() / 3);
                for (u32 i = 0; i / 3 < result.records.size() / 3; i += 3) {
                    u32 last = result.records.start[i + 2].slot->index;
                    HksStructSlot *first = result.records.start[i].slot;
                    code(self, SCRIPT_ABC(0x4c, first ? first->index : 0, 0, last));
                }
                code(self,
                     SCRIPT_ABC(0x4c, result.records.start[result.records.size() - 1].slot->index,
                                0, 0));
                e->kind = 12;
                break;
            }
            if (check == 2) {
                indexError(self, e->keyStructure, name);
                e->kind = 12;
                break;
            }
        }
        e->info = codeABC(self, 0x0c, 0, e->info, e->aux);
        code(self, SCRIPT_ABC(0x4c, 0, 0, 0));
        code(self, SCRIPT_ABC(0x4c, 0, 0, 0));
        e->kind = 12;
        break;
    case 10:
        freeRegister(self, e->aux);
        freeRegister(self, e->info);
        e->info = codeABC(self, 0x0c, 0, e->info, e->aux);
        code(self, SCRIPT_ABC(0x4c, 0, 0, 0));
        code(self, SCRIPT_ABC(0x4c, 0, 0, 0));
        e->kind = 12;
        break;
    case 14:
    case 15:
    case 16:
        FUN_00da77f0(self, e);
        break;
    }
}
