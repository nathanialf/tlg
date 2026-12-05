/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_lex.h"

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
