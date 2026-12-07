/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_hks.h"

/* derived name: the table of a call's varargs made below its fixed
 * parameters (FUN_00dbb020, leaf_00dbb020.cpp) */
void FUN_00dbb020(HksCallInfo **callInfos, lua_State *s, HksObject *arg, const HksObject *values);

/* derived name: the n values from a reversed in place */
static inline void reverse(HksObject *a, int n)
{
    for (int i = 0; i < n / 2; ++i) {
        const HksObject t = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = t;
    }
}

/* derived names: a tail call's frame (Lua's OP_TAILCALL with the callee's
 * luaD_precall): the running record counts one more tail call and gives up
 * its varargs; the function and its arguments are moved down to where the
 * running function's slot was (below its varargs), the base set past it;
 * room made for the callee's frame (the two pointers kept as offsets over
 * the stack's growth); for a function taking varargs those past its fixed
 * parameters are put below the function (three reversals rotate them
 * there), their count kept in the record, the base moved past them, and the
 * slot after the fixed parameters given the varargs' table (flag 4) or nil;
 * the missing parameters set to nil and the top set to the frame's end */
// NONMATCHING: 862 bytes for 828, 10/232 single-unit and in a mini (round 1399E, 2 compiles, written only; 1431E): every block
// and the three reversals with their memory temporary (the stack guard) are the base's. Left: the base reads
// the running record again for the varargs' count (callInfos[2] after the growth call) and counts the values
// as end - to (its pre-growth registers: the offsets cancel), here ci, func and top stay live over the call;
// the clamp of the varargs' count is tested again here (`test r10d`), the base branches on the subtraction's
// own test and recomputes the clamp in each reversal's setup (a max() written at each use).
void FUN_00dbb6b0(HksCallInfo **callInfos, lua_State *s, HksObject *func,
                  HksObject *top) /* derived name */
{
    HksCallInfo *ci = callInfos[2]; /* the running record (lua_State's callInfo) */
    const HksClosure *closure = static_cast<const HksClosure *>(func->value.pointer);
    const int varargs = ci->unknown12;
    ++ci->tailcalls;
    ci->unknown12 = 0;
    HksObject *base = s->base;
    HksObject *to = base - varargs - 1;
    HksObject *end = to;
    for (HksObject *from = func; from != top; ++from)
        *end++ = *from;
    s->base = base - varargs;

    const int numParams = closure->numParams;
    const int maxStack = closure->maxStack;
    if (end + maxStack + 1 > s->last) {
        const ptrdiff_t toOffset =
            reinterpret_cast<char *>(to) - reinterpret_cast<char *>(s->stack);
        const ptrdiff_t endOffset =
            reinterpret_cast<char *>(end) - reinterpret_cast<char *>(s->stack);
        FUN_00dbb2e0(callInfos, s, end + maxStack + 1 - s->top);
        to = reinterpret_cast<HksObject *>(reinterpret_cast<char *>(s->stack) + toOffset);
        end = reinterpret_cast<HksObject *>(reinterpret_cast<char *>(s->stack) + endOffset);
    }

    HksObject *newBase = to + 1;
    if (closure->flags & 2) {
        int extra = end - (newBase + numParams);
        if (extra < 0)
            extra = 0;
        if (extra > 0) {
            ci->unknown12 = extra;
            const int count = top - func;
            reverse(to, count - extra);
            reverse(to + (count - extra), extra);
            reverse(to, count);
            newBase += extra;
        }
        if (closure->flags & 4)
            FUN_00dbb020(callInfos, s, newBase + numParams, to);
        else
            newBase[numParams].type = 0;
    }
    s->base = newBase;
    for (; end < newBase + numParams; ++end)
        end->type = 0;
    s->top = newBase + maxStack;
}
