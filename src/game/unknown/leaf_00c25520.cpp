/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"

/* derived names: the debug printer the pointer at 0x59386f8 holds (its
 * print, FUN_00c26b50, leaf_00c87690.cpp), seen from its constructor and
 * destructor (FUN_00c257a0): seven arrays at +0x180, two scales of 1.0 at
 * +0x170, an object at +0x38 the destructor frees, a ratio at +0x250 and an
 * index at +0x254 (-1: none) */
struct Object059386f8 { /* derived name */
    Object059386f8();

    /* the seven words at the start cleared */
    void reset()
    {
        for (int i = 0; i < 6; ++i)
            unknown0[i] = 0;
        unknown30 = 0;
    }

    void *unknown0[6];
    void *unknown30 = 0; /* +0x30 */
    void *unknown38;     /* +0x38: freed by the destructor */
    u8 unknown40[0x8];
    void *unknown48[2] = {}; /* +0x48 */
    int unknown58 = 1;       /* +0x58 */
    int unknown5c[64] = {};  /* +0x5c */
    u8 unknown15c[0x4];
    void *unknown160[2] = {};        /* +0x160 */
    float scale170;                  /* +0x170 */
    float scale174;                  /* +0x174 */
    int unknown178;                  /* +0x178 */
    Lock059458a4 lock;               /* +0x17c: taken in FUN_00c25e70 (lock cmpxchg at 0xc25e9b) */
    Array01343a80<void *> arrays[7]; /* +0x180 */
    void *unknown228[5];             /* +0x228 */
    float ratio;                     /* +0x250 */
    int index;                       /* +0x254 */
};

extern Object059386f8 *D_59386f8;

/* derived name: the fields before the arrays made in declaration order, the
 * arrays, then the body: the words at the start and at +0x228 cleared, the
 * scales, the index and the singleton's pointer set */
/* equal in a module with leaf_0139e0d0.cpp (currentHeapIndex() in line) */
Object059386f8::Object059386f8()
{
    reset();
    for (int i = 0; i < 5; ++i)
        unknown228[i] = 0;
    scale170 = 1.0f;
    scale174 = 1.0f;
    unknown38 = 0;
    unknown178 = 0;
    index = -1;
    ratio = 0;
    D_59386f8 = this;
}
