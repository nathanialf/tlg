/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_owner002d9ae0.h"

/* FUN_002d9ae0: a referenced object, its +0x30 cleared, then added unless
 * the array holds it (the elements compared first, the count read once,
 * then the count raised from it, the block grown when it is full and the
 * reference copied: its count raised unless the object is released) */
void Owner002d9ae0::add(const Ref00503fb0<Value002d9ae0> &value)
{
    if (Value002d9ae0 *object = value.get()) {
        object->points28.removeAll();
        if (!values.contains(value))
            values.push(value);
    }
}

/* NONMATCHING FUN_002b6530 (draft, round 1390B; 625 bytes for 616 in a
 * mini with leaf_00cbc5a0.cpp, func_00cbb000.cpp, func_00503fb0.cpp): the
 * base returns nothing in rax (its sret return dropped: the function was
 * local to the link, as an inline or static member is), so its callers
 * ignore the result; it is called only by FUN_002b67a0, itself called only
 * by FUN_002cf000 (19.7 KB, unwritten): local, both wait on it. Next, with
 * the return gone: the register classes (the base keeps `from` on the
 * stack and the count in r13).
 * A value between two with as many points: a value to use
 * (takeValue), room made for the count, each point the first's moved by
 * `t` of the way to the second's (its fourth lane the first's), then the
 * first's value at +0x40 and float at +0x50; null for a missing one, no
 * points or counts that differ */
Ref00503fb0<Value002d9ae0> Owner002d9ae0::blend(const Value002d9ae0 *from, const Value002d9ae0 *to,
                                                float t)
{
    if (from && to && from->points28.size() && from->points28.size() == to->points28.size()) {
        const unsigned count = from->points28.size();
        Ref00503fb0<Value002d9ae0> value = takeValue();
        value.get()->points28.makeRoom(count);
        for (unsigned i = 0; i < count; ++i) {
            const Float4A &a = from->points28.at(i);
            const Float4A &b = to->points28.at(i);
            new (value.get()->points28.append())
                Float4A(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w);
        }
        value.get()->unknown40 = from->unknown40;
        value.get()->unknown50 = from->unknown50;
        return value;
    }
    return Ref00503fb0<Value002d9ae0>();
}
