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
// NONMATCHING: 289 bytes for 294, 74 of 75 aligned with leaf_00d6b750.cpp in the mini,
// where the link drops the unread -1 for FUN_00d6b750
// (0x8f29ff). Left beside it: the release's -1 in edx, the base's ecx (0x8f29d5; leaf_00ce5af0.cpp's residual)
void Object016b06b0::slot14()
{
    Object016b54b8 *object = held40.get();
    if (!object || !object->unknown50 || !object->unknown30 || !object->unknown54 ||
        !object->unknown58)
        return;
    const State008f2900 *state = static_cast<const State008f2900 *>(slot6());
    if (!state || state->mode != 1)
        return;
    JobDescriptor00d680b0 descriptor;
    descriptor.flags = 0x21;
    descriptor.function = FUN_008f3ab0;
    object = held40.get();
    float *result = &maxSimHeight;
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object016b0888 *task = new (job->space()) Object016b0888(object, result);
    job->attach(task);
    job->release();
}
