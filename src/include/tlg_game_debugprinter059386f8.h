/* src/include/tlg_game_debugprinter059386f8.h: the debug printer the pointer
 * at 0x59386f8 holds (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_DEBUGPRINTER059386F8_H
#define TLG_GAME_DEBUGPRINTER059386F8_H

#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a line to draw, 0x1c bytes: its two ends and its colour
 * (FUN_00c278d0 makes two vertices of each, the first end with the colour
 * after it: 0xc29550 to 0xc295bd) */
struct DebugLine00c27680 { /* derived name */

    DebugLine00c27680(const Float4 &from, const Float4 &to, u32 colour)
        : fromX(from.x), fromY(from.y), fromZ(from.z), toX(to.x), toY(to.y), toZ(to.z),
          colour(colour)
    {
    }

    float fromX; /* +0x0 */
    float fromY;
    float fromZ;
    float toX; /* +0xc */
    float toY;
    float toZ;
    u32 colour; /* +0x18 */
};

/* derived names: the debug printer the pointer at 0x59386f8 holds (its
 * print, FUN_00c26b50, leaf_00c87690.cpp), seen from its constructor
 * (FUN_00c25520) and destructor (FUN_00c257a0): seven arrays at +0x180, two scales of 1.0 at
 * +0x170, an object at +0x38 the destructor frees, a ratio at +0x250 and an
 * index at +0x254 (-1: none) */
struct Object059386f8 { /* derived name */
    Object059386f8();

    /* a line put on the list under the printer's lock (FUN_00c27680) */
    void addLine(const Float4 &from, const Float4 &to, u32 colour); /* derived name */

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
    void *unknown160[2] = {};               /* +0x160 */
    float scale170;                         /* +0x170 */
    float scale174;                         /* +0x174 */
    int unknown178;                         /* +0x178 */
    Lock059458a4 lock;                      /* +0x17c: taken in FUN_00c25e70 (0xc25e9b) */
    Array01343a80<void *> arrays[5];        /* +0x180 */
    Array01343a80<DebugLine00c27680> lines; /* +0x1f8 */
    Array01343a80<void *> array210;         /* +0x210 */
    void *unknown228[5];                    /* +0x228 */
    float ratio;                            /* +0x250 */
    int index;                              /* +0x254 */
};

extern Object059386f8 *D_59386f8;

#endif
