/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_stacks00c09610.h"
#include "tlg_types.h"

/* derived names: what a step of the queue below runs for: its length at
 * +0x60 */
struct Step00c10700 { /* derived name */
    u8 unknown0[0x60];
    float length; /* +0x60 */
};

/* derived names: what may stand over a step: its own length at +0x48, used
 * when it is not negative */
struct Override00c10700 { /* derived name */
    u8 unknown0[0x48];
    float length; /* +0x48 */
};

/* derived names: a queue of sixteen steps in four parallel rings (the
 * steps at +0x0, what stands over them at +0x80, a third ring at +0x100 and
 * the time spent in each at +0x180), the first index at +0x1c0 and the last
 * at +0x1c4, both taken modulo 16; it is empty when the last is the index
 * at +0x1d0 (FUN_00c11310 tests it before its own copies). FUN_00c11310
 * clears +0x1c0 to +0x1d5 together. */
struct Queue00c10700 { /* derived name */

    enum { SIZE = 16 };

    /* nothing is queued */
    bool isEmpty() const
    {
        return last == empty;
    }

    Step00c10700 *steps[SIZE];         /* +0x0 */
    Override00c10700 *overrides[SIZE]; /* +0x80 */
    void *unknown100[SIZE];            /* +0x100 */
    float times[SIZE];                 /* +0x180 */
    unsigned first;                    /* +0x1c0 */
    unsigned last;                     /* +0x1c4 */
    u8 unknown1c8[0x8];
    unsigned empty; /* +0x1d0 */
};

/* derived names: the steps queued after the first advanced by the
 * machine's step (+0xc): each one's length (its override's when that is
 * not negative), its fraction done up to 1, and whether it is done, written
 * to the three arrays at the step's index; the times written back to the
 * queue. Called by FUN_005897a0 and FUN_00c11310. */
// NONMATCHING: 10/124, 494 bytes for 505 (round 1187D, two compiles): the base tests empty first
// and takes the first index in each arm, copies the overrides with a counter from 0 (the steps and
// the times by index), keeps the override's select (`vcmpless; vblendvps`, this build a branch here,
// a select with `if (override >= 0) length = override` at 18/130) and selects done after the
// division's branch (`setae; cmovbe` against 1); the loops' shape is the lead
void FUN_00c10700(Stacks00c09610 *machine, Queue00c10700 *queue, float *lengths, float *fractions,
                  int *done) /* derived name */
{
    Step00c10700 *steps[Queue00c10700::SIZE];
    Override00c10700 *overrides[Queue00c10700::SIZE];
    float times[Queue00c10700::SIZE];
    const unsigned first = queue->first;
    const unsigned end = queue->last + 1;
    unsigned count = 0;
    if (!queue->isEmpty()) {
        for (unsigned i = first; i < end; ++i)
            steps[i - first] = queue->steps[i % Queue00c10700::SIZE];
        for (unsigned i = first; i < end; ++i)
            overrides[i - first] = queue->overrides[i % Queue00c10700::SIZE];
        count = end - first;
    }
    for (unsigned i = first; i < end; ++i)
        times[i - first] = queue->times[i % Queue00c10700::SIZE];
    for (unsigned i = 1; i < count; ++i) {
        const float override = overrides[i] ? overrides[i]->length : -1.0f;
        const float length = override >= 0.0f ? override : steps[i]->length;
        times[i] = machine->step + times[i];
        lengths[i] = length;
        const float fraction = length > 0.0f ? times[i] / length : 1.0f;
        done[i] = times[i] >= length || !(length > 0.0f);
        fractions[i] = fraction < 1.0f ? fraction : 1.0f;
    }
    for (unsigned i = queue->first; i < queue->last + 1; ++i)
        queue->times[i % Queue00c10700::SIZE] = times[i - queue->first];
}
