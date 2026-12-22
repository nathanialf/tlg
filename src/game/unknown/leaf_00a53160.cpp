/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_recursivelock.h"

struct Member057c9390_78 { /* derived name */
    u8 unknown0[0xa0];
    RecursiveLock05945a38 lock; /* +0xa0 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78;
};

extern Object057c9390 *D_57c9390;

struct Object00a53160 { /* derived name */
    u8 unknown0[0x248];
    bool unknown248; /* +0x248 */
};

/* derived names: a virtual method (its address at 0x16b20b8): when its byte
 * at +0x248 is set and the pointer at +0x78 of the object the pointer at
 * 0x57c9390 holds is set, takes and drops that object's recursive lock at
 * +0xa0 and clears the byte. Class and method unknown. */
void FUN_00a53160(Object00a53160 *self) /* derived name */
{
    if (!self->unknown248)
        return;
    Member057c9390_78 *member = D_57c9390->unknown78;
    if (!member)
        return;
    member->lock.lock();
    member->lock.unlock();
    self->unknown248 = false;
}
