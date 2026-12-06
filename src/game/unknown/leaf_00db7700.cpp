/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived name: two values raw equal, as FUN_00db79f0 compares them (Lua's
 * luaO_rawequalObj): of one type, both nil, equal numbers, equal booleans or
 * the same object */
static inline int rawEqual(const HksObject *a, const HksObject *b)
{
    const int type = a->type & 0xf;
    if (type != (b->type & 0xf))
        return 0;
    if (type == 0)
        return 1;
    if (type == 3)
        return a->value.number == b->value.number;
    if (type == 1)
        return a->value.boolean == b->value.boolean;
    return a->value.pointer == b->value.pointer;
}

/* derived name: whether two metamethods are the same: their type and the
 * low word of their value (as leaf_00db75c0.cpp's) */
static inline bool sameMethod(const HksObject &a, const HksObject &b)
{
    return (a.type & 0xf) == (b.type & 0xf) && a.value.boolean == b.value.boolean;
}

/* derived names: whether two values are equal, Lua's lua_equal by its
 * operands, the call timed: raw equal values are, values of two types are
 * not, two others of one type by their "__eq" metamethod (event 13), which
 * both must have and share, called with both and its result read as a
 * condition */
// NONMATCHING: 716 bytes for 744, 37/185 single-unit and in a mini with leaf_00ddc390.cpp (round 965E, 2
// compiles): the timer, the raw compare, the two lookups and the call are the base's in order. Residual: (1) the
// base keeps the right value's type from the raw compare in ebx for the second lookup (no reload after the
// first: FUN_00ddc390 known not to write, a module fact the mini does not give) and the state in r13, the
// global in r15 (here the other way round); (2) the result: the base reads the popped value's second word
// whole (`mov rax, [rcx-8]`, `test eax, eax` in its own block) and joins a bool (`movzx` at the timer's test),
// this build narrows the read and speculates it (`setne; or`). Lead: the popped value as a whole 8-byte read
// (an out-of-line helper's by-value return inlined at the link would give it).
int FUN_00db7700(lua_State *s, const HksObject *left, const HksObject *right)
{
    HksApiTimer timer(s);
    if (rawEqual(left, right))
        return 1;
    if ((left->type & 0xf) != (right->type & 0xf))
        return 0;
    const HksObject method = FUN_00ddc390(s, *left, 13);
    if (!(method.type & 0xf))
        return 0;
    const HksObject other = FUN_00ddc390(s, *right, 13);
    if (!(other.type & 0xf) || !sameMethod(method, other))
        return 0;
    const HksObject a = *left;
    const HksObject b = *right;
    if (s->top + 3 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 3);
    HksObject *top = s->top;
    top[0] = method;
    top[1] = a;
    top[2] = b;
    s->top = top + 3;
    FUN_00d95e60(s, 2, 1);
    const HksObject value = s->top[-1];
    --s->top;
    const int tag = value.type & 0xf;
    bool truth = false;
    if (tag != 0) {
        truth = true;
        if (tag == 1)
            truth = value.value.boolean != 0;
    }
    return truth;
}
