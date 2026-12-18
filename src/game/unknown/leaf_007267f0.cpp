/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cf14d0.h"

/* derived names: the object FUN_007189f0 and FUN_00719c40 hand over with
 * the RBSnoopExt component of its node (the type at 0x5946918): an element
 * of the snooper at +0xe80 (FUN_00b00e00 / FUN_00b01080 do the same with
 * the one at +0x1498) */
struct Owner007267f0 { /* derived name */
    u8 unknown0[0xe80];
    Element00cf14d0 *unknowne80; /* +0xe80 */
};

/* derived names: the owner's element entered in the snooper's array under
 * its lock unless it is there (FUN_007267f0), or taken out of it
 * (FUN_00726a70). */
// NONMATCHING: model: the snooper's elements are COUNTED REFERENCES in the base and the header
// (tlg_game_object00cf14d0.h) types them raw pointers. The element is read before the lock, a
// reference to it made after the lock (`lock inc` at 0x7268f1), the search and the append in line
// (grow at 0x72692a, the copy's raise at 0x7269ce), the reference released before the unlock
// (0x7269d1..0x726a2d); Element00cf14d0's byte at +0x20 is the root's `flags` (Element :
// Object016b9108). Measured with a local view of that model (round 2026S, scratch s2026/STATE.txt):
// FUN_00726a70 as `indexOf(Ref(element))` then `removeAt(index)` EQUAL in a mini (656 B);
// FUN_007267f0 as `addUnique(Ref(element))` / `pushUnique` keeps the member out of line (450 B
// against 628), as contains() then push() over a named reference 123/169 with everything in line
// but the reference released after the unlock. The header's edit reaches 388 rowed units.
void FUN_007267f0(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    Element00cf14d0 *element = owner->unknowne80;
    snooper->elements.lock.lock();
    snooper->elements.addUnique(element);
    snooper->elements.lock.unlock();
}

void FUN_00726a70(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    Element00cf14d0 *element = owner->unknowne80;
    snooper->elements.lock.lock();
    const int index = snooper->elements.indexOf(element);
    if (index != -1)
        snooper->elements.removeAt(index);
    snooper->elements.lock.unlock();
}
