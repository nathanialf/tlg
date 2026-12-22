/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_holder01384780.h"
#include "tlg_game_mutex.h"
#include "tlg_game_records0059d280.h"
#include "tlg_libc.h"
#include "tlg_game_clipposition01475660.h"
#include "tlg_sce_kernel.h"

/* derived names: the worker a call hands its pass to (func_010ef520.cpp's
 * run(): the event flag set for it, the semaphore waited on for its answer,
 * then, under the mutex, the count of the passes asked one less; 0x59d199
 * to 0x59d216) */
extern Holder01384780 D_5823558;
extern Holder013847b0 D_5823568;
extern Mutex013847e0 D_5823570;
extern int D_58235a8;

/* derived names: a call FUN_0059b720 queues with a node and its value (lea
 * at 0x59c508), run on the machine after the objects of the node's first
 * list: the blocks of the value's records released; then, for each of those
 * objects, last first, what it left on the machine taken off (its transform
 * kept in the record, its holder released, its vector and rotation dropped)
 * and each clip of the record placed: the body's entry, the clip's frames,
 * the time in the clip (the entry's time brought into the clip's span,
 * wrapped when the clip loops, else held at its ends: FUN_013fa6f0's
 * arithmetic) and the first records of its limits; then the transform at
 * the machine's top copied into a block of the machine's heap (the thread's
 * when it has none) for the value's object, the worker woken when the value
 * asks, and the machine handed to each object of the node's second list
 * (slot 5). Returns 0. */
// NONMATCHING: 354/368 at the base's 1534 bytes in a mini with clip_time.cpp, wrap_time.cpp and leaf_00ebf3f0.cpp (round
// 2108S). Left, both read on the link's IR (with them changed there every instruction is the base's): (1) the walk's index
// minus one is made between the vector's and the rotation's pops (`lea rdx, [rcx - 1]` at 0x59ce62; here after both);
// (2) the time is stored before its product with 30 is made (0x59cfea, 0x59cff0; here the product comes first).
int FUN_0059cc80(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Context016b4560 *context = static_cast<Context016b4560 *>(vm);
    Body0059d4e0 *body = context->body;
    Value59d280 *value = static_cast<Value59d280 *>(arguments->value);
    Node59d280 *node = static_cast<Node59d280 *>(arguments->node);
    Object59d280 *object = value->object;
    object->clearRecords();
    for (int i = node->count38; i > 0; --i) {
        Transform00c09610 *transform = context->popTransform();
        if (Holder00c09610 *holder = context->popHolder()) {
            FUN_00ebf3f0(holder->block);
            FUN_00ebf3f0(holder);
        }
        context->popVector();
        context->popRotation();
        Record59d280 &record = object->records[i - 1];
        record.block = transform;
        for (unsigned j = 0; j < record.clipCount; ++j) {
            RecordClip59d280 &placed = record.clips[j];
            const int index = record.firstClip + j;
            ClipEntry013fa6f0 *entry = &body->clips.entries[index];
            placed.entry = entry;
            const float *now = entry->time;
            Target0059d4e0 *clip = entry->clip;
            ClipFrames013fa6f0 *frames = clip->frames;
            u8 *unknown8 = clip->unknown120;
            float time = 0.0f;
            if (now) {
                const float played = *now; /* derived name */
                const unsigned flags = clip->flags;
                const int firstSet = clip->first;
                unsigned first = firstSet < 0 ? 0 : firstSet;
                unsigned last = 0;
                if (frames)
                    last = frames->count - 1;
                if (clip->last >= 0)
                    last = clip->last;
                time = timeInSpan(played, first, last, flags & 1);
            }
            placed.position.frames = frames;
            placed.position.unknown8 = unknown8;
            placed.position.at = ClipTime013fa6f0(time, frames ? time * 30.0f : 0.0f);
            placed.records.limits = 0;
            placed.records.second = 0;
            if (clip) {
                placed.records.limits = clip->firstLimits();
                placed.records.second = clip->firstSecond();
            }
        }
    }
    value->object->clearBlock();
    Owner05943280 *heap = context->heap18;
    Transform00c09610 *top = context->topTransform();
    const int others = top->unknown0 - 1;     /* derived name */
    const int more = others > 0 ? others : 0; /* derived name */
    const unsigned size = more * 64 + 0x50;
    void *copy = heap ? heap->slot4(size, 16, 1) : allocateBlock(size, 16);
    memcpy(copy, top, size);
    value->object->block = static_cast<Transform00c09610 *>(copy);
    if (value->unknown10) {
        if (value->unknown14) {
            scePthreadSelf(); /* asked before the flag and not kept (0x59d199) */
            sceKernelSetEventFlag(D_5823558.handle, 1);
            sceKernelWaitSema(D_5823568.handle, 1, 0);
            {
                MutexLock013847e0 lock(D_5823570);
                --D_58235a8;
            }
        }
        value->unknown10 = 0;
        value->unknown14 = 0;
    }
    const int count = node->count;
    for (int i = 0; i < count; ++i)
        node->entries[i]->slot5(context);
    return 0;
}
