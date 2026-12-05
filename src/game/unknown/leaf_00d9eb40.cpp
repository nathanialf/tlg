/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_lex.h"

/* derived name: Lua's inclinenumber over the stream: past the end nothing;
 * a '\n' or '\r' after the other one (`old`, the character that ended the
 * line) is skipped, then the line counted, "chunk has too many lines"
 * reported from 0x7fffffff */
void FUN_00d9eb40(LexState00d9eb40 *lex, int old) /* derived name */
{
    size_t size;
    if (lex->ended)
        return;
    const u8 c = *lex->next;
    const bool newline = c == '\r' || c == '\n';
    if (c != static_cast<u8>(old) && newline) {
        ++lex->next;
        if (--lex->left == 0) {
            const u8 *block = lex->reader(lex->state, lex->data, &size);
            if (block && size) {
                lex->left = size;
                lex->next = block;
            } else {
                lex->ended = 1;
                lex->left = 0;
                lex->previous = lex->current;
                lex->current = 0;
                goto counted;
            }
        }
        lex->previous = lex->current;
        lex->current = *lex->next;
    }
counted:
    if (lex->lineNumber >= 0x7fffffff)
        lex->reporter->slot2("chunk has too many lines", ReportCode00d9eb40(0x400024));
    ++lex->lineNumber;
}
