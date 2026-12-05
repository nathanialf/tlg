/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_lex.h"

/* derived name: the character at the stream's next position (0 past its
 * end), read as a char */
static inline char peek(const LexState00d9eb40 *lex)
{
    return lex->ended ? 0 : static_cast<char>(*lex->next);
}

/* derived name: Lua's next over the stream: one position on, a new block
 * read when the bytes left run out (none or an empty one ends the input),
 * the current character kept as the previous one */
static inline void advance(LexState00d9eb40 *lex)
{
    ++lex->next;
    if (--lex->left == 0) {
        size_t size;
        const u8 *block = lex->reader(lex->state, lex->data, &size);
        if (block && size) {
            lex->left = size;
            lex->next = block;
            lex->previous = lex->current;
            lex->current = *block;
        } else {
            lex->ended = 1;
            lex->left = 0;
            lex->previous = lex->current;
            lex->current = 0;
        }
    } else {
        lex->previous = lex->current;
        lex->current = *lex->next;
    }
}

/* derived name: Lua's save_and_next: the current character saved in the
 * token's buffer after the step ("lexical element too long" reported when
 * the buffer cannot grow) */
static inline void saveAndNext(LexState00d9eb40 *lex)
{
    const char c = lex->current;
    advance(lex);
    if (!FUN_00d9e3b0(&lex->buffer, c))
        lex->reporter->slot2("lexical element too long", ReportCode00d9eb40(0));
}

/* derived name: Lua's skip_sep, the bracket already saved: the '=' signs
 * of a long bracket counted, the count when the bracket given closes them,
 * else -count - 1 */
int FUN_00d9e4d0(LexState00d9eb40 *lex, int s)
{
    int count = 0;
    while (peek(lex) == '=') {
        saveAndNext(lex);
        ++count;
    }
    return peek(lex) == static_cast<char>(s) ? count : -count - 1;
}
