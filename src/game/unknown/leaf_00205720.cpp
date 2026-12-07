/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugtext.h"

/* derived name: the point of the screen a point of the world projects to,
 * nonzero when it is on the screen (leaf_00606f00.cpp) */
int FUN_00606f00(int *x, int *y, const Float4 *point, int local);

/* derived names: the formatted text drawn where a point of the world is on
 * the screen (FUN_00606f00 with 0 for its last argument), and nothing when
 * it is not; the coordinates go to FUN_00205810 as floats. */
void FUN_00205720(const Float4 &point, const TextStyle00205810 &style, int align,
                  const char *format, ...) /* derived name */
{
    va_list args;
    va_start(args, format);
    int x;
    int y;
    if (FUN_00606f00(&x, &y, &point, 0))
        FUN_00205810(&style, align, format, args, x, y);
    va_end(args);
}
