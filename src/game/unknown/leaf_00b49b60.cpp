/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released) */
struct Entry00b49b60 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: the record at +0x50 of the record at +0x58 of the object
 * the pointer at 0x57c9390 holds (leaf_00b87d60.cpp, leaf_00b87d80.cpp): a
 * locked array of entries at +0x28 (its lock at +0x3c, 0xb497fa) */
struct Member057c9390_58_50 { /* derived name */
    u8 unknown0[0x28];
    Array01343a80<Entry00b49b60> requests; /* +0x28 */
};

/* derived names: the objects leaf_00b87d60.cpp and leaf_00b87d80.cpp hand
 * over: objects of the root class, the pointer taken as it is */
struct Object00b87d60 : public Object016b9108 { /* derived name */
};

struct Object00b87d80 : public Object016b9108 { /* derived name */
};

/* derived names: a present object entered in the record's array under its
 * lock, with 1 (FUN_00b497c0) or 0 (FUN_00b49990) beside it, as
 * FUN_00b492e0 does; nothing for a null one (`test rsi, rsi; je` to the
 * end before the lock, 0xb497db). The append is the array's push over the
 * entry, FUN_00b49b60, emitted here after them */
void FUN_00b497c0(Member057c9390_58_50 *member, Object00b87d60 *object)
{
    if (!object)
        return;
    member->requests.lock.lock();
    member->requests.push(Entry00b49b60{1, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}

void FUN_00b49990(Member057c9390_58_50 *member, Object00b87d80 *object)
{
    if (!object)
        return;
    member->requests.lock.lock();
    member->requests.push(Entry00b49b60{0, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}
