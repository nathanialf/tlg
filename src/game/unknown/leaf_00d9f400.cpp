/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's check_match: the token closing what `who` opened on
 * the line `where` read, else an error naming both when they are on
 * different lines */
// NONMATCHING: the stack guard's GOT address: the base keeps the entry's load live (rdx, copied
// to r14 around the read of the next token and on the "expected" path, reloaded only after the
// long message, with `where` in r14d there and self in r15); the build reloads it once at the
// check (self r14, where r15d). MachineCSE merges the loads in both (dump of the build); the
// difference is the allocator's split
void FUN_00d9f400(Parser00d9f400 *parser, int who, int what, int where) /* derived name */
{
    if (!testNext(parser, what)) {
        if (where == static_cast<int>(parser->lex->lineNumber)) {
            errorExpected(parser, what);
        } else {
            char whoText[128];
            tokenToString(who, whoText);
            char whatText[128];
            tokenToString(what, whatText);
            char message[256];
            FUN_00d95b60(message, sizeof(message), "%s expected (to close %s at line %i)", whatText,
                         whoText, where);
            parser->reporter->error(message);
        }
    }
}
