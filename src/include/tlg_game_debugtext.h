/* src/include/tlg_game_debugtext.h: the debug texts drawn at a point of the
 * world (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_DEBUGTEXT_H
#define TLG_GAME_DEBUGTEXT_H

#include <stdarg.h>
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the colour and the scale of a debug text, 8 bytes, passed
 * by address (0x3e3d31: the colour, then 1.0f at +0x4) */
struct TextStyle00205810 { /* derived name */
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
 * offsets 0x20 and 0x30) */
void FUN_00205720(const Float4 *point, const TextStyle00205810 *style, int align,
                  const char *format, ...); /* derived name */

#endif
