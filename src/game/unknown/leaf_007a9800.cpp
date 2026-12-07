/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object FUN_007a9800 is given, as far as it reads it:
 * the objects at +0xb0 and +0xf8. Not traced further. */
struct Object007a9800 { /* derived name */
    u8 unknown0[0xb0];
    Object016b9108 *unknownb0; /* +0xb0 */
    u8 unknownb8[0x40];
    Object016b9108 *unknownf8; /* +0xf8 */
};

/* derived names: queues two commands of kind 6, each under the queue's
 * lock: the name of the object at +0xf8, then the name of the object at
 * +0xb0, both with the root object's float at +0x19c, read once before the
 * queue (`mov ecx, [rax+0x19c]; mov [rbp-0x2c], ecx; mov rbx, [rax+0xb0]`).
 * Each name is a local of its own, released before the next is taken (the
 * first one's release at 0x7a9902, before `mov rax, [r15+0xb0]`). */
void FUN_007a9800(Object007a9800 *self) /* derived name */
{
    const float value = D_5938c40->unknown19c;
    CommandQueue05938c40 *queue = D_5938c40->queue;
    {
        Name name;
        name = self->unknownf8->name;
        queue->lock.lock();
        queue->push<Object016cb830>(name, value);
        queue->lock.unlock();
    }
    {
        Name name;
        name = self->unknownb0->name;
        queue->lock.lock();
        queue->push<Object016cb830>(name, value);
        queue->lock.unlock();
    }
}
