/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8430.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016a79b0.h"
#include "tlg_game_object016c7d08.h"

/* FUN_00312520, slot 23 of the condor (the vtable at 0x16a8430): the base
 * class's slot 23 first (FUN_00a8eae0, its four arguments untouched); then,
 * under the lock of the names at +0x530 and, for the copy, that of +0x548,
 * the names copied to +0x548 and emptied; then for each playing state (the
 * count read once) the names of its entry in the world's table at +0x2948
 * (the table read once) added again, the entry's count read once */
// NONMATCHING: 33/236 single unit, 999 bytes for 970, every instruction the base's in count (round
// 1854E, 3 compiles). The counters are unsigned and index through at(int): kept 32-bit and
// sign-extended at each use as the base's (`movsxd rax, r13d` at 0x3127f7, `movsxd r14, r14d` at
// 0x312875; both loops now instruction for instruction the base's but for registers). Left: the
// noted wait-loop register class: the first lock's wait loop takes rbx here and `this` starts in
// rbx (split to r14 before the loop), where the base has it in r14 from the entry; the second
// lock's pointer in r13 (base r15); the alignment padding follows the encodings.
void Object016a8430::FUN_00a8eae0(void *a, void *b, void *c, void *d)
{
    Object016b2930::FUN_00a8eae0(a, b, c, d);
    names530.lock.lock();
    names548.lock.lock();
    names548 = names530;
    names548.lock.unlock();
    names530.removeAll();
    const unsigned count = playingAnimStates.size();
    if (count) {
        Object016a79b0 *objects = D_57c9390->world38->object8b8;
        for (unsigned i = 0; i < count; ++i) {
            Entry013480b0 *entry = objects->objectEntry(playingAnimStates.at(i));
            if (!entry)
                continue;
            const unsigned number = entry->object->names10.size();
            for (unsigned j = 0; j < number; ++j)
                names530.add(entry->object->names10.at(j));
        }
    }
    names530.lock.unlock();
}
