/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a98a8.h"

/* derived name: the destructor has no body of its own: the records torn
 * down from the last (each its three names, then its set of five names out
 * of line), then Object016c78d0's destructor as a tail jump. The complete
 * destructor 0x427cc0 is aliased to the base-object one; the deleting one
 * 0x427e60 calls it. */
Object016a98a8::~Object016a98a8() {}

/* derived name: slot 12: the lock at +0x4c taken, waiting while another
 * thread holds it, and given back at once */
void Object016a98a8::slot12()
{
    lock4c.lock();
    lock4c.unlock();
}
