/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Havok Script's `hmake <name> { ... }` (reserved word
 * 0x400017): the structure's name, then its fields as a table constructor,
 * between the code generator's beginMake and endMake */
void FUN_00da22b0(Parser00d9f400 *parser) /* derived name */
{
    nextToken(parser->lex);
    check(parser, 0x400022);
    ScriptString016bb0c0 *const name = parser->lex->currentToken().string;
    parser->code->beginMake(name);
    nextToken(parser->lex);
    FUN_00da2410(parser);
    parser->code->endMake();
}
