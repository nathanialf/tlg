/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_textbuffer00d705f0.h"

// NONMATCHING: 60/67, same size (round 866E: reserve() tests the file before the length and before
// the capacity, which gives the base's early read and its register tests). Left: the reload of the
// file after the write comes before the length's clear in the base (FUN_00d70520's residual), and
// the base tests `capacity < size` before the file here (`cmp eax, r15d; jb; test rcx, rcx; je`)
// where FUN_00d70520 tests the file first: one source, two orders, so the order is the compiler's
// ranking of the two merged conditions (the size is strlen's result here, an argument there)
void TextBuffer00d705f0::FUN_00d705f0(const char *text)
{
    const u32 size = strlen(text);
    const u32 offset = reserve(size);
    memcpy(block + offset, text, size);
}
