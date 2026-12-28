/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a77b0.h"

/* derived name: a job (FUN_0020c570) started for each of the sections
 * entered to look for the nearest place about them, under their array's
 * lock; FUN_00207e70 enters one */
// NONMATCHING: 474 bytes for 479, 120 instructions for 121 (round 2912F), with
// func_00a682a0.cpp, leaf_00208ba0.cpp and leaf_00d6b750.cpp in the module. One instruction is missing: the -1 handed to
// FUN_00d6b750 at the job's release (0x133dde0), which that function does not read and the link drops here
// (leaf_00ce5af0.cpp's residual)
void FUN_0133dc50() /* derived name */
{
    D_57c9fa0.lock.lock();
    for (u32 i = 0; i < D_57c9fa0.size(); ++i) {
        Section0020c570 *section = D_57c9fa0.at(i).get();
        JobDescriptor00d680b0 descriptor(FUN_0020c570);
        descriptor.flags = 0x50; /* 0x133dd71 */
        Job00d680b0 *job = FUN_00d680b0(descriptor);
        Object016a77b0 *task = new (job->space()) Object016a77b0(section);
        job->attach(task);
        job->release();
    }
    D_57c9fa0.lock.unlock();
}
