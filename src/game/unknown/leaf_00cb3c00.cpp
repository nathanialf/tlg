/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_job00d680b0.h"

/* derived names: the object FUN_00cb3c00 hands a job: an int at +0x50 it
 * tests; the rest is read by the job's function (FUN_00cb4350) */
struct Object00cb3c00 { /* derived name */
    u8 unknown0[0x50];
    int unknown50; /* +0x50 */
};

/* derived names: the task of the job FUN_00cb3c00 makes (vtable 0x16d1770:
 * the folded empty destructors 0x1af750 and 0x21a00); FUN_00cb4350 reads the
 * object at +0x10 and the float at +0x18 */
class Task00cb3c00 : public JobTask00d680b0 /* derived name */
{
  public:
    Task00cb3c00(Object00cb3c00 *object, float value) : object(object), value(value) {}

    Object00cb3c00 *object; /* +0x10 */
    float value;            /* +0x18 */
};

void FUN_00cb4350(JobTask00d680b0 *task); /* derived name; not written */

/* derived name: with the object's +0x50 set, a job (flags 0x20) that runs
 * FUN_00cb4350 on the object with the value */
// NONMATCHING: 48/58, same size. Residual: the group's ids load +0x1c first (open, tlg_game_job00d680b0.h); the function's address is formed after the zero store (here a GOT
// load before the float's spill: FUN_00cb4350 has no body; leaf_00ce5af0.cpp's equal form in a mini with its job
// function's unit), and the release's -1: the base keeps ecx, this build's post-RA critical anti-dependency breaker (CriticalAntiDepBreaker, the mov's anti edge on the store of rcx is the critical step) renames it to edx
void FUN_00cb3c00(Object00cb3c00 *object, float value) /* derived name */
{
    if (!object->unknown50)
        return;
    Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(FUN_00cb4350, 0x20));
    Task00cb3c00 *task = new (job->space()) Task00cb3c00(object, value);
    job->attach(task);
    job->release();
}
