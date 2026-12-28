/* src/include/tlg_game_objectlist_update.h: the lists of objects of the
 * queue at +0xb0 of the object at 0x5938c40 brought up to date
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECTLIST_UPDATE_H
#define TLG_GAME_OBJECTLIST_UPDATE_H

#include "tlg_game_collector00ce2470.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_objectlist.h"
#include "tlg_sce_kernel.h"

/* derived names: the queue's removers of a component's and a shape's body
 * (leaf_013b0460.cpp) */
void FUN_013b0460(CommandQueue05938c40 *queue, Object00cef230 *object);
void FUN_013b0910(CommandQueue05938c40 *queue, Object00cef210 *object);

/* derived names: the body made for a component or a shape detached from it
 * and handed to the queue's remover (0x13af937 and 0xce329c) */
inline void releaseBody(PhysicsExt *component)
{
    if (Object00cef230 *body = component->body) {
        body->detach();
        FUN_013b0460(D_5938c40->queue, body);
    }
}

inline void releaseBody(PhysicsShape *shape)
{
    if (Object00cef210 *body = shape->body) {
        body->detach();
        FUN_013b0910(D_5938c40->queue, body);
    }
}

/* derived names: what a list's owner does when an object is dropped, goes to
 * the third list or leaves it: nothing but for the classes that have a
 * function of their own (above, and FUN_013a3900's first list: 0x13a3a86,
 * 0x13a3bbf and 0x13a3ef3, 0x13a40bf) */
template <class T> inline void releaseBody(T *) {}

template <class T> inline void objectShared(T *) {}

template <class T> inline void objectUnshared(T *) {}

/* a modifier's target taken off the third list: its slot 15 (0x13ac894 in the emptying,
 * FUN_013ac4f0) */
inline void objectUnshared(Object016b8db8 *object)
{
    object->slot15();
}

/* the objects sorted by who holds them, under the array's lock: an object
 * whose last reference is the second list's is dropped there, one that has
 * been taken again goes to the third list and the array; those added since
 * the last time go to the second or the third; those of the array that only
 * it still holds go back to the second list, the array's last object put in
 * their place (the object sixteen places on fetched ahead) */
template <class T> void ObjectList00ce2900<T>::update() /* derived name */
{
    array.lock.lock();
    Object016b9108 *next;
    for (T *object = static_cast<T *>(unshared); object; object = static_cast<T *>(next)) {
        next = nextOf(*object);
        unlink(*object);
        if (object->references == 1) {
            releaseBody(object);
            dropReference(object);
        } else {
            linkFirst(shared, object);
            array.pushThroughOwner(object);
            objectShared(object);
        }
    }
    lock.lock();
    for (T *object = static_cast<T *>(head); object; object = static_cast<T *>(next)) {
        next = nextOf(*object);
        unlink(*object);
        if (object->references == 1) {
            addFirst(unshared, object);
        } else {
            addShared(object);
            objectShared(object);
        }
    }
    lock.unlock();
    unsigned count = array.size();
    for (unsigned i = 0, ahead = 16; i < count; ++i, ++ahead) {
        if (ahead < count)
            _mm_prefetch(reinterpret_cast<const char *>(array.at(ahead)), _MM_HINT_NTA);
        T *object = array.at(i);
        if (object->references == 1) {
            unlink(*object);
            linkFirst(unshared, object);
            array.removeSwap(i);
            objectUnshared(object);
            --count;
            --i;
        }
    }
    updated = array.size();
    array.lock.unlock();
}

/* every object of the three lists dropped, its body handed to the queue's
 * remover first: the second list's (0x13af916), the first's under its lock
 * (0x13afae7), then the array's under the array's lock (0x13afcd3: the object
 * sixteen places on fetched ahead, as update() does), and the array emptied
 * with its block given back (0x13afdfc to 0x13afe5a). The third list's objects
 * are the array's, so its head is not walked. FUN_00cd9230 empties the
 * lists of the queue's owner with it (0xcd9a7b, 0xcda5ef to 0xcda610). Two
 * copies in the executable, of components and of shapes, alike but for the
 * place of the link and the remover */
template <class T> void ObjectList00ce2900<T>::clear() /* derived name */
{
    T *next;
    for (T *object = static_cast<T *>(unshared); object; object = next) {
        next = static_cast<T *>(nextOf(*object));
        releaseBody(object);
        release(object);
    }
    lock.lock();
    for (T *object = static_cast<T *>(head); object; object = next) {
        next = static_cast<T *>(nextOf(*object));
        releaseBody(object);
        release(object);
    }
    lock.unlock();
    array.lock.lock();
    const unsigned count = array.size();
    for (unsigned i = 0, ahead = 16; i < count; ++i, ++ahead) {
        if (ahead < count)
            _mm_prefetch(reinterpret_cast<const char *>(array.at(ahead)), _MM_HINT_NTA);
        T *object = array.at(i);
        releaseBody(object);
        /* between the element's load and the unlinking: a call in FUN_013ac4f0 (0x13ac894) and
         * in FUN_013475a0 (0x134794c); nothing in FUN_013ac000 (0x13ac39a to 0x13ac39e),
         * FUN_013b2e90 (0x13b322a to 0x13b322e) and FUN_0138c3b0 (0x138c76a to 0x138c76e) */
        objectUnshared(object);
        release(object);
    }
    array.clear();
    updated = 0;
    array.lock.unlock();
}

#endif
