/* src/include/tlg_game_creation.h: the lock the creators of the registry's
 * classes take before they construct an object (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CREATION_H
#define TLG_GAME_CREATION_H

#include "tlg_game_node.h"
#include "tlg_sce_kernel.h"

/* derived name: the calling thread's event queue (tp -40, the thread-local the GOT
 * slot at 0x16d80f8 names): a creator that finds the lock taken arms a
 * 100000 ns timer on it and waits for the event (0x218929 to 0x21898a). */
extern __thread SceKernelEqueue D_16dc0a8;

/* derived name: a short wait for a lock another thread holds: a 100000 ns
 * timer on the thread's queue and a wait for its event, or, where the timer
 * cannot be armed, a sleep of one microsecond (Lock059458a4::lock's wait;
 * the name buckets' lock, tlg_game_namebuckets.h, and the reader count's
 * writer wait with it) */
inline void waitForLock() /* derived name */
{
    SceKernelTimespec time;
    time.tv_sec = 0;
    time.tv_nsec = 100000;
    SceKernelUseconds timeout = 1;
    SceKernelEqueue queue = D_16dc0a8;
    if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
        SceKernelEvent event;
        int count = 0;
        sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
    } else {
        sceKernelUsleep(1);
    }
}

/* derived name: the calling thread put to sleep for a number of
 * microseconds: a timer on the thread's queue of that time, at most
 * 999999, and 100 microseconds where it is shorter than that, and a wait
 * for its event with the full time as the timeout, or a plain sleep where
 * the timer cannot be armed (0x1339457 to 0x13394d7: `cmp ebx, 0xf423f;
 * cmovbe` and `cmp ebx, 0x64; cmovae`); Lock059458a4::lock's wait is
 * this with 1 (a 100000 ns timer, a timeout of 1, a sleep of 1) */
inline void sleepMicroseconds(unsigned microseconds) /* derived name */
{
    SceKernelTimespec time;
    time.tv_sec = 0;
    const unsigned timer = microseconds > 999999 ? 999999 : microseconds;
    time.tv_nsec = microseconds < 100 ? 100000 : timer * 1000;
    SceKernelUseconds timeout = microseconds;
    SceKernelEqueue queue = D_16dc0a8;
    if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
        SceKernelEvent event;
        int count = 0;
        sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
    } else {
        sceKernelUsleep(microseconds);
    }
}

/* the reader count taken as the writer (tlg_game_readlock.h) */
inline void ReadLock01331c10::lockWrite()
{
    while (tryLock(&count, 0x10000) != 0)
        waitForLock();
}

inline void ReadLock01331c10::unlockWrite()
{
    int held;
    do
        held = count;
    while (compareAndSwap(&count, held, 0) != held);
}

/* derived names: the spin lock at 0x59458a4 (2,118 sites name it). A
 * creator takes it after allocating the object (`xor eax, eax; lock
 * cmpxchg [0x59458a4], r13d` with r13d 1, at 0x2188e9) and
 * Object016b9108's constructor releases it. The same lock, with the same
 * wait, is a member of other objects (the word after an array's fields at
 * 0x81a961, 0x9f5a31 and 0x1331d51). */
class Lock059458a4 /* derived name */
{
  public:
    /* made free: a store to the volatile word, never merged with the stores
     * around it: where a class holds two arrays with a lock each, the first's
     * word stays a store of its own before the second's fields are cleared
     * (0x995609: `mov dword [r15+0x3c], 0` then `vmovdqu [r15+0x40], xmm0`;
     * a plain zero store there joins the zero stores after it in one 20-byte
     * clear), and the lock of a local array whose other fields live in
     * registers is still stored (FUN_00c14850: `mov dword [rbp-0x34], 0`,
     * the array's block in r15; an atomic release store to a local is
     * promoted away by SROA, PromoteMemoryToRegister.cpp:68 of 3.7.1, a
     * volatile one is not) */
    Lock059458a4() : locked(0) {}

    /* takes the lock: while another thread holds it, a 100000 ns timer on
     * the thread's queue and a wait for one event with a timeout of 1, or,
     * where the timer cannot be armed, a sleep of one microsecond; the
     * timeout is set before the time, as FUN_00d6b600 writes its own wait
     * (0xa50b60: `mov dword [rbp-0x44], 1` before the time's reload; the
     * same word locked at 0x214c79 and 0x215259 shows both orders, so the
     * order the base keeps is the schedulers') */
    void lock()
    {
        while (tryLock(&locked, 1) != 0) {
            SceKernelTimespec time;
            SceKernelUseconds timeout = 1;
            time.tv_sec = 0;
            time.tv_nsec = 100000;
            SceKernelEqueue queue = D_16dc0a8;
            if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
                SceKernelEvent event;
                int count = 0;
                sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
            } else {
                sceKernelUsleep(1);
            }
        }
    }

    /* gives the lock back: the word exchanged back to 0, the result not
     * read (`xor ecx, ecx; mov eax, 1; lock cmpxchg [r13], ecx` at 0x81aab0) */
    void unlock()
    {
        compareAndSwap(&locked, 1, 0);
    }

  private:
    /* +0x0: 1 while a thread holds it; volatile: other threads take it and
     * give it back */
    volatile int locked;
};

extern Lock059458a4 D_59458a4;

/* derived name: the type a creator leaves for Object016b9108's
 * constructor, which takes it as the object's type (+0x18) and clears it
 * and the lock (`mov rax, [0x57ca3d0]; mov [0x59458a8], rax` at 0x2189a0;
 * the constructor's `mov r15, [0x59458a8]` at 0xcb6375 and `mov [rbx+0x18],
 * r15` at 0xcb63d8): the record is the type itself */
typedef Type00503fb0 Type059458a8;
extern Type059458a8 *D_59458a8;

#endif
