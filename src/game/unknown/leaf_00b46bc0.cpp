/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b6d70.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released) */
struct Entry00b46bc0 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: what the pointer at +0x28 of the record at +0x58 of the
 * object at 0x57c9390 points to: a locked list of requests at +0x28 (the
 * array, its lock at +0x3c) */
struct Member057c9390_58_28 { /* derived name */
    u8 unknown0[0x28];
    Array01343a80<Entry00b46bc0> requests; /* +0x28 */
};

/* derived names: a request to add the object (FUN_00b46820, Object016b6d70's slot 7,
 * FUN_00b7de60, calls it) or to remove it (FUN_00b469f0, slot 8, FUN_00b7de80),
 * queued under the list's lock: the entry (1 or 0, a reference to the
 * object) appended, then released, then the lock let go, as
 * leaf_00b470a0.cpp's pair. The append is the array's push over the entry,
 * FUN_00b46bc0, emitted here after them and called at the four sites. */
void FUN_00b46820(Member057c9390_58_28 *member, Object016b6d70 *object)
{
    member->requests.lock.lock();
    member->requests.push(Entry00b46bc0{1, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}

void FUN_00b469f0(Member057c9390_58_28 *member, Object016b6d70 *object)
{
    member->requests.lock.lock();
    member->requests.push(Entry00b46bc0{0, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}
