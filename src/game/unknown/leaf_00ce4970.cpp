/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <xmmintrin.h>

#include "tlg_game_object01388080.h"
#include "tlg_game_target00cf8210.h"

/* derived names: the job body FUN_00ce4c60 runs over a range of the
 * queue's motors (its list at +0x1d0, the queue the argument's value; the
 * object eight places on fetched ahead, `prefetchnta`): each live motor
 * (bit 1 of +0x16) without an object is handed to slot 9 of the queue's
 * object at +0x370, and the object it makes is put at the end of the
 * queue's list at +0x2e8 under the list's lock, given the list and its
 * index first; a motor with an object hands it to slot 11 when its bit 0
 * of +0x20 is set. The motor's flags are left 2 when it was handled, else
 * 0 */
// NONMATCHING: 27/181, 758 bytes against 742 (round 1996S, 1 compile and a mini with
// leaf_00ce4c60.cpp): every instruction's form and the block order are the base's; left: register
// assignment only, from the entry on: the end in r14 and the task in r12 in the base (here r12 /
// r14), the queue in r13 with the motor in rcx, spilled to rbp-0x88 around slot 9 (here the motor
// in r13 throughout), and the lock's address in r14 with the 1 rematerialized at each retry (here
// the 1 held in r14d, the address spilled). The class of FUN_013b0db0's and FUN_00d62c90's drafts
// (a lock held across an append).
void FUN_00ce4970(Task00ce9460<Target00ea8480> *task, unsigned begin,
                  unsigned end) /* derived name */
{
    unsigned ahead = begin + 8;
    for (unsigned i = begin; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(task->list->at(ahead)), _MM_HINT_NTA);
        Target00ea8480 *motor = task->list->at(i);
        if (!(motor->flags16 & 2))
            continue;
        CommandQueue05938c40 *queue = static_cast<CommandQueue05938c40 *>(task->argument->value);
        Object00cef280 *object = motor->unknown48;
        if (object) {
            if (motor->flags & 1) {
                queue->unknown370->slot11(object);
                motor->flags = 2;
            } else {
                motor->flags = 0;
            }
        } else {
            Object00cef280 *made = queue->unknown370->slot9(motor);
            if (made) {
                Array01343a80<Object00cef280 *> &objects = queue->motorObjects;
                objects.lock.lock();
                made->list = &objects;
                made->index = objects.size();
                objects.push(made);
                objects.lock.unlock();
            }
            motor->flags = 2;
        }
    }
}
