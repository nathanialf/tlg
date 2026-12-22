/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016add18.h"

/* derived names: slot 7 of the vtable at 0x16add18: queues two commands of
 * kind 6, each under the queue's lock: the name of the body at +0xf8, then
 * the constraint's, both with the root object's float at +0x19c, read once
 * before the queue (`mov ecx, [rax+0x19c]; mov [rbp-0x2c], ecx; mov rbx,
 * [rax+0xb0]`). Each name is a local of its own, released before the next is
 * taken (the first one's release at 0x7a9902, before `mov rax, [r15+0xb0]`). */
void Object016add18::slot7()
{
    const float value = D_5938c40->unknown19c;
    CommandQueue05938c40 *queue = D_5938c40->queue;
    {
        Name name;
        name = heldf8.get()->name;
        queue->lock.lock();
        queue->push<Object016cb830>(name, value);
        queue->lock.unlock();
    }
    {
        Name name;
        name = constraint.get()->name;
        queue->lock.lock();
        queue->push<Object016cb830>(name, value);
        queue->lock.unlock();
    }
}
