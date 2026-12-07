/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: the declared type of a structure's slot of a name: 0 when
 * the structure declares it, 2 when its instances cannot be indexed with
 * it (leaf_00da88a0.cpp) */
int FUN_00db1200(Object016bb0c0 *self, Structure016bb0c0 *structure, void *name,
                 TypeResult016bb0c0 *result);

/* derived name: reports a name the instances of a structure cannot be
 * indexed with */
static inline void indexError(Object016bb0c0 *self, Structure016bb0c0 *structure,
                              ScriptString016bb0c0 *name)
{
    char message[0x400];
    FUN_00d95b60(message, sizeof(message), "Cannot index instances of '%s' with '%s'",
                 structure->name->chars, name->chars);
    self->lexer->error(message);
}

/* derived name: codes the method of a name on an object declared a
 * structure, in the register func: by the records of the slot the name
 * declares (0x56 with one record's word, else 0x57 with their count by
 * threes and a 0x4c for each three and for the last); returns whether
 * it is done with (coded, or an error reported) */
static inline bool codeStructureSelf(Object016bb0c0 *self, Expression016bb0c0 *e, u32 func,
                                     ScriptString016bb0c0 *name)
{
    TypeResult016bb0c0 result;
    int check = FUN_00db1200(self, e->structure, name, &result);
    if (check == 0) {
        if (result.records.size() == 1) {
            StructureSlot016bb0c0 *slot = result.records.start->slot;
            code(self, SCRIPT_ABC(0x56, func, e->info, slot->index));
        } else {
            code(self, (0x57u << 25) | (func & 0xff) | (((u32)e->info << 17) & 0x1fe0000) |
                           ((result.records.size() / 3 << 8) & 0x1ff00));
            for (u32 i = 0; i / 3 < result.records.size() / 3; i += 3) {
                u32 last = result.records.start[i + 2].slot->index;
                StructureSlot016bb0c0 *first = result.records.start[i].slot;
                code(self, SCRIPT_ABC(0x4c, first ? first->index : 0, 0, last));
            }
            code(self, SCRIPT_ABC(0x4c, result.records.start[result.records.size() - 1].slot->index,
                                  0, 0));
        }
        return true;
    }
    if (check == 2) {
        indexError(self, e->structure, name);
        return true;
    }
    return false;
}

/* derived names: slot 122 of the vtable at 0x16bb0c0, a method's name after
 * its object (Lua's luaK_self): the object in a register, two registers
 * taken for the function and the object, the name a string constant; an
 * object declared a structure and a string name are coded by the slot's
 * records, else SELF (8);
 * the expression is then the function's register */
// NONMATCHING: 257/278, 1206/1206 bytes in a mini with leaf_00daf320.cpp, leaf_00d95b60.cpp (stringConstant
// inlined there): the one-record arm's slot read first stops the hoist of e->info << 17 above the records'
// count test; residual: registers only (SELF's word: e->info in ecx and func's byte in eax here, swapped in
// the base; the 0x57 arm's count / 3 widened in place here, through eax in the base)
void FUN_00da8a80(Object016bb0c0 *self, ScriptString016bb0c0 *name) /* derived name */
{
    Expression016bb0c0 key;
    initExpression(&key, 4, stringConstant(self, name), 4);
    Expression016bb0c0 *e = self->functions.top->expressions.top;
    FUN_00da8700(self, e);
    freeExpression(self, e);
    u32 func = reserveRegisters(self, 2);
    u32 rk = FUN_00daadc0(self, &key);
    bool coded = false;
    if (rk >= 0x100 && e->type == 12 &&
        (self->functions.top->constants.at(rk & ~0x100).type & 0xf) == 4) {
        ScriptString016bb0c0 *string = static_cast<ScriptString016bb0c0 *>(
            self->functions.top->constants.at(rk & ~0x100).object);
        coded = codeStructureSelf(self, e, func, string);
    }
    if (!coded)
        code(self, SCRIPT_ABC(8, func, e->info, rk));
    freeExpression(self, &key);
    e->info = func;
    e->kind = 13;
}
