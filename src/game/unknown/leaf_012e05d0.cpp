/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_array.h"
#include "tlg_game_object0098dc40.h"

/* derived name: a 16-bit count other threads raise while they work
 * (tlg_game_object0140c8d0.h) */
extern short D_5823544;

/* derived names: a face and its box, both null when made (one 16-byte
 * zero store) */
struct Pair012e05d0 /* derived name */
{
    Pair012e05d0() : face(0), box(0) {}

    Entry01347230 *face; /* +0x0 */
    Box0098dc40 *box;    /* +0x8 */
};

struct Result012e05d0 /* derived name */
{
    unsigned count;                    /* +0x0 */
    Array05943280<Pair012e05d0> pairs; /* +0x8 */
};

struct Job012e05d0 /* derived name */
{
    u8 unknown0[0x10];
    Object0098dc40 *context; /* +0x10 */
    Result012e05d0 *result;  /* +0x18 */
    Vec4 center;             /* +0x20 */
    Vec4 halfExtents;        /* +0x30 */
};

/* derived names: a job's function (no direct caller), the twin of
 * leaf_010d4760.cpp's FUN_010d4760: with the count at
 * 0x5823544 raised around it, the context and the result emptied, the
 * job's two vectors handed to the context, the context worked by
 * FUN_0098dc40 and FUN_01382430, and the result made one pair per face:
 * the face and the box of the same index (from no boxes, null plus the
 * offset) */
void FUN_012e05d0(Job012e05d0 *job) /* derived name */
{
    __sync_fetch_and_add(&D_5823544, 1);
    Object0098dc40 *context = job->context;
    Result012e05d0 *result = job->result;
    context->hasBox = 0;
    context->boxed = 0;
    context->boxes.removeAll();
    result->count = 0;
    result->pairs.removeAll();
    context->setBox(job->center, job->halfExtents);
    FUN_0098dc40(context, 0);
    FUN_01382430(context);
    const unsigned count = context->faces.size();
    result->count = count;
    result->pairs.resize(count);
    Box0098dc40 *boxes = context->boxes.size() ? context->boxes.begin() : 0;
    for (unsigned i = 0; i < result->count; ++i) {
        result->pairs.at(i).face = &context->faces.at(i);
        result->pairs.at(i).box = boxes++;
    }
    __sync_fetch_and_sub(&D_5823544, 1);
}
