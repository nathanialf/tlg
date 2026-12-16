/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_holder01384780.h"
#include "tlg_game_mutex.h"
#include "tlg_game_records0059d280.h"
#include "tlg_libc.h"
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
// NONMATCHING: 99/368 in a mini with leaf_00ebf3f0.cpp (1502 bytes for 1534; round 1776D, four
// compiles). The base's outside the time's arithmetic: the releases, the pops, the record's walk,
// the copy of the top and the worker's wake (the clip's +0x120 read beside its frames puts its
// `lea r15` above the time, as the base). Left, in the function's order: (1) the entry loads the
// node before the value (base: the value first) and keeps the body, not the machine, in a register;
// (2) FUN_013fa6f0's arithmetic (the class of FUN_01475660's note): the base holds, in each arm,
// `1.0; test loops; je; vdivss` and then `test loops; je` around the floor's chain, with
// `end + (floor * length - before)` and `(after - floor * length) + begin` as written; here the
// two choices are selects in the IR (the quotient speculated), their diamonds laid out the other
// way round (`jne` to the quotient: InstCombine turns `!loops ? 1.0f : whole` back, compile 4), and
// Reassociate gives `(end - before) + floor * length` and cancels the begin of the second arm
// (`played - floor * length`). The base's two sums have the end and the begin as the operand of
// the highest rank, above the floor's call: values made after that call when Reassociate ran (a
// call or a load of their own there), merged with the earlier ones later: not reproduced inside
// one unit; (3) the frame's choice: the base selects on the integer side (`vmovd ecx, xmm0; cmove
// ecx, edx` and a 32-bit store), here a branch over the product.
int FUN_0059cc80(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Context016b4560 *context = static_cast<Context016b4560 *>(vm);
    Value59d280 *value = static_cast<Value59d280 *>(arguments->value);
    Node59d280 *node = static_cast<Node59d280 *>(arguments->node);
    Body0059d4e0 *body = context->body;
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
                const int firstSet = clip->first;
                const float played = *now; /* derived name */
                const unsigned flags = clip->flags;
                unsigned first = firstSet < 0 ? 0 : firstSet;
                unsigned last = 0;
                if (frames)
                    last = frames->count - 1;
                if (clip->last >= 0)
                    last = clip->last;
                const float from = (float)first; /* derived name */
                const float to = (float)last;    /* derived name */
                const float length = (to - from) * (1.0f / 30.0f);
                if (length != 0.0f) {
                    const float begin = from * (1.0f / 30.0f);
                    const float end = to * (1.0f / 30.0f);
                    const unsigned loops = flags & 1;
                    if (end > played) {
                        if (begin > played) {
                            const float before = begin - played;
                            const float whole = before / length; /* derived name */
                            const float cycles = !loops ? 1.0f : whole;
                            const float wrapped = end - (before - floorf(cycles) * length);
                            time = !loops ? begin : wrapped;
                        } else {
                            time = played;
                        }
                    } else {
                        const float after = played - begin;
                        const float whole = after / length; /* derived name */
                        const float cycles = !loops ? 1.0f : whole;
                        const float wrapped = begin + (after - floorf(cycles) * length);
                        time = !loops ? end : wrapped;
                    }
                }
            }
            placed.position.frames = frames;
            placed.position.unknown8 = unknown8;
            placed.position.time = time;
            placed.position.frame = frames ? time * 30.0f : 0.0f;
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
    int more = top->unknown0 - 1; /* derived name */
    if (more < 0)
        more = 0;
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
