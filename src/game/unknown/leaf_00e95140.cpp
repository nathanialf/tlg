/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_loader013b7c50.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"

/* derived name: 1 when the loader's threads are to end (FUN_00e95a80 sets
 * it, 0xe95aa2, then waits for them). volatile: another thread sets it */
extern volatile int D_5a8d7fc;

/* derived names: drops the references the calling thread kept since its
 * list held mark of them (0xcbd3a0, not written) */
void FUN_00cbd3a0(Object05945a38 *owner, unsigned mark);

/* derived name: calls the functions of the loader's finished requests
 * (0xe96190, not written) */
void FUN_00e96190(Loader013b7c50 *loader);

/* derived name: a request served: the object of its name found or loaded,
 * then the request's function called here and the request freed or, for one
 * that asks so, the request handed to the third ring. A function of its own,
 * given the request: the freed request's name is not cleared (0xe959bd),
 * where FUN_00e95a80, which frees what pop() left it in its own frame, does
 * (0xe95d6f). */
inline void Loader013b7c50::serve(Request00e96620 *request)
{
    Object016b9108 *found = 0;
    if (!request->unknown1c)
        FUN_00d44120(D_5938c40->unknown38, &found, request->name, 0);
    request->object.set(found);
    if (request->done) {
        if (request->unknown18) {
            request->done(request->object.get(), request->argument, request->name);
            delete request;
            FUN_00cbd3a0(D_5945a38, 0);
        } else {
            FUN_00cbd3a0(D_5945a38, 0);
            ring.push(request);
        }
    } else {
        delete request;
        FUN_00cbd3a0(D_5945a38, 0);
    }
}

/* derived name: the body of the loader's threads. Each marks itself as one
 * that may use every object and leaves the destroying to others, makes its
 * list of kept references, and takes the requests out of one queue, the
 * first thread out of the second one: the object of the request's name is
 * found or loaded, the request's function called here or, for a request that
 * asks so, handed to the third ring. While the resource manager's flag 1 is
 * set it only sleeps. Signals the loader's flag when it ends.
 * A member of the loader: the queues are reached from it in one address with
 * their number and place (`lea rcx, [rcx + rdx]; mov rbx, [rcx + rax*8 +
 * 0x38]`, 0xe95617), which the thread's untyped argument does not give. */
inline void Loader013b7c50::run()
{
    const int number = __sync_fetch_and_add(&started, 1);
    D_16dc098 = true;
    D_16dc088 = false;
    D_16dc0a0 = new Array01343a80<Ref00503fb0<Object016b9108>>;
    const int index = number == 0;
    Queue013b7c50 &queue = queues[index];
    __sync_fetch_and_sub(&busy, 1);
    do {
        int sleeps = 0;
        int away = 0;
        while ((D_5938c40->unknown38->flags & 1) && !D_5a8d7fc) {
            sleepMicroseconds(50000);
            if (++sleeps == 7) {
                away = 1;
                __sync_fetch_and_add(&busy, 1);
            }
        }
        if (away)
            __sync_fetch_and_sub(&busy, 1);
        if (queue.empty()) {
            sceKernelWaitSema(semaphores[index].handle, 1, 0);
        } else {
            lock12068.lockWrite();
            lock12068.unlockWrite();
            __sync_fetch_and_add(&busy, 1);
            Request00e96620 *request = 0;
            if (!queue.pop(request)) {
                serve(request);
                FUN_00e96190(this);
            }
            __sync_fetch_and_sub(&busy, 1);
        }
    } while (!D_5a8d7fc);
    delete D_16dc0a0;
    D_16dc0a0 = 0;
    sceKernelSetEventFlag(event.handle, 1);
}

/* the threads' entry: the loader is the argument (0xc35c57) */
// NONMATCHING: 532 of 546 instructions, the base's 2,365 bytes and frame (rounds 2278E, 2280E). Left are three orders:
// the spill of `this` (0xe95211) is taken here as soon as it is free, in front of `lea r12` (0xe951f0), where the
// base's waits until the queue's number is spilled (0xe95203); the spill of the address of +0x30 stands behind the
// first decrement there (0xe9521d), in front of it here; `mov r14d, 1` stands in front of the reload for the raise
// after the seventh sleep there (0xe952a0), behind it here. The first and the last are made after allocation.
void FUN_00e95140(void *argument)
{
    static_cast<Loader013b7c50 *>(argument)->run();
}
