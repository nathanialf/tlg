/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: whether the call at a depth runs a script function (tag 9) */
inline bool isScriptCall(lua_State *s, int level)
{
    return ((*frameBaseSlot(s, level))[-1].type & 0xf) == 9;
}

/* derived name: the next instruction of the call at a depth: null unless
 * it runs a script function, the instruction before it for a call below
 * the running one (unless that is the function's first) */
inline const u32 *callPc(lua_State *s, int level)
{
    if (!isScriptCall(s, level))
        return 0;
    if (s->unknown40 == level)
        return s->unknown38;
    if (level == callDepth(s))
        return s->pc;
    const HksCallInfo *next = &s->callInfos[level + 1];
    const u32 *pc = next->savedPc;
    if (pc && pc != static_cast<HksClosure *>(next->base[-1].value.pointer)->proto->code)
        --pc;
    return pc;
}

/* derived name: Lua's luaF_getlocalname: the name of the n-th local
 * variable live at an instruction */
inline const char *localName(const HksProto *proto, int n, int pcIndex)
{
    const HksDebugInfo *debugInfo = proto->debugInfo;
    if (!debugInfo)
        return 0;
    const int count = debugInfo->localVariableCount;
    if (count < n)
        return 0;
    for (int i = 0; i < count && n > 0; ++i) {
        const HksLocalVariable *variable = &debugInfo->localVariables[i];
        if (variable->startPc <= pcIndex && variable->endPc >= pcIndex)
            --n;
        if (n == 0)
            return variable->name->data;
    }
    return 0;
}

/* derived name: Lua's findlocal: the name of the n-th local variable of the
 * call ar describes, "(*temporary)" for a slot of its frame with no
 * variable's name, else null */
// NONMATCHING: the base tests the call level's sign (64-bit, after its load) before n; the build tests n
// first, and holds one more callee-saved register
const char *FUN_00ddb700(lua_State *s, const lua_Debug *ar, int n)
{
    if (ar->unknown244)
        return 0;
    const int level = ar->i_ci;
    if (level < 0)
        return 0;
    if (n <= 0)
        return 0;
    if (level > callDepth(s))
        return 0;
    if (isScriptCall(s, level)) {
        const HksProto *proto =
            static_cast<HksClosure *>((*frameBaseSlot(s, level))[-1].value.pointer)->proto;
        const u32 *pc = callPc(s, level);
        if (pc) {
            const char *name = localName(proto, n, pc - proto->code);
            if (name)
                return name;
        }
    }
    HksObject *limit;
    if (level == callDepth(s))
        limit = s->top;
    else
        limit = (level + 1 == callDepth(s) ? s->base : s->callInfos[level + 2].base) -
                s->callInfos[level].unknown12 - 1;
    return *frameBaseSlot(s, level) + (n - 1) < limit ? "(*temporary)" : 0;
}

extern const char D_15251ec[1];  /* "" */
extern const char D_15bd4b0[6];  /* "local" */
extern const char D_15b8d68[12]; /* "(*stripped)" */
extern const char D_15bea63[11]; /* "metamethod" */
extern const char D_15c0be0[8];  /* "__index" */
extern const char D_15c0c02[11]; /* "__newindex" */
extern const char D_15c07f5[5];  /* "__eq" */
extern const char D_15c0f2a[6];  /* "__add" */
extern const char D_15c0f30[6];  /* "__sub" */
extern const char D_15c0f36[6];  /* "__mul" */
extern const char D_15c0f3c[6];  /* "__div" */
extern const char D_15bea6e[6];  /* "__mod" */
extern const char D_15bea74[6];  /* "__pow" */
extern const char D_15bea7a[6];  /* "__unm" */
extern const char D_15bea87[6];  /* "field" */
extern const char D_15b97c6[2];  /* "?" */
extern const char D_15bea80[7];  /* "global" */
extern const char D_15bce84[8];  /* "upvalue" */
extern const char D_15bce7d[7];  /* "method" */

/* derived name: a string constant's text, "?" for any other constant */
inline const char *constantName(const HksProto *proto, u32 index)
{
    const HksObject *k = &proto->constants[index];
    return (k->type & 0xf) == 4 ? static_cast<const HksString *>(k->value.pointer)->data
                                : D_15b97c6;
}

/* derived names: Lua's getobjname: the instructions before pc walked back
 * for the one that set a register (a MOVE from a register at or past the
 * frame's locals followed to that register): a local variable's name, a
 * global's, a field's or a method's constant key, an upvalue's name; a
 * call or the end of the code ends the walk with none */
