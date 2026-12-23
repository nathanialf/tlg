/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_loader013b7c50.h"

/* derived names: a request for the resource a name names: made, put in the
 * loader's first or second queue under the loader's lock, and that queue's
 * thread woken; returns the request. */
// NONMATCHING: 766 bytes for 762, 2 compiles (round 2160C): every operation and the frame are the base's; what is
// left is where values live: the loader is kept in r12 to the first exchange and then stored to its slot in the
// base (0xe96638, 0xe966c8), stored at once here; the request moves from rax to rbx after three of its stores
// (0xe96677), at once here; its reload to r15 at the queue's test (0xe96899). With the loader untyped the queues'
// +0x38 becomes a value of its own (64/184), so the base's parameter is typed.
Request00e96620 *FUN_00e96620(Loader013b7c50 *loader, const Name &name, RequestDone00e96620 done,
                              void *argument, int unknown, int second) /* derived name */
{
    Request00e96620 *request = new Request00e96620(name, done, argument, unknown);
    loader->lock.lock();
    const int index = second != 0;
    loader->queues[index].push(request);
    sceKernelSignalSema(loader->semaphores[index].handle, 1);
    loader->lock.unlock();
    return request;
}
