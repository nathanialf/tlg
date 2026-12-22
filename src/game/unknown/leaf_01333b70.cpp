/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_transform00c587f0.h"

int FUN_00c569b0(Object016b85e0 *node, int value); /* derived name */

/* derived names: slot 5 of the vtable at 0x16c6268 (Object016c6268,
 * tlg_game_object016c81c0.h), the task after the physics' step, written as
 * leaf_01340bf0.cpp's is, without the object, which it does not read. Under
 * the lock of the attached components ("AttachBodyExt"), from the last to
 * the first: one whose "flag" is 2 in its low bits and whose int at +0x30 is
 * set has its own body looked up again; when its node and the node of the
 * body it is attached to are both usable (bit 0 of +0x24), the node is put
 * at the entry's transform carried through the other node's and its two
 * walks are run, each under the world's reader lock. Then slot 9 of every
 * "PostPhysicsPushExt" is called under its list's lock. */
// NONMATCHING: 373/375 in a mini, the base's 1884 bytes (round 2198S, 2 compiles): the one residual is
// the post-RA scheduler's order of two moves at 0x1334184: the base sets the next try-lock's 1
// (`mov r12d, 1`) before it reloads the first lock's spilled address (docs/DECISIONS-2.md D122's
// class; the reload is taken after every ready node, not only after the lock's own inputs).
void FUN_01333b70() /* derived name */
{
    Object016b1bf0 *physics = D_57c9390->physics();
    Object016b19c8 *bodies = physics->held10.get();
    bodies->attached.lock.lock();
    for (int i = bodies->attached.size() - 1; i >= 0; --i) {
        Object016b1970 *component = bodies->attached.at(i).attached.get();
        if ((component->flag & 3) != 2 || !component->unknown30)
            continue;
        FUN_009f5540(&component->held40, component->node);
        const Object01343880 *own = static_cast<Object01343880 *>(component->held40.get());
        const RigidBodyExt *body = component->body.get();
        Object016b85e0 *node = own ? own->node : 0;
        Object016b85e0 *bodyNode = body ? body->node : 0;
        if (!node)
            continue;
        const unsigned usable = node->unknown24 & 1; /* derived name */
        if (!bodyNode || !usable || !(bodyNode->unknown24 & 1))
            continue;
        updateTransform(bodyNode);
        const Matrix01343890 placed = bodies->attached.at(i).local * localTransform(bodyNode);
        updateTransform(node);
        FUN_00c587f0(node, &placed, 0);
        D_5938c40->world->lockRead();
        FUN_00c56950(node);
        D_5938c40->world->unlockRead();
        D_5938c40->world->lockRead();
        FUN_00c569b0(node, 0);
        D_5938c40->world->unlockRead();
    }
    bodies->attached.lock.unlock();

    Object00b45590 *list = physics->held38.get();
    list->pushers.lock.lock();
    const unsigned count = list->pushers.size();
    for (unsigned i = 0; i < count; ++i)
        list->pushers.at(i)->slot9();
    list->pushers.lock.unlock();
}
