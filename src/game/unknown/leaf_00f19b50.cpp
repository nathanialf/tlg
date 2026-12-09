/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_kernel.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndxs_file.h"
#include "tlg_types.h"

int FUN_00f19900(int code, const char *function, int line, const char *format, ...);
int FUN_00f1a200(int code, int, int line, const char *format, ...);

/* derived name: a request of the first kind posted for `file`: one request more under way (-9
 * for a file that is closing; kind 1 marks it closing), then the request, filled from the file,
 * is put in the queue of the file's priority of its worker (-7 for a worker or a priority out
 * of range): a free place waited for, the request written under the worker's mutex with
 * FUN_00f19fc0 to end it, and the worker woken */
// NONMATCHING: FUN_00f19b50 (round 1700E, 2 minis + 2 diagnostics; mini with leaf_00f1a200.cpp,
// leaf_00f19900.cpp and leaf_00f19fc0.cpp): 705 bytes for 631; every store, call and constant is
// the base's (the queue's write under the mutex equal instruction for instruction). Two things
// are left. (1) The first loop: the base keeps `cmp ebx, 1; jne` round the `or` INSIDE the loop
// (0xf19b8e); the build's unit pipeline copies the loop on it (D92: a branch on a whole invariant
// condition; `.split.us` in the machine dump). (2) The four addresses of the request (+0x2c,
// +0x430, +0x438, +0x458): the base forms them BEFORE the second loop and spills them (0xf19c39
// to 0xf19c5e), the build forms them after it. Reading: the function is two source files' code
// (read from the bytes: the closing file is reported through FUN_00f19900, sndxs_file_instance.c's
// logger, line 832; the worker and the priority through FUN_00f1a200, sndxs_file_request.c's,
// lines 564 and 565, its ONE call site in the executable): the posting half (the two range
// tests, the count of posts, the queue's write) is a function of sndxs_file_request.c that the
// link put in line here, so the request's loads and addresses, made before the call, sink no
// further than the second loop's head. That explains (2); written so (a second unit holding the
// posting function) a mini does not inline it (320 bytes: the mini keeps the symbol), so it is
// not measured, and one call site is not the brief's two. (1) is not explained by it: the kind
// is this function's own argument either way; the loop left whole under D92's rule points at the
// pass's budget in sndxs_file_instance.c as a unit (the functions before it), not at the source.
int FUN_00f19b50(SndxsFile00f199e0 *file, int kind) /* derived name */
{
    /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
    volatile s32 posted;
    /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
    volatile s32 nextPosted;
    /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (tlg_sndx_lock.h) */
    volatile s32 next;
    do {
        const s32 count = file->requests;
        current = count;
        if (count < 0)
            return FUN_00f19900(-9, 0, 832, "Invalid file handle (%X)\n", file->handle);
        next = current + 1;
        if (kind == 1)
            next |= 0x80000000;
    } while (sndxCompareAndSwap(&file->requests, current, next) != current);
    const u32 worker = file->worker;
    if (worker >= D_5ace500)
        return FUN_00f1a200(-7, 0, 564, "Invalid file queue ID (%d)\n", worker);
    const u32 priority = file->priority;
    if (priority >= 3)
        return FUN_00f1a200(-7, 0, 565, "Invalid file priority (%d)\n", priority);
    Request00f19fc0 request;
    request.kind = kind;
    request.unknown1 = file->unknown447;
    request.unknown8 = file->unknown2c;
    request.unknown10 = file->unknown440;
    request.flags = 0;
    request.unknown18 = file->unknown430;
    request.unknown20 = file->unknown438;
    request.unknown28 = 0;
    request.unknown30 = 0;
    request.size = 0;
    request.unknown40 = 0;
    request.unknown48 = file->unknown458;
    do {
        posted = D_5ace508;
        nextPosted = posted + 1;
    } while (sndxCompareAndSwap(&D_5ace508, posted, nextPosted) != posted);
    SndxsWorker00f19b50 *server = &D_5ace4f8[worker]; /* derived name */
    SndxsQueue00f19b50 *queue = &server->queues[priority];
    sceKernelWaitSema(queue->places, 1, 0);
    scePthreadMutexLock(&server->mutex);
    SndxsCommand00f19b50 *command = &queue->commands[queue->write];
    command->state = 1;
    command->request = request;
    command->file = file;
    command->ended = FUN_00f19fc0;
    queue->write = (queue->write + 1) % D_5ace504;
    ++queue->count;
    scePthreadMutexUnlock(&server->mutex);
    sceKernelSignalSema(server->wake, 1);
    return 0;
}
