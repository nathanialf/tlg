/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a list of strings kept in one block: the strings one after
 * the other, each with its terminator, and the offset of each in the block.
 * FUN_0139e270 (called by FUN_00bc62a0) sets it from its variadic
 * arguments after a second argument it does not read (rsi, not saved: the
 * first string is in rdx and the register area's offset starts at 0x18),
 * a null-terminated list of C strings: each copied into a local buffer of
 * 0x200 bytes (strcpy) at the next offset, which is recorded, then
 * the bytes used put in a block of the calling thread's heap (aligned to
 * 0x20; none for an empty list). The old block is not released here. The
 * capacity of the offsets is not traced. */
struct StringList0139e270 { /* derived name */
    void set(int unused, const char *first, ...);

    char *block;       /* +0x0 */
    unsigned count;    /* +0x8 */
    size_t offsets[1]; /* +0x10: the offset of each string; the size is not traced */
};

void StringList0139e270::set(int, const char *first, ...)
{
    char buffer[0x200];
    size_t used = 0;
    count = 0;
    va_list arguments;
    va_start(arguments, first);
    for (const char *string = first; string; string = va_arg(arguments, const char *)) {
        offsets[count++] = used;
        strcpy(&buffer[used], string);
        used += strlen(string) + 1;
    }
    va_end(arguments);
    if (used) {
        block = static_cast<char *>(allocateBlock(used, 0x20));
        memcpy(block, buffer, used);
    } else {
        block = 0;
    }
}
