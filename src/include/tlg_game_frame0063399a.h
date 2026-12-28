/* src/include/tlg_game_frame0063399a.h: where a camera's rod stands (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FRAME0063399A_H
#define TLG_GAME_FRAME0063399A_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: two vectors cleared and 1 after them, 0x30 bytes: two of
 * them in a row at +0x2240 and at +0x29c0 of GameCamera (`vmovups [rbx+0x2240],
 * ymm3; mov dword [rbx+0x2260], 0x3f800000` at 0x633b5f), one at +0x70 of
 * FollowCamera (0x61c272 to 0x61c29b; set whole at 0x61ccc1 to 0x61cce8) */
struct Frame0063399a { /* derived name */

    Frame0063399a()
        : unknown0(0.0f, 0.0f, 0.0f, 0.0f), unknown10(0.0f, 0.0f, 0.0f, 0.0f), unknown20(1.0f)
    {
    }

    Float4A unknown0;  /* +0x0: the rod's two angles in radians in x and y (FUN_00638080) */
    Float4A unknown10; /* +0x10: the rod's root (FUN_0063a7c0) */
    float unknown20;   /* +0x20: the rod's length (FUN_00638080, FUN_0061ca10) */
    u8 unknown24[0xc];
};

#endif
