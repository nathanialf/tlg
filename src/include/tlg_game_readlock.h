/* src/include/tlg_game_readlock.h: the reader count FUN_01331c10 takes
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_READLOCK_H
#define TLG_GAME_READLOCK_H

/* derived names: a count of readers that a writer holds by storing 0x10000
 * in it (the node's destructor, `lock cmpxchg [rbx+0x30], 0x10000` at
 * 0xc555ba). FUN_01331c10 takes a reader's place in it (a compare-and-swap
 * loop: `mov; lock cmpxchg; cmove; cmp`) and is given the lock itself, so
 * the drop, an atomic decrement of the count, forms the count's address
 * apart from the address the call was given: the base's releases fold it
 * (`lock dec dword ptr [r14 + 0x30]` at 0x61bf88, after `lea rdi, [r14 +
 * 0x30]` for the call; round 569D: 758 such sites against 110 where the
 * drop reuses the call's address, Object016b85e0::findComponent's) */
struct ReadLock01331c10 { /* derived name */

    /* free from the start: the heap table's lock is a global whose file
     * stores its 0 when it is initialised (`mov dword [0x5945290], 0` at
     * 0xca23bf), as the entity's constructor does at +0x30 */
    ReadLock01331c10() : count(0) {}

    /* volatile: readers and writers on other threads change it under lock
     * prefixes (`lock cmpxchg` at 0xc555ba, 0x1331c3c, 0xb45334, 0xe87b44,
     * 0xce1674; `lock dec` at 0x61bf88, 0x20d9f0, 0x134a3a0, 0xca28db,
     * 0x75f36f, 0xd8fe94, 0x5026dc), and the plain accesses are each their
     * own load or store: the compare-and-swap loops' reload per pass
     * (0xb45330, 0xe87b40, 0xce1670) and the entity constructor's zero, a
     * dword of its own beside its neighbours' (+0x30 in FUN_00c55320) */
    volatile int count;

    /* the lock taken as the writer: 0 exchanged for 0x10000, waiting while
     * readers or another writer hold it (`mov r13d, 0x10000; xor eax, eax;
     * lock cmpxchg [r14+0x30], r13d; pushfq` and the creation lock's wait,
     * 0x8e1d57 to 0x8e1e0c, 0xc5508d, 0x139fb9a); given back by
     * compare-and-swap of the word read for 0 until it holds (`mov ecx,
     * [r12]; xor edx, edx; mov eax, ecx; lock cmpxchg [r12], edx; cmove;
     * cmp; jne` at 0x8e1ef0, 0xc55250). Both defined in
     * tlg_game_creation.h, beside the wait */
    void lockWrite();   /* derived name */
    void unlockWrite(); /* derived name */
};

void FUN_01331c10(ReadLock01331c10 *lock); /* derived name: the lock taken as a reader */

#endif
