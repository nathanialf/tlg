/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndxs_file.h"
#include "tlg_types.h"

/* derived names: a request of a sound file (sndxs_file_request.c): its kind first, a flag
 * byte at +0x15 and the bytes it moves at +0x38 */
struct Request00f19fc0 { /* derived name */
    u8 kind;             /* +0x0: 3 a read; 1 and 8 end the file when flagged */
    u8 unknown1[0x14];
    u8 flags; /* +0x15: bit 0, the file ends with it */
    u8 unknown16[0x22];
    u64 size; /* +0x38 */
};

/* derived name: the file of `handle` closed: -9 when the handle names no open file, -7 when it
 * is closing already; else marked closing, its event set until its other users have left, the
 * event deleted and cleared, the file no longer open and put first on the free files' list */
// NONMATCHING: 545 bytes against 495 (2 compiles): everything up to the event's clearing is the
// base's; the base keeps the free list's lock loop unrotated (one `lock cmpxchg`, entered by a jump,
// the count of tries raised at the loop's top), the build rotates it (a second exchange before the
// loop), which costs a register (r13) and the list's stores take other bases: the class of
// FUN_00ee7a90 (leaf_00ee7a90.cpp), a global lock word
int FUN_00f19dd0(u32 handle) /* derived name */
{
    SndxsFile00f199e0 *file = FUN_00f199e0(handle, 0);
    if (!file)
        return -9;
    const bool closing = file->markClosing();
    file->release();
    if (!closing)
        return -7;
    while (file->currentUsers() & 0x7fffffff) {
        sceKernelSetEventFlag(file->event, 1);
        sceKernelUsleep(1000);
    }
    sceKernelDeleteEventFlag(file->event);
    clearMemory(&file->event, sizeof(file->event));
    file->open = 0;
    sndxSpinLock(&D_5ace4a0);
    file->link.remove();
    file->link.insertAfter(&D_5ace4c0);
    sndxSpinUnlock(&D_5ace4a0);
    return 0;
}

/* derived name: a request of `file` ended with `result`: the file held for the time, one
 * request less, a failure's code kept, a read's bytes moved from pending to done, the file's
 * event set, and the file closed when the request asked for it */
void FUN_00f19fc0(SndxsFile00f199e0 *file, const Request00f19fc0 *request,
                  int result) /* derived name */
{
    const u32 handle = file->handle;
    FUN_00f199e0(handle, 0);
    /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
    volatile s32 next;
    do {
        current = file->requests;
        next = ((current & 0x7fffffff) - 1) | (current & 0x80000000);
    } while (sndxCompareAndSwap(&file->requests, current, next) != current);
    if (result < 0)
        file->error = result;
    if (request->kind == 3) {
        sndxSpinLock(&file->lock);
        const u64 size = request->size;
        file->pending -= size;
        file->done += size;
        file->read += size;
        sndxSpinUnlock(&file->lock);
    }
    sceKernelSetEventFlag(file->event, 1);
    if ((request->flags & 1) && (request->kind == 8 || request->kind == 1)) {
        file->release();
        FUN_00f19dd0(handle);
    } else {
        file->release();
    }
}
