/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the names of the script VM's types from type -2 ("object",
 * "no value", "nil", ... "struct") */
extern const char *const D_16bc020[];

/* the messages reported (docs/LEGAL.md) */
extern const char D_15ba5c8[63];
extern const char D_15ba607[61];

/* derived names: the declared type of a slot found through a structure's
 * meta structures, the path to it recorded (leaf_00db0520.cpp), and the
 * check of a value against it (leaf_00db0840.cpp) */
int FUN_00db0520(Object016bb0c0 *self, HksStructurePrototype *structure, HksString *name,
                 TypeResult016bb0c0 *result);
int FUN_00db0840(Object016bb0c0 *self, HksString *name, const Expression016bb0c0 *value,
                 TypeResult016bb0c0 *expected);

/* derived name: reports a value of one declared type stored into a variable
 * of another (the message is a fact) */
static inline void reportMismatch(Object016bb0c0 *self, int type, HksStructurePrototype *structure,
                                  const Expression016bb0c0 *value)
{
    char message[0x400];
    const char *kind;
    const char *name;
    if (type == 12) {
        kind = "struct ";
        name = structure->name->data;
    } else {
        kind = D_16bc020[type + 2];
        name = "";
    }
    const char *valueKind;
    const char *valueName;
    if (value->type == 12) {
        valueKind = "struct ";
        valueName = value->structure->name->data;
    } else {
        valueKind = D_16bc020[value->type + 2];
        valueName = "";
    }
    FUN_00d95b60(message, sizeof(message), D_15ba5c8, kind, name, valueKind, valueName);
    self->lexer->error(message);
}

/* derived names: stores an expression into a variable (Lua's
 * luaK_storevar): a local takes it in its register, an upvalue, a global
 * and an indexed value are stored from a register (or a constant, for an
 * index). A local or upvalue of a declared type gets a check coded after it
 * (0x52 with the type, 0x53 with the structure's id) when the value's type
 * is not known, and an error when it is known and differs. A structure's
 * slot (kind 9) named by a string is resolved in the structure
 * (FUN_00db0520) and the value checked against its declared type
 * (FUN_00db0840): a slot of the structure itself is stored by its word
 * (0x4d nil, 0x4e any value, 0x4f or 0x50 with the declared type or
 * structure coded after), one reached through meta structures by 0x51 with
 * the path coded after it, anything else as a table store */
