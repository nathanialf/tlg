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
// NONMATCHING: 214 bytes for 219, 52 of 57 aligned, with leaf_00d6b750.cpp in the mini, where the link drops the
// unread -1 for FUN_00d6b750. Round 2420E: 97 of the base's 99 calls pass the -1; the two in the callee's own
// neighbourhood (0xd6bb20, 0xd6da20) set nothing: the argument is dead and was dropped where the body was seen,
// so the callers elsewhere did not see it (inferred: FUN_00d6b750's unit stood outside their link). An argument
// the body hands on is refuted by those two calls.
// Beside it two residuals, neither a source question: (1) the function's address is
// formed after the zero store (here a GOT load before the float's spill: FUN_00cb4350, 3.8 KB, has no body;
// leaf_00ce5af0.cpp's equal form in a mini with its job function's unit); (2) the release's -1: the base keeps
// ecx, this build's post-RA critical anti-dependency breaker (CriticalAntiDepBreaker, the mov's anti edge on the
// store of rcx is the critical step) renames it to edx. Measured (round 1674E): the unit's link bitcode through
// the code generator with -break-anti-dependencies=none has the base's three lines here (a classifier, not a
// flag: FUN_00845780's base shows one rename taken, 0x84583d, and this one not, 0x845867)
void FUN_00cb3c00(Object00cb3c00 *object, float value) /* derived name */
{
    if (!object->unknown50)
        return;
    JobDescriptor00d680b0 descriptor(FUN_00cb4350);
    descriptor.flags = 0x20;
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Task00cb3c00 *task = new (job->space()) Task00cb3c00(object, value);
    job->attach(task);
    job->release();
}
