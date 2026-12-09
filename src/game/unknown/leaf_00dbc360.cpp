/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"
#include "tlg_libc.h"

/* FUN_00dbc360: a new script function (kind 4) over a function's code in
 * an environment: what a call reads of the code copied into it (the frame's
 * size, the flags, the fixed parameters, the constants and the
 * instructions), its upvalues, as many as the code counts, cleared.
 * derived name */
// NONMATCHING: 695 bytes for 698 in a mini with leaf_00df0050.cpp and hks_assert.cpp (round 1648E, 1 compile),
// 148 of 167 by an aligned diff, one class: the retry loop's latch (`dec r13d`). The base has it twice (the
// full collection's block, `dec`, then the allocation header; and `je collection; dec; jmp header` after the
// function asked first), this build once (before the header, both paths jumping to it). TailDuplication.cpp
// (3.7.1, TailDuplicate: "Don't duplicate into a fall-through predecessor") copies a two-instruction latch
// only into a predecessor that reaches it by a jump: in the base the collection's block did not precede
// the latch when that pass ran; here it does (the linked IR's order: e1648/dbc360.ll). FUN_00dbac50's base
// (the same inline, equal) has the single latch. Not compiled further.
HksClosure *FUN_00dbc360(lua_State *s, HksProto *proto, void *environment)
{
    const int count = proto->upvalueCount;
    HksClosure *closure = static_cast<HksClosure *>(
        allocateObject(s, offsetof(HksClosure, upvalues) + count * sizeof(HksUpvalue *), 4));
    closure->proto = proto;
    closure->unknown20 = 0;
    closure->environment = environment;
    closure->maxStack = proto->unknown12;
    closure->flags = proto->flags;
    closure->numParams = proto->numParams;
    memcpy(closure->constants, &proto->constants, sizeof closure->constants);
    memcpy(closure->code, &proto->code, sizeof closure->code);
    for (int i = 0; i < count; ++i)
        closure->upvalues[i] = 0;
    return closure;
}
