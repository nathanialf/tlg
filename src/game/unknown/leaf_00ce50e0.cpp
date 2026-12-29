/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <xmmintrin.h>

#include "tlg_game_object01388080.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_target00cf8210.h"

void FUN_013b0460(CommandQueue05938c40 *queue,
                  Object00cef230 *object); /* derived name; leaf_013b0460.cpp */

/* derived names: the job body over a range of the queue's physics
 * components (the queue the argument's value; the component eight places
 * on fetched ahead, `prefetchnta`): each live component (bit 1 of +0x16)
 * whose node is usable (bit 0 of its +0x24) and that has no body is handed
 * to slot 15 of the queue's object at +0x370 with the queue's record, and
 * the body it makes is put at the end of the queue's bodies under the
 * list's lock, given the list and its index first; a component with a body
 * and no usable node has its body taken out (FUN_013b0460) */
// NONMATCHING: 168/177 single-unit, 704 bytes as the base (round 2004S, 1 compile): every
// instruction but the lock's retry block is the base's (the TLS access aside, single-unit only):
// at 0xce5200 the base takes `xor eax, eax; mov ecx, 1` before the reload of the spilled lock
// address `mov rdx, [rbp-0x78]`, here the reload first: the post-RA scheduler's residual that
// docs/DECISIONS-2.md D121 leaves ("the reload of a spilled lock address against xor eax, eax").
// Round 3002F (a mini): only the unlock's reload differs, rdx in the base (0xce5368), rsi here; the bodies named through the queue at each use, without the reference, give the same bytes.
void FUN_00ce50e0(Task00ce9460<PhysicsExt> *task, unsigned begin, unsigned end) /* derived name */
{
    unsigned ahead = begin + 8;
    for (unsigned i = begin; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(task->list->at(ahead)), _MM_HINT_NTA);
        PhysicsExt *ext = task->list->at(i);
        if (!(ext->flags16 & 2))
            continue;
        CommandQueue05938c40 *queue = static_cast<CommandQueue05938c40 *>(task->argument->value);
        Object016b85e0 *node = ext->node;
        Object00cef230 *body = ext->body;
        if (node == 0 || !(node->unknown24 & 1)) {
            if (body)
                FUN_013b0460(queue, body);
        } else if (body == 0) {
            Object00cef230 *made = queue->unknown370->slot15(ext, queue->unknown268);
            if (made) {
                Array01343a80<Object00cef230 *> &bodies = queue->bodies;
                bodies.lock.lock();
                made->slot.list = &bodies;
                made->slot.index = bodies.size();
                bodies.push(made);
                bodies.lock.unlock();
            }
        }
    }
}
