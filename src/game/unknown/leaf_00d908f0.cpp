/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"

/* derived name: Lua's getfuncname: the name a call ar describes is known
 * by, and how, set in ar (FUN_00ddacb0, its body not written) */
void FUN_00ddacb0(lua_State *s, lua_Debug *ar);

/* derived name: Lua's luaO_chunkid: a source's name made printable into a
 * buffer (leaf_00db3a90.cpp) */
void FUN_00db3a90(char *buffer, const char *source);

/* hksi_lua_getinfo (the name from its assertion messages): what the
 * letters ask for of a function set in ar: the function ar's call runs,
 * or with a leading '>' the one on top of the stack, taken off it; 'f'
 * pushes the function, 'L' a table of its lines (nil for a C function or
 * a tail call); 0 for a letter it does not know */
// NONMATCHING: 301/435 instructions in a mini with hks_assert.cpp, 1845 bytes for 1864 (round 1780S, 2 compiles,
// the clock's bound). Left: (1) ar+0x34 is an int in the base (`mov dword ptr [r15 + 0x34], 0` 0xd90b80,
// 0xd90ed5), the header's lua_Debug has u8 unknown34[4] there (retyping it reaches 861 rowed includers of
// tlg_hks.h: not done); (2) both letter switches test 'l', 'u', then 'n' above 'k' in the base (0xd90b60,
// 0xd90eb0), 'l', 'n', 'u' here (the case clusters' order by weight: something gives 'n' the lower weight);
// (3) 'l': the base tests the depth before the marked level (0xd90c0e, 0xd90c39), callPc's order (the
// marked level first) is what FUN_00ddacb0 has (0xddad24); (4) the tail call's loop: the two flags'
// registers swapped (0xd9097f); (5) the Lua path's address spills (+0x18 / +0x50 of the state, 0xd90a87)
int FUN_00d908f0(lua_State *s, const char *what, lua_Debug *ar)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x23023436, "s != NULL", "hksi_lua_getinfo",
               "Parameter 's' must be a valid state pointer", HKS_VM_DEBUG_FILE, 754);
        __builtin_trap();
    }
    if (!(what != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x23023437, "what != NULL", "hksi_lua_getinfo", "Parameter 'what' must not be NULL",
               HKS_VM_DEBUG_FILE, 755);
        __builtin_trap();
    }
    if (!(ar != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x23023438, "ar != NULL", "hksi_lua_getinfo",
               "Parameter 'ar' must be a valid lua_Debug pointer", HKS_VM_DEBUG_FILE, 756);
        __builtin_trap();
    }
    HksObject function;
    if (*what == '>') {
        if (argumentCount(s) <= 0)
            return 0;
        function = s->top[-1];
        ++what;
        --s->top;
        ar->i_ci = -1;
        ar->unknown244 = 0;
    } else if (ar->unknown244) {
        /* a tail call: nothing is known of it */
        ar->what = "tail";
        ar->source = "=(tail call)";
        strcpy(ar->short_src, "(tail call)");
        ar->short_src[sizeof(ar->short_src) - 1] = 0;
        ar->name = "";
        ar->namewhat = "";
        int pushFunction = 0;
        int lines = 0;
        for (; *what; ++what) {
            if (*what == 'f')
                pushFunction = 1;
            if (*what == 'L')
                lines = 1;
        }
        if (pushFunction)
            pushNil(s);
        if (lines)
            pushNil(s);
        return 1;
    } else {
        function = (*frameBaseSlot(s, ar->i_ci))[-1];
    }
    switch (function.type & 0xf) {
    case 9: {
        HksClosure *closure = static_cast<HksClosure *>(function.value.pointer);
        HksProto *proto = closure->proto;
        int pushFunction = 0;
        int lines = 0;
        for (; *what; ++what) {
            switch (*what) {
            case 'S':
                if (proto->debugInfo) {
                    ar->what = proto->debugInfo->lineDefined == 0 ? "main" : "Lua";
                    ar->source = proto->debugInfo->source->data;
                    FUN_00db3a90(ar->short_src, ar->source);
                    ar->unknown38 = proto->debugInfo->lineDefined;
                    ar->unknown3c = proto->debugInfo->lastLineDefined;
                } else {
                    ar->what = "(*stripped)";
                    ar->source = "(*stripped)";
                    FUN_00db3a90(ar->short_src, "(*stripped)");
                    ar->unknown38 = -1;
                    ar->unknown3c = -1;
                }
                break;
            case 'l':
                ar->currentline = -1;
                if (proto && proto->debugInfo && proto->debugInfo->lineInfoCount &&
                    ar->i_ci != -1) {
                    const u32 *pc = ar->unknown244 ? 0 : callPc(s, ar->i_ci);
                    if (pc)
                        ar->currentline = proto->debugInfo->lineInfo[pc - proto->code];
                    else
                        ar->currentline = proto->debugInfo->lineInfo[0];
                }
                break;
            case 'u':
                ar->nups = proto->upvalueCount;
                ar->linedefined = proto->numParams;
                ar->unknown34[0] = 0;
                break;
            case 'n':
                FUN_00ddacb0(s, ar);
                if (!proto->debugInfo)
                    ar->name = "(*stripped)";
                else if (proto->debugInfo->name)
                    ar->name = proto->debugInfo->name->data;
                else if (!ar->name)
                    ar->name = "(anonymous)";
                break;
            case 'L':
                lines = 1;
                break;
            case 'f':
                pushFunction = 1;
                break;
            default:
                return 0;
            }
        }
        if (pushFunction) {
            HksObject *top = s->top;
            top->type = 9;
            top->value.pointer = closure;
            s->top = top + 1;
        }
        if (lines) {
            hksi_lua_checkstack(s, 3);
            FUN_00d91880(s, 1, 1);
            if (proto && proto->debugInfo && proto->debugInfo->lineInfoCount) {
                for (size_t i = 0; i < proto->debugInfo->lineInfoCount; ++i) {
                    pushBoolean(s, true);
                    hksi_lua_rawseti(s, -2, proto->debugInfo->lineInfo[i]);
                }
            }
        }
        return 1;
    }
    case 10: {
        HksCClosure *closure = static_cast<HksCClosure *>(function.value.pointer);
        int pushFunction = 0;
        int lines = 0;
        for (; *what; ++what) {
            switch (*what) {
            case 'S':
                ar->what = "C";
                ar->source = "=[C]";
                ar->unknown38 = -1;
                ar->unknown3c = -1;
                strcpy(ar->short_src, "[C]");
                ar->short_src[sizeof(ar->short_src) - 1] = 0;
                break;
            case 'l':
                ar->currentline = -1;
                break;
            case 'u':
                ar->nups = closure->upvalueCount;
                ar->linedefined = 0;
                ar->unknown34[0] = closure->flags & 1;
                break;
            case 'n':
                FUN_00ddacb0(s, ar);
                if (closure->name)
                    ar->name = closure->name->data;
                else if (!ar->name)
                    ar->name = "(anonymous)";
                break;
            case 'L':
                lines = 1;
                break;
            case 'f':
                pushFunction = 1;
                break;
            default:
                return 0;
            }
        }
        if (pushFunction) {
            HksObject *top = s->top;
            top->type = 10;
            top->value.pointer = closure;
            s->top = top + 1;
        }
        if (lines)
            pushNil(s);
        return 1;
    }
    default:
        return 0;
    }
}
