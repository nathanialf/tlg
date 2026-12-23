/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_rigidbodyext.h"

/* derived name: when the object has its pointer, queues the command of kind
 * 9 with its name under the queue's lock, if the other object has its
 * pointer too; else marks the object with the flags 0x12. */
void FUN_009f5c80(RigidBodyExt *self, RigidBodyExt *other) /* derived name */
{
    if (!self->node)
        return;
    if (!other || !other->node) {
        self->flags |= 0x12;
        return;
    }
    Name name;
    name = self->name;
    CommandQueue05938c40 *queue = D_5938c40->queue;
    queue->lock.lock();
    queue->push<Object016cdfb0>(name);
    queue->lock.unlock();
}
