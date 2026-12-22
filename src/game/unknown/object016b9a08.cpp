/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9a08.h"

/* derived name: the constructor, out of line in the class's unit as
 * Object016d1f68's is (object016d1f68.cpp; no copy of it is left in the
 * executable): FUN_00c32940 holds it in line at 0xc336ad, after `operator
 * new(0x58)`: the count, the vptr, the mutex not made, the list empty (two
 * 32-byte clears from +0x1c and +0x28), its array's owner the calling
 * thread's heap, three ints cleared (the header). With it the class's
 * vtable and its inline destructors are emitted here. */
Object016b9a08::Object016b9a08() : snoopers() {}

/* derived name: under the mutex, each snooper's requests (+0x4c) carried
 * out in the order of their bits: a pending suspension (bit 0) cleared,
 * the snooper suspended and marked suspended (bit 1); then a suspension
 * (bit 2), a resumption (bit 3) and the elements' word set (bit 4) or
 * cleared (bit 5). The flags are read again after each call. FUN_013a5400
 * calls it for the holder at +0xf78 of the object at 0x5938c40. */
void Object016b9a08::serviceRequests()
{
    lock();
    for (LinkedExt013b2e90 *ext : snoopers.array) {
        Object00cf14d0 *snooper = static_cast<Object00cf14d0 *>(ext);
        if (snooper->requests4c & 1) {
            snooper->requests4c &= ~1u;
            FUN_00cf14d0(snooper);
            snooper->requests4c |= 2;
        }
        if (snooper->requests4c & 4)
            FUN_00cf14d0(snooper);
        if (snooper->requests4c & 8)
            FUN_00cf1630(snooper);
        if (snooper->requests4c & 0x10)
            FUN_00cf1790(snooper);
        if (snooper->requests4c & 0x20)
            FUN_00cf18e0(snooper);
    }
    unlock();
}

/* derived name: the extension put in the list under the mutex, the list
 * taking a reference of its own (raised once the mutex is held), as
 * FUN_00a50a90 does under its holder's lock; Object016b99b0's constructor
 * passes itself (0xceffc4) */
void Object016b9a08::add(Object016b99b0 *ext)
{
    lock();
    addReference(ext);
    snoopers.add(ext);
    unlock();
}
