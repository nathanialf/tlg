/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_target00cf8210.h"

/* derived names: the queue's removers, one to each class of the factory's
 * objects (tlg_game_listslot.h), each called with the queue (D_5938c40's
 * +0xb0) and the object: the object's link to what it was made from
 * dropped, then under its list's lock the last object of the list moved
 * into its place (the list's removeSwap) and given the index, and the
 * object handed back to the queue's object at +0x370 (one slot to each
 * class). Five bodies of one shape, side by side in the executable. */
void FUN_013b0460(CommandQueue05938c40 *queue, Object00cef280 *object) /* derived name */
{
    Array01343a80<Object00cef280 *> *list = object->list;
    object->detach();
    list->lock.lock();
    const int index = object->index;
    const int last = list->size() - 1;
    list->removeSwap(index);
    if (index < last)
        list->at(index)->index = index;
    list->lock.unlock();
    queue->unknown370->slot16(object);
}

void FUN_013b05f0(CommandQueue05938c40 *queue, Object00cef230 *object) /* derived name */
{
    Array01343a80<Object00cef230 *> *list = object->slot.list;
    object->detach();
    list->lock.lock();
    const int index = object->slot.index;
    const int last = list->size() - 1;
    list->removeSwap(index);
    if (index < last)
        list->at(index)->slot.index = index;
    list->lock.unlock();
    queue->unknown370->slot10(object);
}

void FUN_013b0780(CommandQueue05938c40 *queue, Object00cef2a0 *object) /* derived name */
{
    Array01343a80<Object00cef2a0 *> *list = object->slot.list;
    object->detach();
    list->lock.lock();
    const int index = object->slot.index;
    const int last = list->size() - 1;
    list->removeSwap(index);
    if (index < last)
        list->at(index)->slot.index = index;
    list->lock.unlock();
    queue->unknown370->slot13(object);
}

void FUN_013b0910(CommandQueue05938c40 *queue, Object00cef210 *object) /* derived name */
{
    Array01343a80<Object00cef210 *> *list = object->slot.list;
    object->detach();
    list->lock.lock();
    const int index = object->slot.index;
    const int last = list->size() - 1;
    list->removeSwap(index);
    if (index < last)
        list->at(index)->slot.index = index;
    list->lock.unlock();
    queue->unknown370->slot7(object);
}

void FUN_013b0ab0(CommandQueue05938c40 *queue, Object00cef1f0 *object) /* derived name */
{
    Array01343a80<Object00cef1f0 *> *list = object->slot.list;
    object->detach();
    list->lock.lock();
    const int index = object->slot.index;
    const int last = list->size() - 1;
    list->removeSwap(index);
    if (index < last)
        list->at(index)->slot.index = index;
    list->lock.unlock();
    queue->unknown370->slot4(object);
}
