/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry008e3780.h"
#include "tlg_game_object016b0468.h"

/* derived names: slot 7 of Object016b0468 (vtable 0x16b0468, its address at
 * 0x16b04b0): an object not registered yet, while the record at +0x80 of the
 * object at 0x57c9390 exists, is appended to the record's entries with the
 * value 1 under the array's lock (FUN_008e3780, the reference raised after
 * the lock is held, 0x8ee22c), then marked registered (+0x38 cleared and
 * +0x3c set in one 8-byte store, 0x8ee2d4) and +0x5c cleared: the state the
 * destructor (leaf_008edf10.cpp) undoes */
// NONMATCHING: 97/130 in a mini with leaf_008e3780.cpp and func_00c14bc0.cpp (532 bytes for 527; round 1852S): all
// but the reference's release, class R as FUN_00506cb0's (leaf_00506cb0.cpp): the base takes the counter's address
// once (`lea rbx, [r15+8]` at 0x8ee234) for the raise and the release and threads the release's null test over the
// call (the null object's own call at 0x8ee2aa); here the object is tested again after the call.
void Object016b0468::FUN_001af750()
{
    if (registered)
        return;
    Manager008e1020 *manager = D_57c9390->unknown80;
    if (!manager)
        return;
    Array05943280<Entry008e3780> *entries = &manager->entries250;
    manager->entries250.lock.lock();
    FUN_008e3780(entries, Entry008e3780{1, Ref00503fb0<Object016b9108>(this)});
    manager->entries250.lock.unlock();
    unknown38 = 0;
    registered = 1;
    unknown5c = 0;
}
