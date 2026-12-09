/* src/game/sndx/: the sound runtime's functions (game region; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

extern const char D_14bb012[]; /* "," */
extern const char D_15c3b7a[]; /* " \t" */

/* derived name: where a character stands in a string of characters, null
 * when it is not one of them */
static inline const char *findCharacter(const char *characters, int character)
{
    for (; *characters; ++characters)
        if (*characters == character)
            return characters;
    return 0;
}

/* derived name: the runtime's tokenizer: the whitespace before the token
 * skipped, the token copied into the buffer up to a delimiter (as much of
 * it as the size holds, the rest passed over), the whitespace at its end
 * cut and the buffer closed; then the delimiter and the whitespace after it
 * passed: the rest of the string. No delimiters means ",", no whitespace
 * " \t"; no buffer passes the token over. */
// NONMATCHING: 22/188 at 559 bytes of 495 single-unit (round 1684E, 3 compiles: 551, 559, 559 bytes).
// The base's flow, read from its blocks: (1) the whitespace passed (0xed2ddd); (2) with a buffer and a
// character, the copy loop (0xed2e33): the delimiters searched COMPARE FIRST (the first delimiter is
// compared before any is tested for the end: `mov bl, [r11]; jmp` to the compare, then next, test,
// compare), a delimiter found or fewer than two bytes left both leave to (3) the passing-over loop
// (0xed2e7b), which the call with no buffer enters directly and which searches test first, as every
// other search here; (4) with a buffer, the whitespace cut from the token's end and the zero stored
// (0xed2ec0; an empty string stores it at the buffer's start at once, 0xed2f0d); (5) the character
// read again, the delimiter's search kept as a POINTER (`cmove rax, rdi` on it at 0xed2f50), then the
// whitespace passed. This form has (2)'s leave to (3) and the pointer of (5); it differs by 64 bytes:
// the current character is kept in a register of its own between the phases with copies at each
// join (`mov al, cl`), where the base carries it in cl from the first read (made after the
// delimiters' default is picked, rcx then free). Tried, not kept: the copy and the passing-over as
// the two arms of `if (token)` (551 bytes, no leave to (3)); a compare-first search written in the
// copy loop (`while (*d != *string && *++d);`, e1684/leaf_00ed2db0.cpp.v3: 559 bytes, 24/190).
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace)
{
    if (!delimiters)
        delimiters = D_14bb012;
    if (!whitespace)
        whitespace = D_15c3b7a;
    while (*string && findCharacter(whitespace, *string))
        ++string;
    char *end = 0;
    if (token) {
        end = token;
        while (*string && !findCharacter(delimiters, *string)) {
            if (size < 2)
                break;
            *end++ = *string++;
            --size;
        }
    }
    while (*string && !findCharacter(delimiters, *string))
        ++string;
    if (end) {
        while (end != token && findCharacter(whitespace, end[-1]))
            --end;
        *end = 0;
    }
    if (*string && findCharacter(delimiters, *string))
        ++string;
    while (*string && findCharacter(whitespace, *string))
        ++string;
    return string;
}
