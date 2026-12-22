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
// NONMATCHING: 2405 bytes for 2442 in the mini with leaf_00dd2820.cpp (11 compiles over two rounds; frame 0x5a8,
// self spilled at [rbp-0x5c0], var r14 and ex r15 are the base's). Round 1776S (3 compiles): the local
// case's check is a three-way switch over the type (-1, 12, default) with var->info passed as it is: the
// base's `cmp ebx, -1; je; cmp ebx, 0xc; jne` with the reporter loaded in each arm (0xda6475..0xda6490: a
// switch is not a diamond, so MergedLoadStoreMotion does not hoist that load; the upvalue case's two arms
// ARE a diamond in the base: `mov rdi, [r12 + 0x18]` before `cmp r13d, 0xc` at 0xda62aa: left as if/else).
// Left: self/guard in r13/r12 for r12/r13 from the entry on; and the upvalue case's head: the base tests the
// type -1 on the sign-extended load and 0 in the next block (`cmp r13, -1; je; test r13d, r13d; je` to one
// target, 0xda6285), this build a range test. FOUND (c11, s1776/leaf_00da61c0.cpp.c11, NOT kept): with
// `if (type != -1) { structure = var->structure; if (type != 0) {...} }` (the structure's load between the
// two tests keeps SimplifyCFG from joining them into a switch) the head is the base's instruction for
// instruction with its registers (0xda6281..0xda62aa) through a `mov r12, r13` before it, but the function
// shrinks to 2378 bytes. READ (round 1778S, from s1776/log/m_da61c0_c10/c11.txt, no compile): c11 loses c10's
// second copy of the 0x52 store and its tests (the 0x53 arm joins the 0x52 arm's `mov edx, eax; call` as the
// base's 0xda62e1 -> 0xda6761 does): register-blind it is closer (205 differing lines for c10's 265). Every
// difference left is the allocator's: self and the guard's address in r13/r12 for the base's r12/r13 from
// the entry; the base keeps e spilled at [rbp-0x5c0] across the upvalue case's mismatch report (0xda6850,
// 0xda68f4, reloaded at 0xda694f) where this build holds it in r13 once the type's last use is passed; and
// with self in one register on every path the build merges the 0x14 store tails that the base keeps apart
// (0xda64bd..0xda6501 ends `mov r12, rbx`: self moved to rbx in case 9): the 64 bytes. No source lever known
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
            switch (type) {
            case -1:
                break;
            case 12:
                codeABx(self, 0x53, var->info, structure->id);
                break;
            default:
                codeABx(self, 0x52, var->info, type);
                break;
            }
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
        HksString *name = static_cast<HksString *>(var->keyConstant.value.pointer);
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
