/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016add18.h"
#include "tlg_game_object016addb8.h"
#include "tlg_game_object016c7880.h"

/* derived names: slot 7 of the vtables at 0x16add68, 0x16addb8 and
 * 0x16ade08: queues the command of kind 6 with the constraint's name, under
 * the queue's lock (the queue read first, then the name taken: `mov rax,
 * [0x5938c40]; mov rbx, [rax+0xb0]` before `mov rax, [rdi+0xb0]`), three
 * times the same body */
void RagdollNodeConstraintParent::slot7()
{
    CommandQueue05938c40 *queue = D_5938c40->queue;
    Name name;
    name = constraint.get()->name;
    queue->lock.lock();
    queue->push<Object016cb830>(name);
    queue->lock.unlock();
}

void Object016addb8::slot7()
{
    CommandQueue05938c40 *queue = D_5938c40->queue;
    Name name;
    name = constraint.get()->name;
    queue->lock.lock();
    queue->push<Object016cb830>(name);
    queue->lock.unlock();
}

void RagdollNodeConstraintDirect::slot7()
{
    CommandQueue05938c40 *queue = D_5938c40->queue;
    Name name;
    name = constraint.get()->name;
    queue->lock.lock();
    queue->push<Object016cb830>(name);
    queue->lock.unlock();
}
