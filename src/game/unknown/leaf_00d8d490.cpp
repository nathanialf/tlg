/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_task00d908d0.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_59391e0; /* derived name: the component's type */

void FUN_00c59ef0(Object016b85e0 *node);        /* derived name */
int FUN_00d8fe20(const void *a, const void *b); /* derived name: by the size of the tree */
void FUN_00d8fe30(Object00d908d0 *task);        /* derived name */

/* derived names: the world brought up to date: the events queued for it are
 * carried out under their lock (a node given its parent, a component added to
 * its node under the world's write lock) and dropped with their block; then,
 * under a read lock, the world's own pass is run (slot 7) and its trees are
 * listed, one of more than 1000 nodes by its children, sorted by their size
 * and walked (FUN_00c56950), each of more than five nodes in a job of its own
 * (FUN_00d8fe30), the results added up in the world's count at +0x320 */
// NONMATCHING: a first text: 2176 bytes for 2141, 457 of 457 instructions, 299 of 473 at the gate form (a mini with
// its callees). Left: registers and slots only: the base keeps the end of the world's children in the frame (0xd8d850,
// compared there at 0xd8daf3), the count in ebx and the capacity in r13; this build the end in rbx and the capacity in
// the frame; from it the last loop's registers (0xd8db55 on)
void FUN_00d8d490(World05938c40 *world) /* derived name */
{
    if (world->events.size()) {
        world->events.lock.lock();
        for (const Event00c56e70 *event = world->events.begin(), *end = world->events.end();
             event != end; ++event) {
            Object016b9108 *object = event->pair.second.get();
            if (object->isKindOf(D_5939080)) {
                FUN_00c55dd0(static_cast<Object016b85e0 *>(object),
                             static_cast<Object016b85e0 *>(event->pair.first.get()), event->kind);
            } else if (object->isKindOf(D_59391e0)) {
                Object016b85e0 *node = static_cast<Object016b85e0 *>(event->pair.first.get());
                WorldWriteLock05938c40 lock;
                node->addChild(object);
            }
        }
        world->events.clear();
        world->events.lock.unlock();
    }
    world->lockRead();
    world->updated = world->Object016b85e0::FUN_00c59010();
    Array01343a80<Object016b85e0 *> trees(512);
    for (const Ref00503fb0<Object016b9108> *child = world->children.begin(),
                                           *end = world->children.end();
         child != end; ++child) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(child->get());
        if (static_cast<u32>(node->treeSize) > 1000) {
            for (const Ref00503fb0<Object016b9108> *below = node->children.begin(),
                                                   *last = node->children.end();
                 below != last; ++below)
                trees.push(static_cast<Object016b85e0 *>(below->get()));
            D_5938c40->world->lockRead();
            FUN_00c59ef0(node);
            D_5938c40->world->unlockRead();
        } else {
            trees.push(node);
        }
    }
    qsort(trees.begin(), trees.size(), sizeof(Object016b85e0 *), FUN_00d8fe20);
    JobDescriptor00d680b0 descriptor(FUN_00d8fe30);
    for (Object016b85e0 **tree = trees.begin(), **end = trees.end(); tree != end; ++tree) {
        Object016b85e0 *node = *tree;
        if (static_cast<u32>(node->treeSize) > 5) {
            Job00d680b0 *job = FUN_00d680b0(descriptor);
            Object00d908d0 *task = new (job->space()) Object00d908d0(&world->updated, node);
            job->attach(task);
            job->release();
        } else {
            D_5938c40->world->lockRead();
            const int updated = FUN_00c56950(node);
            D_5938c40->world->unlockRead();
            __sync_fetch_and_add(&world->updated, updated);
        }
    }
    world->unlockRead();
}
