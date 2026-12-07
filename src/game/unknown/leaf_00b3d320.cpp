/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7d80.h"
#include "tlg_game_rig016cf260.h"
#include "tlg_libc.h"

/* derived names: slot 5 and, through the thunk 0xb3d480 (this - 0x40, the
 * body inlined into it), the one slot of the base at +0x40: the state
 * cleared; the rig's records cleared and chained into one free list, its
 * groups' lists emptied; the pair let go and one entry of the pool pushed
 * for each pose of the rig */
// NONMATCHING: 358 bytes for the base's 340 (round 1468D): the groups' loop indexes each turn as the base
// (`movsxd`, `shl rsi, 6`: an unsigned counter through Rig016cf260::group(int), cookbook 36900); left: +0x34 and
// +0x30 stored as one qword here (apart in the base); the pool's loop reloads the index after each push where the
// base keeps it in ebx and ends on `jne` (FUN_0137ab90's body unwritten: the link sees it leave the int alone);
// the thunk 0xb3d480 is a 9-byte jump single-unit
void Object016c7d80::reset()
{
    unknown48 = 0;
    unknown7c = 0;
    unknown80 = 0;
    unknown78 = 0;
    Rig016cf260 *rig = static_cast<Rig016cf260 *>(unknown20.get());
    if (rig->count != 0) {
        Record016cf260 *records = rig->records->records;
        const unsigned size = rig->count * sizeof(Record016cf260);
        memset(records, 0, size);
        const unsigned last = rig->count - 1;
        for (unsigned i = 0; i < last; ++i)
            records[i].next = i + 1;
        records[last].next = -1;
        rig->freeRecord = 0;
        const unsigned groupCount = rig->groupCount;
        for (unsigned i = 0; i < groupCount; ++i) {
            Group016cf260 &group = rig->group(i);
            group.lists[0].removeAll();
            group.lists[1].removeAll();
            group.unknown38 = 0;
            group.unknown34 = 0;
            group.unknown30 = 0;
        }
    }
    const int count = static_cast<Rig016cf260 *>(unknown20.get())->count;
    queue50.clear();
    for (int i = 0; i < count; ++i)
        queue50.push_back(i);
}
