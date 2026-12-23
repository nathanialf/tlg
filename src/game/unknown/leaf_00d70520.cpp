/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_textbuffer00d705f0.h"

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
