/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived name: the declared type of a structure's slot of a name: 0 when
 * the structure declares it, 2 when its instances cannot be indexed with
 * it (leaf_00da88a0.cpp) */
int FUN_00db1200(Object016bb0c0 *self, Structure016bb0c0 *structure, void *name,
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
// NONMATCHING: 379 instructions for 375 single-unit (3 compiles): the cases, the records' loop (the last
// index read before the first record's test) and the cache of globals are the base's; residual: the frame
// (the base keeps the message next to the guard at -0x440 with the key in its slot and the nil constant at
// -0x40, the type result below at -0x5c8; this build puts the type result on top), the one record's 0x54
// word not merged with the upvalue's code() tail, the GETTABLE word built over B's register (this build
// over C's), fs kept in rbx through the cache, and the message's size argument (FUN_00d95b60 in the module)
void FUN_00da7fc0(Object016bb0c0 *self, Expression016bb0c0 *e)
{
    int kind = e->kind;
    switch (kind) {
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
        ScriptFunction016bb0c0 *fs = self->functions.top;
        Constant016bb0c0 key;
        key.type = 2;
        key.integer = index;
        HksObject found = FUN_00d9bf30(static_cast<HksTable *>(fs->unknown10),
                                       reinterpret_cast<const HksObject *>(&key));
        u32 slot;
        if ((found.type & 0xf) == 2) {
            slot = found.value.boolean;
        } else {
            slot = fs->constants.count;
            fs->constants.free->type = 0;
            fs->constants.push();
            Constant016bb0c0 nil;
            nil.type = 0;
            self->functions.top->constants.push(nil);
            Constant016bb0c0 value;
            value.type = 2;
            value.integer = slot;
            FUN_00d9c0e0(static_cast<HksTable *>(fs->unknown10),
                         reinterpret_cast<lua_State *>(self->state),
                         reinterpret_cast<const HksObject *>(&key),
                         reinterpret_cast<const HksObject *>(&value));
        }
        codeABx(self, 0x4c, 0x14, slot);
        e->kind = 12;
        break;
    }
    case 9:
    case 10:
        if (kind == 10) {
            freeRegister(self, e->aux);
            freeRegister(self, e->info);
        } else {
            freeRegister(self, e->info);
            freeRegister(self, e->aux);
        }
        if (kind == 9 && (e->keyConstant.type & 0xf) == 4) {
            ScriptString016bb0c0 *name = static_cast<ScriptString016bb0c0 *>(e->keyConstant.object);
            TypeResult016bb0c0 result;
            int check = FUN_00db1200(self, e->keyStructure, name, &result);
            if (check == 0) {
                if (result.records.size() == 1) {
                    StructureSlot016bb0c0 *slot = result.records.start->slot;
                    e->info = code(self, SCRIPT_ABC(0x54, 0, e->info, slot->index));
                } else {
                    e->info = code(self, (0x55u << 25) | (((u32)e->info << 17) & 0x1fe0000) |
                                             ((result.records.size() / 3 << 8) & 0x1ff00));
                    for (u32 i = 0; i / 3 < result.records.size() / 3; i += 3) {
                        u32 last = result.records.start[i + 2].slot->index;
                        StructureSlot016bb0c0 *first = result.records.start[i].slot;
                        code(self, SCRIPT_ABC(0x4c, first ? first->index : 0, 0, last));
                    }
                    code(self,
                         SCRIPT_ABC(0x4c,
                                    result.records.start[result.records.size() - 1].slot->index, 0,
                                    0));
                }
                e->kind = 12;
                break;
            }
            if (check == 2) {
                char message[0x400];
                FUN_00d95b60(message, sizeof(message), "Cannot index instances of '%s' with '%s'",
                             e->keyStructure->name->chars, name->chars);
                self->lexer->error(message);
                e->kind = 12;
                break;
            }
        }
        e->info = code(self, SCRIPT_ABC(0x0c, 0, e->info, e->aux));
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
