/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9ed0.h"

void FUN_004a2de0(Object016a9ed0 *task); /* derived name; not written */

/* derived name: a job of FUN_004a2de0 made for the object and the value */
// NONMATCHING: 48/56 single-unit at 209 bytes of 209 (round 1677E, 1 compile): the only lines are the place of
// the job function's address (`lea rcx, [rip + ...]` before the float's spill; the base forms it after the zero
// vector, 0x4820c2). With a body for FUN_004a2de0 in the module (a throwaway unit in a mini, removed) the
// address is the base's and 53/56 remain: the release's -1 in edx where the base keeps ecx (0x482122), the
// post-RA anti-dependency breaker's rename of leaf_00cb3c00.cpp's class. So two blockers: FUN_004a2de0
// (2.7 KB, not written) in the module, and that class's region-wide decision.
void FUN_004820a0(Object004820a0 *object, float value) /* derived name */
{
    Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(FUN_004a2de0, 0));
    Object016a9ed0 *task = new (job->space()) Object016a9ed0(object, value);
    job->attach(task);
    job->release();
}
