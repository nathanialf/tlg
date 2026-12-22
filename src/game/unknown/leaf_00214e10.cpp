/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collection00214e10.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: the object made empty with a node of its own and an object
 * to draw, put back by its reset, then added to the game's list of them
 * under the list's lock */
// NONMATCHING: the thread's heap (D_16dc090) is read before operator new and before the store of
// flags16 in the base (0x214af2 to 0x214b06), after both here. Equal, 1298 bytes, where that
// variable is local to the module at the link (round 2244B's diagnostic); whether it is waits on
// the compiler study.
Object00214e10::Object00214e10(int value64, int value68)
    : unknown8(0), unknown64(value64), unknown68(value68)
{
    node38.set(static_cast<Object016b85e0 *>(FUN_00cbc5a0(D_5945a38, D_5939080, Name(), 0)));
    node38.get()->flags16 |= 1;
    held120.set(new Object016c70d0());
    FUN_00214e10(this);
    List01336680 *list = D_57c9390->list90();
    list->lock.lock();
    list->objects.pushOwned(this);
    list->lock.unlock();
}

/* derived name: the object put back: the reference at +0x30 let go, the
 * frames the identity (the one at +0x2a0 a copy of the first), the node
 * taken out of its parent and put back to no turn at the origin, the member
 * at +0x70 cleared whole, the held object emptied, the three records and the
 * two points after them */
void FUN_00214e10(Object00214e10 *self)
{
    self->unknown8 = 0;
    self->held30.clear();
    self->frame10.rotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->frame10.position.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->frame2a0 = self->frame10;
    self->frame40.rotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->frame40.position.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->unknown60 = 0;
    FUN_00c57220(self->node38.get());
    self->node38.get()->setRotation(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    self->node38.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
    memset(&self->member70, 0, sizeof(self->member70));
    FUN_01345750(self->held120.get());
    for (int i = 0; i < 3; ++i)
        self->records130[i].reset();
    self->unknown280.set(0.0f, 0.0f, 0.0f, 1.0f);
    self->unknown290.set(0.0f, 0.0f, 0.0f, 1.0f);
}
