/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b67f0.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78;
};

extern Object057c9390 *D_57c9390;

/* derived names: slot 8 of Object016b67f0 (vtable 0x16b67f0): an object not
 * linked yet is put in its class's list of the holder at +0x78 of the one at
 * 0x57c9390, under the holder's recursive lock, the link tested again there
 * (0xb51404), the list taking a reference of its own (as FUN_00a50a90,
 * leaf_00a50a90.cpp); then the byte at +0x248 is set. Nothing is done when
 * the object is linked already or there is no holder. */
void Object016b67f0::slot8()
{
    if (next || pprev)
        return;
    Member057c9390_78 *member = D_57c9390->unknown78;
    if (!member)
        return;
    member->lock.lock();
    if (!next && !pprev) {
        addReference(this);
        member->objectsb8.add(this);
    }
    member->lock.unlock();
    unknown248 = true;
}
