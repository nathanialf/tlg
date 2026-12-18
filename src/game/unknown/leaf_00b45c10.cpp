/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b6c20.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released) */
struct Entry00b45c10 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: what the pointer at +0x38 of the record at +0x58 of the
 * object at 0x57c9390 points to: a locked list of requests at +0x28 (the
 * array, its lock at +0x3c) */
struct Member057c9390_58_38 { /* derived name */
    u8 unknown0[0x28];
    Array01343a80<Entry00b45c10> requests; /* +0x28 */
};

/* derived names: a request to add the object (FUN_00b45870, Object016b6c20's slot 7,
 * FUN_00b77320, calls it) or to remove it (FUN_00b45a40, slot 8, FUN_00b77340),
 * queued under the list's lock: the entry (1 or 0, a reference to the
 * object) appended, then released, then the lock let go, as
 * leaf_00b470a0.cpp's pair. The append is the array's push over the entry,
 * FUN_00b45c10, emitted here after them and called at the four sites. */
void FUN_00b45870(Member057c9390_58_38 *member, Object016b6c20 *object)
{
    member->requests.lock.lock();
    member->requests.push(Entry00b45c10{1, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}

void FUN_00b45a40(Member057c9390_58_38 *member, Object016b6c20 *object)
{
    member->requests.lock.lock();
    member->requests.push(Entry00b45c10{0, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}
