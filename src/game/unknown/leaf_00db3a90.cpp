/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

int FUN_00d95b60(char *buffer, size_t size, const char *format, ...); /* derived name */

extern const char D_15bad89[6];  /* "%s?%s" */
extern const char D_15bad8f[10]; /* "[string \"" */
extern const char D_15bad99[3];  /* "\"]" */
extern const char D_15bad9c[3];  /* "\n\r" */

/* derived name: the size of a chunk's printed name (the buffer
 * FUN_00dd2f70 hands it) */
static const size_t CHUNK_ID_SIZE = 512;

/* derived name: a string copied into at most `size` bytes, always ended
 * at the last of them (each copy here is followed by its `size - 1` store) */
static inline void copyBounded(char *out, const char *string, size_t size)
{
    const size_t length = strlen(string) + 1;
    memcpy(out, string, length > size ? size : length);
    out[size - 1] = '\0';
}

/* derived names: as Lua 5.1's luaO_chunkid over a buffer of 512: a source
 * from "=" printed as it is, one from "@" (a file) cut to its last part
 * behind "...", any other as [string "..."] up to its first line break;
 * without a source "[string \"?\"]" through FUN_00d95b60 */
/* the null source's size argument is dead in FUN_00d95b60 (it never reads
 * it), so the module passes nothing in rsi; the '@' test first is what puts
 * the '=' compare first in the base's chain (SelectionDAGBuilder moves the
 * case whose block follows the switch to the end) */
void FUN_00db3a90(char *out, const char *source) /* derived name */
{
    if (!source) {
        FUN_00d95b60(out, CHUNK_ID_SIZE, D_15bad89, D_15bad8f, D_15bad99);
        return;
    }
    if (*source == '@') {
        const size_t length = strlen(source);
        if (length >= CHUNK_ID_SIZE - 6) {
            copyBounded(out, "...", 4);
            copyBounded(out + 3, source + (length - (CHUNK_ID_SIZE - 8)), CHUNK_ID_SIZE - 3);
        } else {
            copyBounded(out, source + 1, CHUNK_ID_SIZE);
        }
    } else if (*source == '=') {
        const size_t length = strlen(source);
        const size_t size = length > CHUNK_ID_SIZE ? CHUNK_ID_SIZE : length;
        copyBounded(out, source + 1, size);
    } else {
        copyBounded(out, "[string \"", 10);
        char *text = out + 9;
        const size_t line = strcspn(source, D_15bad9c);
        const size_t length = strlen(source);
        size_t end;
        if (line >= CHUNK_ID_SIZE - 16) {
            copyBounded(text, source, CHUNK_ID_SIZE - 13);
            copyBounded(out + CHUNK_ID_SIZE - 8, "...", 4);
            end = CHUNK_ID_SIZE - 14;
        } else {
            copyBounded(text, source, line + 1);
            end = line;
            if (line < length) {
                copyBounded(text + end, "...", 4);
                end += 3;
            }
        }
        copyBounded(text + end, "\"]", 3);
    }
}
