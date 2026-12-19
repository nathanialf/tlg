/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the metamethod of an event that a metatable gives: a
 * structure's (the low bit set) through FUN_00dc74e0, a table's under the
 * global's name of the event (leaf_00dc79a0.cpp's) */
static inline HksObject metamethod(lua_State *s, const u64 metatable, int event)
{
    HksObject method;
    if (metatable & 1)
        method =
            FUN_00dc74e0(s->global, reinterpret_cast<const HksStruct *>(metatable & ~1ull), event);
    else
        method =
            getKey(reinterpret_cast<const HksTable *>(metatable), s->global->unknown208[event]);
    return method;
}

/* FUN_00dbb9f0: a value called that is not a function (Lua's tryfuncTM):
 * room made for one more value, the values from the called one up moved
 * one place higher, and the called one replaced by its metatable's method
 * of event 16 (__call) when there is one (a table's, a userdata's or a
 * structure's own metatable, else the one the registry keeps for the
 * value's type); the new top returned. derived name */
// NONMATCHING: 530 bytes for 530, 137/152 single-unit and in a mini (round 1380E, 3 compiles; re-measured 1431E): the stack's growth, the
// shift and both lookups are the base's. Left: the base tests the type 12, 7, then 5 with the type in edi
// and the value in rax; this build tests 5, 7, 12 (the same with the source in either order: the chain is
// a switch whose cases the lowering orders by their weights, ascending when equal) with eax and rcx. The
// same three tests come out 12, 7, 5 in FUN_00d96dd0's and FUN_00dc8830's units. Round 1568E, 1 compile: the
// 5 arm written first (cookbook 36942's rule) gives 5, 7, 12 as well. Next: the branch weights
// the switch's cases carry there and here (-print-after=simplifycfg, -debug-only=branch-prob).
// Round 1566D (1 compile): cookbook 36942's rule (5's arm written first gives 12, 7, 5) did not
// hold: the chain written 5, 7, 12 still compares 5, 7, 12 (the arm laid out after the switch is
// not the one written first once SimplifyCFG has folded the chain; reverted).
// Round 2120C (hand-ordered IR): the lowering sorts equal cases by value and swaps last the case
// whose block follows the switch's block; here the shift loop's body follows it (the switch is in
// the loop's exit block), so no case moves. The loop's blocks before the switch's block and the
// arms in the order 5, 7, 12 give the base's chain; left then: the type and the global's
// registers (FUN_00d96dd0's class)
HksObject *FUN_00dbb9f0(lua_State *s, HksObject *function, HksObject *top)
{
    if (s->last < top + 1) {
        const s64 topIndex = top - s->stack;
        const s64 functionIndex = function - s->stack;
        FUN_00dbb2e0(&s->callInfos, s, 1);
        top = s->stack + topIndex;
        function = s->stack + functionIndex;
    }
    for (HksObject *p = top - 1; p >= function; --p)
        p[1] = *p;
    ++top;
    const HksObject object = *function;
    const int type = object.type & 0xf;
    u64 metatable;
    if (type == 12) {
        metatable = reinterpret_cast<u64>(object.value.structure->metatable);
    } else if (type == 7) {
        metatable =
            reinterpret_cast<u64>(static_cast<HksUserdata *>(object.value.pointer)->metatable);
    } else if (type == 5) {
        metatable = reinterpret_cast<u64>(object.value.table->metatable);
    } else {
        HksGlobal *global = s->global;
        const HksObject found = getKey(global->registry.value.table, global->unknown208[type + 27]);
        switch (found.type & 0xf) {
        case 0:
            metatable = 0;
            break;
        case 12:
            metatable = reinterpret_cast<u64>(found.value.structure) | 1;
            break;
        default:
            metatable = reinterpret_cast<u64>(found.value.table);
            break;
        }
    }
    if (metatable) {
        const HksObject method = metamethod(s, metatable, 16);
        if (method.type & 0xf)
            *function = method;
    }
    return top;
}
