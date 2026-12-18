/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_tokenizer00cbf480.h"
#include "tlg_types.h"

/* derived name: whether the character ends a word: the separator given, or
 * with none given, one of the reader's own; the one met is kept at +0x18
 * (each test stores its own: 0xcbf4e4 the separator, 0xcbf5f8 the character) */
static inline bool isSeparator00cbf480(Tokenizer00cbf480 *tokenizer, char c, char separator)
{
    if (separator) {
        if (c == separator) {
            tokenizer->found18 = c;
            return true;
        }
        return false;
    }
    for (unsigned i = 0; i < tokenizer->separatorCount; i++) {
        if (tokenizer->separators[i] == c) {
            tokenizer->found18 = c;
            return true;
        }
    }
    return false;
}

/* derived name: an ordinary character: a separator ends the word, any
 * other is added to it while there is room; whether the word ended (three
 * copies in the base: 0xcbf4ce for the split mode, 0xcbf68a, and 0xcbf718
 * for a slash, where the character is the constant 0x2f) */
static inline bool readCharacter00cbf480(Tokenizer00cbf480 *tokenizer, char c, char separator)
{
    if (isSeparator00cbf480(tokenizer, c, separator))
        return true;
    if (tokenizer->wordLength < sizeof(tokenizer->word))
        tokenizer->word[tokenizer->wordLength++] = c;
    return false;
}

/* derived names: the next word of the string: blanks, line ends, block and
 * line comments and quotes are read as such unless the mode only splits at
 * the separators; a separator met after an empty word is returned as a word
 * of its own the next time (2) */
// NONMATCHING: 89/263 single-file, 973 bytes against 959 (round 2070C, 6 compiles). Settled by the
// bytes: the state byte is bitfields (`and bl, 3; movzx; cmp 1`), the dispatch is an if-chain of char
// compares that SimplifyCFG makes one `switch i8` (pivots on movsx, leaves on movzx), the block comment
// tests '*' first in the source (lowerWorkItem puts the next block's case last), each separator test
// stores its own +0x18, and the ordinary character is a helper inlined three times (the slash copy with
// the constant 0x2f). What remains, in order: (1) the line comment loop: the base compares the position
// BEFORE its increment in 64 bits (`cmp r11, r9; jae` with r11 = position - 1, 0xcbf6e2..0xcbf710):
// lead `while (position++ < length) { if (string[position] == '\n') break; } position++;`; (2) the
// end-of-word test is laid inline after the cluster for 0x27 with a 32-bit test and the index widened in
// the return block (`mov eax, eax`, 0xcbf7f1), the build has it apart with `test rax, rax`; (3) in the
// carriage return the position store before the `or cl, 8` (0xcbf623).
int FUN_00cbf480(Tokenizer00cbf480 *tokenizer, char separator) /* derived name */
{
    if (tokenizer->pending) {
        tokenizer->pending = 0;
        return 1;
    }
    while (tokenizer->position < tokenizer->length) {
        if (tokenizer->newLine) {
            tokenizer->line14++;
            tokenizer->newLine = 0;
        }
        if (tokenizer->found18) {
            tokenizer->word[0] = tokenizer->found18;
            tokenizer->word[1] = 0;
            tokenizer->wordLength = 0;
            tokenizer->found18 = 0;
            return 2;
        }
        const char c = tokenizer->string[tokenizer->position++];
        if (tokenizer->mode == 1) {
            if (!readCharacter00cbf480(tokenizer, c, separator))
                continue;
        } else if (tokenizer->inComment) {
            if (c == '*' && tokenizer->position < tokenizer->length &&
                tokenizer->string[tokenizer->position] == '/') {
                tokenizer->inComment = 0;
                tokenizer->position++;
            } else if (c == '\n') {
                tokenizer->newLine = 1;
            }
            continue;
        } else if (tokenizer->inQuote) {
            if (c == '\'') {
                tokenizer->inQuote = 0;
                tokenizer->word[tokenizer->wordLength] = 0;
                tokenizer->wordLength = 0;
                return 5;
            }
            if (tokenizer->wordLength < sizeof(tokenizer->word))
                tokenizer->word[tokenizer->wordLength++] = c;
            continue;
        } else if (tokenizer->inString) {
            if (c == '"') {
                tokenizer->inString = 0;
                tokenizer->word[tokenizer->wordLength] = 0;
                tokenizer->wordLength = 0;
                return 5;
            }
            if (tokenizer->wordLength < sizeof(tokenizer->word))
                tokenizer->word[tokenizer->wordLength++] = c;
            continue;
        } else if (c == ' ' || c == '\t') {
            /* a blank only ends the word */
        } else if (c == '\n') {
            tokenizer->newLine = 1;
        } else if (c == '\r') {
            if (tokenizer->position >= tokenizer->length ||
                tokenizer->string[tokenizer->position] != '\n')
                continue;
            tokenizer->position++;
            tokenizer->newLine = 1;
        } else if (c == '\'') {
            tokenizer->inQuote = 1;
        } else if (c == '"') {
            tokenizer->inString = 1;
        } else if (c == '/') {
            if (tokenizer->position < tokenizer->length &&
                tokenizer->string[tokenizer->position] == '*') {
                tokenizer->position++;
                tokenizer->inComment = 1;
            } else if (tokenizer->position < tokenizer->length &&
                       tokenizer->string[tokenizer->position] == '/') {
                do
                    tokenizer->position++;
                while (tokenizer->position <= tokenizer->length &&
                       tokenizer->string[tokenizer->position] != '\n');
                tokenizer->position++;
                tokenizer->newLine = 1;
            } else if (!readCharacter00cbf480(tokenizer, c, separator)) {
                continue;
            }
        } else if (!readCharacter00cbf480(tokenizer, c, separator)) {
            continue;
        }
        if (tokenizer->wordLength != 0) {
            tokenizer->word[tokenizer->wordLength] = 0;
            tokenizer->wordLength = 0;
            if (tokenizer->mode == 1)
                tokenizer->found18 = 0;
            return 1;
        }
    }
    if (tokenizer->mode == 1 && tokenizer->wordLength != 0) {
        tokenizer->found18 = 0;
        tokenizer->word[tokenizer->wordLength] = 0;
        tokenizer->wordLength = 0;
        return 1;
    }
    return 0;
}