// NONMATCHING: 2398 bytes for 2442 in the mini with leaf_00dd2820.cpp (8 compiles; frame 0x5a8, self spilled at
// [rbp-0x5c0] in the slot case, var r14, ex r15, the path loop and every block of the slot case as the base's).
// Left, in the function's order: (1) self and the stack guard's address are r13 and r12 here, r12 and r13 in
// the base; (2) the local case: the base loads the slot's word at +0x10 into ecx and tests it (0xda6458; here
// `cmp dword [rcx+0x10], 0`) and makes the low byte of the register after the line's call (`movzx ecx, r14b`,
// 0xda64a4: the register kept in r14d), where the `& 0xff` written at the two calls here is made before it:
// the next compile passes var->info as it is; (3) the upvalue case: the base tests the type against -1 and
// against 0 in two branches to the store (0xda6285, 0xda628f) and spills e ([rbp-0x5c0], rbx free for the
// line's vtable); here the two are one range test (`lea eax, [r12+1]; cmp eax, 2`) and e is in ebx. Written
// as `if (type != -1) { if (type != 0) {...} store; } else store;` the two tests are the base's but the
// store is made twice (2436 bytes: log/mdis_da61c0_c7.txt); the base has one store block
void FUN_00da61c0(Object016bb0c0 *self, Expression016bb0c0 *var,
                  Expression016bb0c0 *ex) /* derived name */
{
    switch (var->kind) {
    case 6: {
        freeExpression(self, ex);
        FUN_00db01b0(self, ex, var->info);
        const Slot016bb0c0 &slot = self->functions.top->parameterTypes.at(var->info);
        int type = slot.type;
        if (type == 0 || slot.unknown10 == 0)
            return;
        HksStructurePrototype *structure = slot.structure;
        int valueType = ex->type;
        if (valueType != -1) {
            if (valueType == 0)
                return;
            if (valueType != type || (type == 12 && ex->structure != structure))
                reportMismatch(self, type, structure, ex);
        } else {
            if (type == -1)
                return;
            if (type == 12)
                codeABx(self, 0x53, var->info & 0xff, structure->id);
            else
                codeABx(self, 0x52, var->info & 0xff, type);
        }
        return;
    }
    case 7: {
        int e = FUN_00da8700(self, ex);
        int type = var->type;
        if (type != -1 && type != 0) {
            HksStructurePrototype *structure = var->structure;
            int valueType = ex->type;
            if (valueType != -1) {
                if (valueType != 0 &&
                    (valueType != type || (type == 12 && ex->structure != structure)))
                    reportMismatch(self, type, structure, ex);
            } else {
                if (type == 12)
                    codeABx(self, 0x53, e, structure->id);
                else
                    codeABx(self, 0x52, e, type);
            }
        }
        code(self, SCRIPT_ABC(0x27, e, var->info & 0xff, 0));
        break;
    }
    case 8: {
        int e = FUN_00da8700(self, ex);
        codeABx(self, 0x1b, e, var->info);
        break;
    }
    case 9: {
        int e = FUN_00daadc0(self, ex);
        if ((var->keyConstant.type & 0xf) != 4) {
            code(self, SCRIPT_ABC(0x14, var->info, var->aux, e));
            break;
        }
        HksString *name = static_cast<HksString *>(var->keyConstant.object);
        TypeResult016bb0c0 result;
        int found = FUN_00db0520(self, var->keyStructure, name, &result);
        if (found == 0) {
            switch (FUN_00db0840(self, name, ex, &result)) {
            case 0:
                if (result.records.size() == 1) {
                    code(self, SCRIPT_ABC(0x4d, var->info, 0, result.records.start->slot->index));
                    goto stored;
                }
                break;
            case 1:
                if (result.records.size() == 1) {
                    code(self, SCRIPT_ABC(0x4e, var->info, result.records.start->slot->index, e));
                    goto stored;
                }
                break;
            case 2:
                if (result.records.size() == 1) {
                    if (result.type == 12) {
                        code(self,
                             SCRIPT_ABC(0x50, var->info, result.records.start->slot->index, e));
                        codeABx(self, 0x4c, 0, result.structure->id);
                    } else {
                        code(self,
                             SCRIPT_ABC(0x4f, var->info, result.records.start->slot->index, e));
                        codeABx(self, 0x4c, 0, result.type);
                    }
                    goto stored;
                }
                break;
            case 3:
                code(self, SCRIPT_ABC(0x14, var->info, var->aux, e));
                goto stored;
            }
            code(self, SCRIPT_ABC(0x51, var->info,
                                  ((result.records.size() / 3) |
                                   (result.type == -1 ? 0 : result.type << 4)) &
                                      0xff,
                                  e));
            if (result.type == 12)
                codeABx(self, 0x4c, 0, result.structure->id);
            u32 i;
            for (i = 0; i / 3 < result.records.size() / 3; i += 3) {
                HksStructSlot *meta = result.records.start[i + 2].slot;
                HksStructSlot *slot = result.records.start[i].slot;
                u32 metaIndex = meta->index;
                u32 index = slot ? slot->index : 0;
                codeABx(self, 0x4c, index, metaIndex);
            }
            code(self,
                 SCRIPT_ABX(0x4c, result.records.start[result.records.size() - 1].slot->index, 0));
        } else if (found == 1) {
            code(self, SCRIPT_ABC(0x14, var->info, var->aux, e));
        } else {
            char message[0x400];
            FUN_00d95b60(message, sizeof(message), D_15ba607, name->data,
                         var->keyStructure->name->data);
            self->lexer->error(message);
        }
        break;
    }
    case 10: {
        int e = FUN_00daadc0(self, ex);
        code(self, SCRIPT_ABC(0x14, var->info, var->aux, e));
        break;
    }
    }
stored:
    freeExpression(self, ex);
}
