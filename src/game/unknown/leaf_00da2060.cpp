/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's recfield: a record field of a table constructor, its
 * key a name or an expression in brackets (Lua's yindex, closed by
 * check_match at the line it opened), then '=' and its value */
void FUN_00da2060(Parser00d9f400 *parser) /* derived name */
{
    parser->code->beginRecordField();
    if (parser->lex->currentToken().token == 0x400022) {
        parser->code->nameKey(parser->lex->currentToken().string);
        nextToken(parser->lex);
    } else {
        const int line = parser->lex->lineNumber;
        nextToken(parser->lex);
        parser->code->beginIndex();
        expression(parser);
        parser->code->endIndex();
        FUN_00d9f400(parser, '[', ']', line);
    }
    checkNext(parser, '=');
    parser->code->beginFieldValue();
    expression(parser);
    parser->code->endRecordField();
}
