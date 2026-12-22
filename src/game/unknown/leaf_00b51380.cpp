/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b67f0.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x78];
    Member057c9390_78 *unknown78;
};

extern Object057c9390 *D_57c9390;

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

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

/* slot 9 (0xb51590): the emitter given up, the names it and the elements
 * keep dropped. The rest only for an object still linked: the pool closed,
 * the references at +0x2b0 emptied, for the type 2 every element, and for
 * all types every volume, handed to FUN_00c57220 and its array emptied; then
 * the byte at +0x248 cleared when there is a holder, whose lock is taken and
 * given back with nothing done under it (0xb51a36 to 0xb51a83). */
void Object016b67f0::slot9()
{
    if (SndxEmitterExt.get()) {
        SndxEmitterExt.get()->unknown68 = 1;
        SndxEmitterExt.get()->parent_orgName = Name();
        SndxEmitterExt.clear();
    }
    lin_request = 0;
    num_enter = 0;
    if (!next && !pprev)
        return;
    pool250.shutdown();
    references2b0.clear(0);
    last_waterdepth = 0.0f;
    if (type == 2) {
        for (unsigned i = 0; i < elements.size(); ++i) {
            elements.at(i).get()->refEntityName.release();
            elements.at(i).get()->volumeName.release();
            FUN_00c57220(elements.at(i).get());
        }
        elements.clear(0);
    }
    for (unsigned i = 0; i < volumes.size(); ++i)
        FUN_00c57220(volumes.at(i).get());
    volumes.clear(0);
    if (Member057c9390_78 *member = D_57c9390->unknown78) {
        member->lock.lock();
        member->lock.unlock();
        unknown248 = false;
    }
}
