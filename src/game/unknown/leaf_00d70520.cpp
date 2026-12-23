/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_textbuffer00d705f0.h"
#include "tlg_libc.h"
#include <stdarg.h>

/* derived names: appends `size` bytes to the text buffer: room made for
 * them, then the bytes copied in (a tail call). Called from FUN_00c727d0
 * and FUN_00c747e0. */
void TextBuffer00d705f0::FUN_00d70520(const void *bytes, u32 size)
{
    const size_t offset = reserve(size);
    memcpy(block + offset, bytes, size);
}

/* derived name: appends a string: its bytes, by the function above, which
 * this unit takes in (the merged tests of the block's growth stand the other
 * way about here, 0xd7065f, for the length is a call's result) */
void TextBuffer00d705f0::FUN_00d705f0(const char *text)
{
    FUN_00d70520(text, strlen(text));
}

/* derived name: appends ", " and a string: at most 4095 characters formatted
 * into a frame buffer of 4096, its last byte cleared, then appended by
 * FUN_00d70520, the whole buffer when the format fails. The format is this
 * function's own (0xd70743); the one it is handed is only va_start's anchor:
 * it is never read here, and its nine callers in FUN_005823a0 and
 * FUN_0135b0f0 leave rsi unset (0x135b1ac to 0x135b1b4), as the module does
 * with an argument no variadic function reads (D100). */
void TextBuffer00d705f0::FUN_00d706c0(const char *format, ...)
{
    char text[0x1000];
    text[sizeof(text) - 1] = 0;
    va_list arguments;
    va_start(arguments, format);
    const int written = vsnprintf(text, sizeof(text) - 1, ", %s", arguments);
    va_end(arguments);
    FUN_00d70520(text, written < 0 ? sizeof(text) : written);
}
