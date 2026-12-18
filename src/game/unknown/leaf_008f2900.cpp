/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_job00d680b0.h"
#include "tlg_game_object016b0888.h"
#include "tlg_game_object016b06b0.h"
#include "tlg_types.h"

/* derived names: what slot 6 answers, seen from here: a word at +0x40,
 * 1 when the grid's value is wanted */
struct State008f2900 { /* derived name */
    u8 unknown0[0x40];
    int mode; /* +0x40 */
};

/* derived name: slot 14: when the object at +0x40 has its grid (every
 * word tested nonzero) and slot 6's state is in mode 1, a job of
 * FUN_008f3ab0 (flags 0x21) puts the grid's largest value in +0xc4 */
// NONMATCHING: 67/76 in a mini with leaf_008f3ab0.cpp and leaf_008f3b40.cpp (single-unit the function's
// address is loaded first): the descriptor's stores, flags then the 16-byte zero against the base's zero then
// flags (0x8f297e); attach()'s loads were +0x1c first before round 1674E (the ids are volatile now: the base's order); the release's -1 in edx against
// ecx (0x8f29d5).
void Object016b06b0::slot14()
{
    Object008f3ab0 *object = held40.get();
    if (!object || !object->unknown50 || !object->unknown30 || !object->width || !object->height)
        return;
    const State008f2900 *state = static_cast<const State008f2900 *>(slot6());
    if (!state || state->mode != 1)
        return;
    const JobDescriptor00d680b0 descriptor(FUN_008f3ab0, 0x21);
    object = held40.get();
    float *result = &maxSimHeight;
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object016b0888 *task = new (job->space()) Object016b0888(object, result);
    job->attach(task);
    job->release();
}
