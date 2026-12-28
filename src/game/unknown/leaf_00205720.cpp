/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_debugtext.h"
#include "tlg_game_projection00606f00.h"

/* derived names: the formatted text drawn where a point of the world is on
 * the screen (FUN_00606f00 with 0 for its last argument), and nothing when
 * it is not; the coordinates go to FUN_00205810 as floats. */
void FUN_00205720(const Float4 &point, const TextStyle00205810 &style, int align,
                  const char *format, ...) /* derived name */
{
    va_list args;
    va_start(args, format);
    drawTextAt(point, style, align, format, args);
    va_end(args);
}
