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
// NONMATCHING: 1861 bytes for 1864 in a mini with hks_assert.cpp, 407 of 435 instructions aligned (rounds 1780S,
// 1782S). Done: ar+0x34 an int (tlg_hks.h); case 'n' written first in both letter switches, so its block is next
// at instruction selection and is moved to the last test: 'l', 'u', 'n' as the base (0xd90b60, 0xd90eb0;
// cookbook 17900). Left: (1) 'f': the base stores pushFunction's 1 before the 'f' test (0xd90b99), here after
// it in a block of its own; (2) 'l': the base tests the depth before the marked level (0xd90c0e, 0xd90c39),
// callPc's order (the marked level first) is what FUN_00ddacb0 has (0xddad24); (3) the tail call's loop: the
// two flags' registers swapped (0xd9097f); (4) the Lua path's address spills (+0x18 / +0x50 of the state,
// 0xd90a87) and the C closure spilled by the base (0xd90eba) where it stays in r13 here. Round 1784S
// (2 compiles, s1784/leaf_00d908f0.cpp.c5): the 'l' arm written with its own tests in place of callPc,
// `if (marked == level || level == depth) pc = marked == level ? s->unknown38 : s->pc; else ...`, keeps
// the order of the source's `||` (no reassociation: 412 aligned); with the depth first the two tests are
// the base's order (0xd90c31, 0xd90c39) but the select's block becomes the second test's layout successor
// where the base places the deeper call's path there (399 aligned, 1845 bytes). Not kept: callPc as before.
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
            case 'n':
                FUN_00ddacb0(s, ar);
                if (!proto->debugInfo)
                    ar->name = "(*stripped)";
                else if (proto->debugInfo->name)
                    ar->name = proto->debugInfo->name->data;
                else if (!ar->name)
                    ar->name = "(anonymous)";
                break;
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
                ar->unknown34 = 0;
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
            case 'n':
                FUN_00ddacb0(s, ar);
                if (closure->name)
                    ar->name = closure->name->data;
                else if (!ar->name)
                    ar->name = "(anonymous)";
                break;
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
                ar->unknown34 = closure->flags & 1;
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
