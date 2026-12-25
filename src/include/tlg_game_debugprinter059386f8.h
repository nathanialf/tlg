/* src/include/tlg_game_debugprinter059386f8.h: the debug printer the pointer
 * at 0x59386f8 holds (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_DEBUGPRINTER059386F8_H
#define TLG_GAME_DEBUGPRINTER059386F8_H

#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_libc.h"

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

/* derived names: a text to draw, 0x38 bytes (FUN_00c26b50 appends one,
 * 0xc26e4d to 0xc26f62, FUN_00c26fa0 one with a texture and a clip): its
 * texture, where it stands, the printer's scales, its colour, where its
 * characters begin in the printer's buffer and its clip's index */
struct DebugText00c26b50 {                     /* derived name */
    AtomicRef0045c470<Object016b9108> texture; /* +0x0: exchanged in, 0xc27266 */
    float x;                                   /* +0x8 */
    float y;
    float scaleX; /* +0x10: the printer's scale170 */
    float scaleY;
    float unknown18[4]; /* +0x18: cleared in one store, 0xc26f48 */
    u32 unknown28;
    u32 colour;     /* +0x2c */
    u32 characters; /* +0x30: the buffer's used count before the text's own */
    u16 clip;       /* +0x34: the index of its rectangle, 0xc275fb */
    u8 flags;       /* +0x36: three bits, 0xc26f62 */
};

/* derived names: the rectangle a text is clipped to, four floats compared
 * and copied by FUN_00c26fa0 (0xc274b6 to 0xc27504, 0xc275de), the first one
 * the whole screen's: at 0, 0 with the width and the height FUN_00c278d0
 * gives it (0xc2790b to 0xc27989). A new one is empty (0xc260e7, 0xc26b1d) */
struct DebugClip00c26fa0 { /* derived name */

    DebugClip00c26fa0() : x(0), y(0), width(0), height(0) {}

    float x;
    float y;
    float width; /* +0x8 */
    float height;
};

/* derived names: the characters of the texts, one buffer (FUN_00c26b50: the
 * used count and the text's length and one against the capacity, 0xc26d26 to
 * 0xc26d8a; FUN_00c26120 makes it 0x1000 long with one used, 0xc261f1). The
 * printer's constructor clears it and the words behind it as one */
struct DebugCharacters00c26120 { /* derived name */
    char *data;
    u32 capacity;    /* +0x8 */
    u32 used;        /* +0xc: 1 when there is no text */
    void *unknown10; /* +0x10: two blocks and a size, 0xc2620a to 0xc262cc */
    void *unknown18;
    u32 unknown20;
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

    /* the texts, the shapes, the lines and the clips taken off their lists
     * under the printer's lock, one empty clip put back (FUN_00c25e70,
     * called by the destructor and by FUN_00d3b1c0) */
    void clear(); /* derived name */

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
    Array01343a80<DebugText00c26b50> texts; /* +0x180 */
    Array01343a80<void *> arrays[4]; /* +0x198: the last, +0x1e0, is not cleared by clear() */
    Array01343a80<DebugLine00c27680> lines; /* +0x1f8 */
    Array01343a80<DebugClip00c26fa0> clips; /* +0x210 */
    DebugCharacters00c26120 characters;     /* +0x228 */
    float ratio;                            /* +0x250 */
    int index;                              /* +0x254 */
};

extern Object059386f8 *D_59386f8;

#endif
