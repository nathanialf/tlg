/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_namebuckets.h"

/* derived names: the arena's books (the arena is the 64 MiB from the name
 * table at 0x17ac870, kept in pages of 512 bytes, sixteen slots of 32 bytes
 * each): the lock a free or an allocation holds while it changes them (a
 * 16-bit word other threads wait on, so read as volatile), each page's slots
 * in use as one bit each, and for each size of free run a list of the pages
 * whose largest free run is that size: the first page of each list and each
 * page's next */
extern volatile u16 D_5989ac4;
extern u16 D_175ec90[];
/* the run lists are shared by every thread that allocates or frees a name,
 * read as volatile: every read of a link is its own load (the allocation
 * reads a list's first page twice running at 0xd67460 and 0xd67495, this
 * walk re-reads each link at 0xd67a70) */
extern volatile u32 D_16dec70[]; /* volatile: shared between threads, as above */
extern volatile u32 D_16dec90[]; /* volatile: shared between threads, as above */

/* derived name: the size of a page's largest free run of slots aligned to
 * its size, as a power of two: 4 for an empty page, 3 for eight slots, down
 * to 0 for one, -1 for a full page */
static int freeRun(u16 used) /* derived name */
{
    if (used == 0xffff)
        return -1;
    if (used == 0)
        return 4;
    u16 runs = used | used >> 1;
    int run = 0;
    if ((runs & 0x5555) != 0x5555)
        run = 1;
    runs |= runs >> 2;
    if ((runs & 0x1111) != 0x1111)
        run = 2;
    runs |= runs >> 4;
    if ((runs & 0x101) != 0x101)
        run = 3;
    return run;
}

/* derived name: the block's slots marked free under the lock, and its page
 * moved to the list of its new largest run when that changed */
// NONMATCHING: 726 bytes single-unit against 710 (freeRun's selects, the lock's loop and the walk's
// re-read of each link are the base's; the thread's queue is a __tls_get_addr call single-unit): the
// base computes (1 << n) - 1 before the lock and keeps the slot (offset >> 5) in r15, shifting after
// the lock (`and r15b, 0xf; shl r13d, cl`), only the page spilled; the build leaves the decrement and
// the shift after the lock and spills the page and the slot. The walk's exit: the base duplicates the
// read of D_16dec90[page] into the first-link case (`jne; mov eax, [next + 4*r9]; jmp`), the build
// shares one. Next: the mask's place (a value of n's mask held in a local before the lock).
void FUN_00d67820(void *block, unsigned size)
{
    const unsigned slot =
        unsigned((static_cast<char *>(block) - reinterpret_cast<char *>(D_17ac870)) >> 5);
    const unsigned page = slot >> 4;
    const u16 mask = ((1 << ((size + 31) >> 5)) - 1) << (slot & 15);
    for (;;) {
        if (D_5989ac4 != 0)
            waitForLock();
        if (__sync_bool_compare_and_swap(&D_5989ac4, 0, 1))
            break;
    }
    const u16 used = D_175ec90[page];
    const u16 left = used & ~mask;
    D_175ec90[page] = left;
    const int before = freeRun(used);
    const int after = freeRun(left);
    if (before != after) {
        if (before >= 0) {
            volatile u32 *link = &D_16dec70[before]; /* volatile: a link of the shared lists */
            while (*link != page)
                link = &D_16dec90[*link];
            *link = D_16dec90[page];
        }
        if (after >= 0) {
            D_16dec90[page] = D_16dec70[after];
            D_16dec70[after] = page;
        }
    }
    while (!__sync_bool_compare_and_swap(&D_5989ac4, 1, 0))
        ;
}
