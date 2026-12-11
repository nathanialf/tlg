/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_kernel.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndxs_file.h"
#include "tlg_types.h"

int FUN_00f19900(int code, const char *function, int line, const char *format, ...);
int FUN_00f19b50(SndxsFile00f199e0 *file, int kind); /* derived name */
int FUN_00f19dd0(u32 handle);                        /* derived name */

/* FUN_00f195d0 (sndxs_file_instance.c by its neighbours and its logger): every open file
 * closed. The handles are copied out of the open files' list under the list's lock, from the
 * last link back; then each file is sent its closing request by its type (8 for the type 1, 1
 * for the type 0; the report names "Close"), its requests are waited out on its event and the
 * file is closed. */
// NONMATCHING: 831 bytes for 815, every call, constant and loop the base's (round 1753E, four
// compiles). Two things are left. (1) The list lock's loop: the base keeps it unrotated (one
// `lock cmpxchg` entered by a jump, `inc [rbp-0x34]` at the loop's top, 0xf19627 to 0xf1963e);
// this build rotates it (a second exchange): FUN_00f19dd0's class (leaf_00f19fc0.cpp), a global
// lock word. (2) The wait's timeout shares the slot of the counts ([rbp-0x34]) in the base and has
// its own here (frame 0x38 for 0x28): in the base its lifetime ends before the file's release
// after the wait. With the wait alone in an `if (busy)` block (a flag, one release) the frame is
// the base's but the release is no longer made twice (791 bytes); the base has both, so the wait
// stood in a scope of its own that the release is outside of: not found in a form a developer
// would write without a function for it.
void FUN_00f195d0() /* derived name */
{
    const u32 capacity = D_5ace4e0;
    u32 handles[capacity];
    u32 count = 0;
    sndxSpinLock(&D_5ace4a0);
    SndxsFile00f199e0 *listed;
    for (SndxsFileLink *link = D_5ace4a8.prev; (listed = link->file) != 0;
         link = listed->link.prev) {
        if (count < capacity)
            handles[count] = listed->handle;
        ++count;
    }
    sndxSpinUnlock(&D_5ace4a0);
    for (u32 i = 0; i != count; ++i) {
        const u32 handle = handles[i];
        SndxsFile00f199e0 *file = FUN_00f199e0(handle, "Close");
        if (!file)
            continue;
        int result;
        switch (file->unknown444) {
        case 0:
            result = FUN_00f19b50(file, 1);
            break;
        case 1:
            result = FUN_00f19b50(file, 8);
            break;
        default:
            result =
                FUN_00f19900(-1, 0, 1024, "Unknown file instance type (%d)\n", file->unknown444);
            break;
        }
        if (result < 0) {
            file->release();
            continue;
        }
        for (;;) {
            SndxsFile00f199e0 *waited = FUN_00f199e0(handle, 0);
            if (!waited)
                break;
            if ((waited->requests & 0xffffff) == 0) {
                waited->release();
                break;
            }
            unsigned int timeout = 1000000;
            sceKernelWaitEventFlag(waited->event, 1, 0x11, 0, &timeout);
            waited->release();
        }
        file->release();
        FUN_00f19dd0(handle);
    }
}
