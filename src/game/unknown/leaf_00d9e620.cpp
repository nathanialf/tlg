/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_lex.h"

/* derived name: Lua's skip_sep from the bracket at the current position:
 * the bracket saved, then the '=' signs counted against it */
static inline int skipSep(LexState00d9eb40 *lex)
{
    const char s = lex->current;
    saveAndNext(lex);
    return FUN_00d9e4d0(lex, s);
}

/* derived names: Lua's read_long_string, the opening bracket read: a
 * newline straight after it skipped, then every character saved up to the
 * closing bracket of the same level, which is stepped over and dropped
 * from the buffer of a string; a line end saved as '\n' (a comment's
 * buffer emptied there), a nested opening bracket of level 0 reported as
 * deprecated, the input's end reported as an unfinished string or comment */
// NONMATCHING: 31/370; the loop is irreducible at the early LoopRotate (JumpThreading's
// load PRE of `ended` from the entry splits the header), so it is rotated late with the
// hoisted field pointers in the guard: the base's threaded entry, its separate preheader
// and its phis of &current and &reporter are missing
void FUN_00d9e620(LexState00d9eb40 *lex, int sep, int string) /* derived name */
{
    const char first = peek(lex);
    if (first == '\n' || first == '\r') {
        const char old = lex->current;
        advance(lex);
        FUN_00d9eb40(lex, old);
    }
    for (;;) {
        if (lex->ended) {
            lex->reporter->slot2(string ? "unfinished long string" : "unfinished long comment",
                                 ReportCode00d9eb40(0x400024));
            return;
        }
        const char c = peek(lex);
        switch (c) {
        case '\n':
        case '\r':
            FUN_00d9e3b0(&lex->buffer, '\n');
            advance(lex);
            FUN_00d9eb40(lex, c);
            if (!string)
                lex->buffer.size = 0;
            break;
        case ']': {
            const size_t size = lex->buffer.size;
            if (skipSep(lex) == sep) {
                advance(lex);
                if (string)
                    lex->buffer.size = size;
                return;
            }
            break;
        }
        case '[':
            if (skipSep(lex) == sep) {
                if (sep == 0)
                    lex->reporter->slot2("nesting of [[...]] is deprecated",
                                         ReportCode00d9eb40('['));
                saveAndNext(lex);
            }
            break;
        default:
            saveAndNext(lex);
            break;
        }
    }
}