inline void objectName(lua_Debug *ar, const HksProto *proto, const u32 *pc, u32 reg)
{
    const u32 *code = proto->code;
    for (;;) {
        --pc;
        if (pc < code || pc >= code + proto->codeSize)
            return;
        const u32 i = *pc;
        const u32 op = i >> 25;
        if (op == 76 || (i & 0xff) != reg)
            continue;
        switch (op) {
        case 7: {
            const u32 b = i >> 17 & 0xff;
            if (b >= proto->unknown12) {
                reg = b;
                continue;
            }
            ar->namewhat = D_15bd4b0;
            const HksDebugInfo *debugInfo = proto->debugInfo;
            if (debugInfo && debugInfo->localVariableCount)
                ar->name = localName(proto, b + 1, pc + 1 - code);
            else
                ar->name = D_15b8d68;
            return;
        }
        case 6:
        case 91: {
            const u32 bx = i >> 8 & 0x1ffff;
            if ((proto->constants[bx].type & 0xf) == 4) {
                ar->namewhat = D_15bea80;
                ar->name = static_cast<const HksString *>(proto->constants[bx].value.pointer)->data;
            }
            return;
        }
        case 0:
        case 73:
            ar->namewhat = D_15bea87;
            ar->name = constantName(proto, i >> 8 & 0xff);
            return;
        case 10:
        case 12: {
            ar->namewhat = D_15bea87;
            const u32 c = i >> 8 & 0x1ff;
            if (c >= 0x100)
                ar->name = constantName(proto, c & 0xff);
            return;
        }
        case 8: {
            ar->namewhat = D_15bce7d;
            const u32 c = i >> 8 & 0x1ff;
            if (c >= 0x100)
                ar->name =
                    static_cast<const HksString *>(proto->constants[c & 0xff].value.pointer)->data;
            return;
        }
        case 38: {
            const HksDebugInfo *debugInfo = proto->debugInfo;
            if (!debugInfo) {
                ar->name = D_15b8d68;
                ar->namewhat = D_15bce84;
                return;
            }
            ar->namewhat = D_15bce84;
            const u32 b = i >> 17 & 0xff;
            if (static_cast<int>(b) < debugInfo->upvalueNameCount)
                ar->name = debugInfo->upvalueNames[b]->data;
            return;
        }
        case 2:
        case 3:
        case 29:
        case 30:
        case 69:
            return;
        default:
            continue;
        }
    }
}

/* derived names: Lua's getfuncname for the call ar describes: none
 * (a null name, an empty kind) for the first call, a tail call or a call
 * from a function that is not a script's; else the calling instruction (past
 * any opcode 76) read: a call's function named by getobjname, an operator's
 * metamethod named by its event */
// NONMATCHING: 1189 bytes for 1136, 7/285 single-unit and in a mini (round 1399E, 2 compiles, written only; 1431E): the walk,
// both jump tables' groups and every string are the base's. Left: the base forms each operator's pair of
// names in its case and stores them in one shared block (an SLP pair, its values phis); here each case
// stores its own (1189 bytes) and one shared variable is one pair for all (1065); the base computes the pc
// before testing the record's tail calls, then the pc, then the function's tag again; the constants'
// address is loaded before the walk.
void FUN_00ddacb0(lua_State *s, lua_Debug *ar) /* derived name */
{
    ar->name = 0;
    ar->namewhat = D_15251ec;
    const int level = ar->i_ci;
    if (level <= 0 || ar->unknown244)
        return;
    const u32 *pc = callPc(s, level - 1);
    if (s->callInfos[level].tailcalls || !pc || !isScriptCall(s, level - 1))
        return;
    const HksProto *proto =
        static_cast<HksClosure *>((*frameBaseSlot(s, level - 1))[-1].value.pointer)->proto;
    for (;;) {
        const u32 i = *pc;
        switch (i >> 25) {
        case 76:
            if (pc <= proto->code)
                return;
            --pc;
            continue;
        case 2:
        case 3:
        case 22:
        case 23:
        case 24:
        case 29:
        case 30:
        case 37:
        case 68:
        case 69:
            objectName(ar, proto, pc, i & 0xff);
            return;
        case 0:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
        case 73:
        case 88:
        case 91:
            ar->name = D_15c0be0;
            ar->namewhat = D_15bea63;
            return;
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 27:
        case 74:
            ar->name = D_15c0c02;
            ar->namewhat = D_15bea63;
            return;
        case 4:
        case 5:
            ar->name = D_15c07f5;
            ar->namewhat = D_15bea63;
            return;
        case 40:
        case 41:
            ar->name = D_15c0f2a;
            ar->namewhat = D_15bea63;
            return;
        case 42:
        case 43:
            ar->name = D_15c0f30;
            ar->namewhat = D_15bea63;
            return;
        case 44:
        case 45:
            ar->name = D_15c0f36;
            ar->namewhat = D_15bea63;
            return;
        case 46:
        case 47:
            ar->name = D_15c0f3c;
            ar->namewhat = D_15bea63;
            return;
        case 48:
        case 49:
            ar->name = D_15bea6e;
            ar->namewhat = D_15bea63;
            return;
        case 50:
        case 51:
            ar->name = D_15bea74;
            ar->namewhat = D_15bea63;
            return;
        case 53:
            ar->name = D_15bea7a;
            ar->namewhat = D_15bea63;
            return;
        default:
            return;
        }
    }
}
