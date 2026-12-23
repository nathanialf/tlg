/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b7c28.h"
#include "tlg_game_objectlist_update.h"
#include "tlg_game_task016b7c58.h"

extern "C" void qsort(void *base, unsigned long count, unsigned long size,
                      int (*compare)(const void *, const void *));

/* derived names: the first list's own steps: an object dropped is taken out
 * of the name table's links (0x13a3a86); one that goes to the third list goes
 * in the owner's array too (0x13a3bbf, 0x13a3ef3) and out with it (0x13a40bf) */
inline void releaseBody(Object013a3900 *object)
{
    FUN_00c1a320(object);
}

inline void objectShared(Object013a3900 *object)
{
    D_5938c40->unknownb8->objects.pushThroughOwner(object);
}

inline void objectUnshared(Object013a3900 *object)
{
    Array01343a80<Object013a3900 *> &objects = D_5938c40->unknownb8->objects;
    objects.removeSwap(objects.indexOf(object));
}

/* derived name: the frame's animation: the first list brought up to date
 * under the owner's mutex and its objects sorted (FUN_00bed8c0), the second
 * list brought up to date and each of its objects in use given the frame's
 * time (FUN_00bffb10), then a job for each object of the first
 * (FUN_00bedaa0) as FUN_00ce1d20 makes them: a run of objects of one order
 * shares a group, held until the group before is done */
// NONMATCHING: 4,612 of 4,609 bytes, 907 of 1,097 instructions by position: the last loop keeps
// the group over FUN_00d680b0 (0x13a4a70) and drops the release's -1 (0x13a4a54). The read of
// D_5938c40 ahead of the removal loop (0x13a40bf) is a small link's alone (round 2344S)
void FUN_013a3900() /* derived name */
{
    Object016b7c28 *animation = D_5938c40->unknownb8;
    animation->mutex8.lock();
    animation->list48.update();
    animation->mutex8.unlock();
    if (animation->objects.size() >= 2)
        qsort(animation->objects.begin(), animation->objects.size(), sizeof(Object013a3900 *),
              FUN_00bed8c0);
    const float time = D_5938c40->unknown19c;
    animation->mutex8.lock();
    animation->list80.update();
    animation->mutex8.unlock();
    const unsigned count = animation->list80.array.size();
    for (unsigned i = 0; i < count; ++i) {
        if (i + 8 < count)
            _mm_prefetch(reinterpret_cast<const char *>(animation->list80.array.at(i + 8)),
                         _MM_HINT_NTA);
        Object00bffb10 *object = animation->list80.array.at(i);
        if (object->unknown30)
            FUN_00bffb10(object, time);
    }
    if (animation->objects.size() == 0)
        return;
    const float jobTime = D_5938c40->unknown19c; /* read again (0x13a4875) */
    const u64 first = FUN_00d67b60();
    __sync_fetch_and_add(&D_5989c08->entry(first)->unknown18, 1);
    u64 before = 0;
    u64 group = first;
    int order = 0;
    Object013a3900 **end = animation->objects.begin() + animation->objects.size();
    for (Object013a3900 **i = animation->objects.begin(); i != end; ++i) {
        Object013a3900 *object = *i;
        if (!before || object->order != order) {
            order = object->order;
            before = group;
            group = FUN_00d67b60();
        }
        GroupJobDescriptor00d680b0 descriptor(FUN_00bedaa0);
        descriptor.flags = object->flags & 0x20 ? 0x50 : 0x20;
        descriptor.setGroup(group);
        descriptor.unknown18 = (object->flags & 2) == 0 ? &object->unknown90 : &object->unknown8c;
        descriptor.unknown20 = -1;
        Job00d680b0 *job = FUN_00d680b0(descriptor);
        Object016b7c58 *task = new (job->space()) Object016b7c58(object, jobTime);
        job->attach(task);
        JobHandle00d680b0 handle;
        handle.job = job;
        Object016c8208::hold(before, handle);
        if (job)
            job->release();
    }
    if (Element013bb300 *held = D_5989c08->entry(first))
        D_5989c08->FUN_00d6b9a0(held);
}
