/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: two strings compared, Lua's l_strcmp (leaf_00db7490.cpp) */
int FUN_00db7490(const HksString *a, const HksString *b);

/* derived name: the "__lt" metamethod both values share (leaf_00db75c0.cpp) */
HksObject FUN_00db75c0(lua_State *s, const HksObject *left, const HksObject *right);

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* derived names: whether one value is less than another, Lua's
 * luaV_lessthan, the call timed: two strings by their characters, two
 * numbers by their values, two other values of one type by their "__lt"
 * metamethod (called with both and its result read as a condition); 0 for
 * values of two types or two nils. Called from FUN_0047cbc0 and
 * FUN_00ddfa00. */
// NONMATCHING: 61/151 single-unit (577 bytes); 127/151, 585 bytes against 596 in a mini with
// leaf_00db7490.cpp (round 1469E): there the timer's end is the base's (l_strcmp known not to write
// memory, the stored 0 at +0xc4 reaches the end on every path but the metamethod's, and its test is
// threaded away; single-unit the call may write it). Left: the metamethod's result: the base reads the
// popped value's both words before the tests (`mov rax, [rcx-8]`) and keeps the truth in a byte
// (`mov cl, 1; ...; setne cl` and `movzx ecx, cl` at the end); here the word is read under the test.
int FUN_00db7230(lua_State *s, const HksObject *left, const HksObject *right)
{
    HksApiTimer timer(s);
    int result = 0;
    const int type = left->type & 0xf;
    if (type == (right->type & 0xf)) {
        switch (type) {
        case 3:
            result = left->value.number < right->value.number;
            break;
        case 0:
            break;
        case 4:
            result = FUN_00db7490(static_cast<const HksString *>(left->value.pointer),
                                  static_cast<const HksString *>(right->value.pointer)) < 0;
            break;
        default: {
            const HksObject method = FUN_00db75c0(s, left, right);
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
            const HksObject value = *--s->top;
            const int tag = value.type & 0xf;
            if (tag != 0) {
                result = 1;
                if (tag == 1)
                    result = value.value.boolean != 0;
            }
            break;
        }
        }
    }
    return result;
}
