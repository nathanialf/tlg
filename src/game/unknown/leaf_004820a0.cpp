/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9ed0.h"

void FUN_004a2de0(Object016a9ed0 *task); /* derived name; not written */

/* derived name: a job of FUN_004a2de0 made for the object and the value */
// NONMATCHING: 204 bytes for 209, 53 of 55 aligned with leaf_00d6b750.cpp in the mini,
// where the link drops the unread -1 for FUN_00d6b750.
// Left beside it: the job function's address, formed before the float's spill (the base forms it after the zero
// vector, 0x4820c2; FUN_004a2de0, 2.7 KB, has no body yet), and the release's -1 in edx, the base's ecx (0x482122;
// leaf_00ce5af0.cpp's residual)
void FUN_004820a0(Object004820a0 *object, float value) /* derived name */
{
    Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(FUN_004a2de0));
    Object016a9ed0 *task = new (job->space()) Object016a9ed0(object, value);
    job->attach(task);
    job->release();
}
