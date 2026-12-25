/* src/include/tlg_game_debugtext.h: the debug texts drawn at a point of the
 * world (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_DEBUGTEXT_H
#define TLG_GAME_DEBUGTEXT_H

#include <stdarg.h>
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the colour and the scale of a debug text, 8 bytes, passed
 * by address (0x3e3d31: the colour, then 1.0f at +0x4). Made with no
 * argument it is 0xffff0000 at 1.0f: four sites make that pair as one value
 * of eight bytes (0x316b2b, 0x35669c, 0x84af6b, and 0x1343cff with
 * 0x1343d2c), and no site that names a colour carries it */
struct TextStyle00205810 { /* derived name */

    TextStyle00205810() : colour(0xffff0000), scale(1.0f) {}

    TextStyle00205810(u32 colour, float scale) : colour(colour), scale(scale) {}

    u32 colour;
    float scale;
};

/* derived name: the formatted text drawn at a point of the screen:
 * vsnprintf into 0xff bytes, measured with the font, placed by `align`
 * (0x205810) */
void FUN_00205810(const TextStyle00205810 *style, int align, const char *format, va_list args,
                  float x, float y); /* derived name */

/* derived name: the formatted text drawn where a point of the world is on
 * the screen, when it is (0x205720: four named arguments, the va_list's
 * offsets 0x20 and 0x30). Both taken by reference: FUN_003deb20 passes each
 * call its own temporary style (four slots on its frame, none shared, where
 * named styles share two) */
void FUN_00205720(const Float4 &point, const TextStyle00205810 &style, int align,
                  const char *format, ...); /* derived name */

/* derived name: draws debug text at a position of the screen, offset by
 * the screen's corner unless the display flag at +0x200 of the game's
 * record is set: the two coordinates, then the style, the alignment and a
 * printf format as FUN_00205720 takes them after its point, then the
 * format's arguments (variadic: `mov al, 2` at its callers, 0x205cc0). The
 * coordinates are the first two arguments: FUN_003e3d70 loads them before
 * the style's colour is made (0x3e3d93). 12 callers. */
void FUN_00205cc0(float x, float y, const TextStyle00205810 &style, int align, const char *format,
                  ...); /* derived name */

#endif
