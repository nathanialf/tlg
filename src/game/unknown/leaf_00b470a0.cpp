/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00b470a0.h"
#include "tlg_game_object016b6dc8.h"

/* derived names: a request to add the object (FUN_00b46d00, slot 7 of the
 * object's class, FUN_00b7fec0, calls it) or to remove it (FUN_00b46ed0,
 * slot 8, FUN_00b7fee0), queued under the list's lock: the entry (1 or 0,
 * a reference to the object) appended, then released, then the lock let go
 * (0xb46d00 to 0xb46ebc). The append is the array's push (tlg_game_array.h)
 * over the entry, FUN_00b470a0, emitted here after them and called at the
 * four sites (the null test of the object splits each body in two). In one
 * file with the push, the unit sees that it leaves the entry's reference
 * alone: the count's address formed for the raise is the one read after the
 * call (`lea rbx, [r14+8]` at 0xb46e05, `cmp [rbx], 0xdeadc0de` at
 * 0xb46e1a), as FUN_00c29c80 with the array's add. */
void FUN_00b46d00(Member057c9390_58_48 *member, Object016b6dc8 *object)
{
    member->requests.lock.lock();
    member->requests.push(Entry00b470a0{1, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}

void FUN_00b46ed0(Member057c9390_58_48 *member, Object016b6dc8 *object)
{
    member->requests.lock.lock();
    member->requests.push(Entry00b470a0{0, Ref00503fb0<Object016b9108>(object)});
    member->requests.lock.unlock();
}
