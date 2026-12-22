/* src/include/tlg_game_axes00b3f660.h: the axes used where there is no
 * camera, at 0x5821090 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_AXES00B3F660_H
#define TLG_GAME_AXES00B3F660_H

#include "tlg_math.h"

/* derived names: the three axes of a frame and its origin (the fourth row
 * read at 0x95abed) */
struct Axes00b3f660 { /* derived name */

    Axes00b3f660() {}

    Axes00b3f660(const Float4A &x, const Float4A &y, const Float4A &z, const Float4A &origin)
    {
        axes[0] = x;
        axes[1] = y;
        axes[2] = z;
        axes[3] = origin;
    }

    Float4A axes[4];
};

/* derived name: the axes of the header's vectors, built by FUN_009518b0
 * (func_009518b0.cpp) */
extern Axes00b3f660 D_5821090;

#endif
