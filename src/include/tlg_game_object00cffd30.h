/* src/include/tlg_game_object00cffd30.h: the game's two blocks of direct
 * memory (game region; docs/TARGETS.md): the function-local static of
 * FUN_00cff180 at 0x5946d88 (its guard at 0x5946d80), 0x30 bytes. Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT00CFFD30_H
#define TLG_GAME_OBJECT00CFFD30_H

#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_sce_kernel.h"

/* The kernel's direct-memory imports FUN_00cff180 calls, named from their
 * NIDs (config/imports.base.txt); the parameter types are read from the
 * calls at 0xcff222 and 0xcff29a. */
extern "C" {
unsigned long sceKernelGetDirectMemorySize();
int sceKernelIsNeoMode();
int sceKernelAllocateDirectMemory(long searchStart, long searchEnd, unsigned long length,
                                  unsigned long alignment, int memoryType, long *start);
int sceKernelMapDirectMemory(void **address, unsigned long length, int protection, int flags,
                             long start, unsigned long alignment);
}

/* derived names: the two direct-memory blocks: each one's start (an offset
 * the kernel gives, 0xcff222 and 0xcff263), the address it is mapped at
 * (0xcff29a, 0xcff2d5) and its length (0xcff2e1, 0xcff2fb). The constructor
 * clears the 0x30 bytes (two overlapping 32-byte stores at 0xcff1d5); the
 * destructor (FUN_00cffd30, leaf_00cffd30.cpp) gives the blocks back. */
class Object00cffd30 /* derived name */
{
  public:
    Object00cffd30()
    {
        memset(this, 0, sizeof(*this));
    }

    ~Object00cffd30();

    /* derived name: the first block's length: the same on both consoles,
     * the mode asked all the same (0xcff204: the call's result is not
     * read) */
    static unsigned long size0()
    {
        return sceKernelIsNeoMode() ? 0x6000000 : 0x6000000;
    }

    /* derived name: the second block's length: 0xd0000000 in the Neo mode,
     * else 0xb0000000 (0xcff25d) */
    static unsigned long size1()
    {
        return sceKernelIsNeoMode() ? 0xd0000000 : 0xb0000000;
    }

    /* derived name: the blocks given back, the first when its start is
     * set, the second when its length is, and each cleared (the
     * destructor's body, in line at 0xcff3e6) */
    void release()
    {
        if (start0) {
            sceKernelReleaseDirectMemory(start0, length20);
            start0 = 0;
            length20 = 0;
        }
        if (length28) {
            sceKernelReleaseDirectMemory(start8, length28);
            start8 = 0;
            length28 = 0;
        }
    }

    long start0;            /* +0x0 */
    long start8;            /* +0x8 */
    void *address10;        /* +0x10 */
    void *address18;        /* +0x18 */
    unsigned long length20; /* +0x20 */
    unsigned long length28; /* +0x28 */
};

#endif
