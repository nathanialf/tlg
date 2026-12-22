/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugtext.h"

/* derived names: the screen's rectangle (leaf_00606f00.cpp), its corner at
 * +0x44 */
struct Screen00205cc0 { /* derived name */
    u8 unknown0[0x44];
    int left; /* +0x44 */
    int top;  /* +0x48 */
};

/* derived names: the game's record as far as this function reads it */
struct Record00205cc0 { /* derived name */
    u8 unknown0[0x118];
    Screen00205cc0 *screen; /* +0x118 */
    u8 unknown120[0xe0];
    int unknown200; /* +0x200: set, the coordinates are the screen's own */
};

extern Record00205cc0 *D_5938c40;

void FUN_00205cc0(float x, float y, const TextStyle00205810 &style, int align, const char *format,
                  ...)
{
    va_list args;
    va_start(args, format);
    if (D_5938c40->unknown200 == 0) {
        const Screen00205cc0 *screen = D_5938c40->screen;
        x = screen->left + x;
        y = screen->top + y;
    }
    FUN_00205810(&style, align, format, args, x, y);
    va_end(args);
}
