/* src/include/tlg_game_projection00606f00.h: the camera and the screen a
 * point of the world is projected with (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_PROJECTION00606F00_H
#define TLG_GAME_PROJECTION00606F00_H

#include "tlg_game_debugtext.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the camera of the world (its pointer at +0x2c8), read as
 * far as this function does: a matrix to the view at +0xb0 and a matrix to
 * the clip space at +0x280, each a point's row vector times it. */
struct Camera00606f00 { /* derived name */
    u8 unknown0[0xb0];
    Matrix01343890 view; /* +0xb0 */
    u8 unknownf0[0x190];
    Matrix01343890 projection; /* +0x280 */
};

struct World00606f00 { /* derived name */
    u8 unknown0[0x2c8];
    Camera00606f00 *camera; /* +0x2c8 */
};

/* derived name: the screen's rectangle, at +0x44 of the object the record
 * holds at +0x118 */
struct Screen00606f00 { /* derived name */
    u8 unknown0[0x44];
    int left;   /* +0x44 */
    int top;    /* +0x48 */
    u32 width;  /* +0x4c */
    u32 height; /* +0x50 */
};

struct Record00606f00 { /* derived name */
    u8 unknown0[0x108];
    World00606f00 *world; /* +0x108 */
    u8 unknown110[8];
    Screen00606f00 *screen; /* +0x118 */
};

extern Record00606f00 *D_5938c40;

/* derived name: the point of the screen a point of the world projects to,
 * nonzero when it is on the screen (leaf_00606f00.cpp) */
int FUN_00606f00(int *x, int *y, const Float4 *point, int local);

/* derived name: the text of an argument list drawn where a point of the world
 * is on the screen, and nothing when it is not. In line in FUN_00205720 (its
 * two calls 0x2057c1 and 0x2057e1) and in FUN_00204b50 (0x204dac and
 * 0x204dcf, the coordinates at -0x54 and -0x58, ahead of the caller's own) */
static inline void drawTextAt(const Float4 &point, const TextStyle00205810 &style, int align,
                              const char *format, va_list args)
{
    int x;
    int y;
    if (FUN_00606f00(&x, &y, &point, 0))
        FUN_00205810(&style, align, format, args, x, y);
}

#endif
