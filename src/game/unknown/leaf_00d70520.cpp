/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_textbuffer00d705f0.h"

/* derived names: appends `size` bytes to the text buffer: room made for
 * them as FUN_00d705f0 makes it for a string, then the bytes copied in (a
 * tail call). Called from FUN_00c727d0 and FUN_00c747e0. */
// NONMATCHING: 62/65, same size: after the write the base reads the file's pointer again BEFORE the
// length is cleared (`call; mov rcx, [rbx]; mov dword [rbx+0x14], 0; xor r12d, r12d; mov eax, [rbx +
// 0x10]`); this build's reload is GVN's (load PRE, put at the end of the block, after the store). So
// reserve() reads the file between the write and the clear in its source; that statement is not found
void TextBuffer00d705f0::FUN_00d70520(const void *bytes, u32 size)
{
    const u32 offset = reserve(size);
    memcpy(block + offset, bytes, size);
}
