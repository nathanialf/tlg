/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's funcargs: the arguments of a call in parentheses, a
 * table constructor or a string, the call coded at the line it began */
void FUN_00da2600(Parser00d9f400 *parser) /* derived name */
{
    const int line = parser->lex->lineNumber;
    parser->code->beginArguments();
    switch (parser->lex->currentToken().token) {
    case '(':
        if (parser->lex->lineNumber != parser->lex->lastLine)
            parser->reporter->error("ambiguous syntax (function call x new statement)");
        nextToken(parser->lex);
        if (parser->lex->currentToken().token == ')') {
            parser->code->noArguments();
        } else {
            parser->code->beginArgumentList();
            FUN_00da1a60(parser);
            parser->code->endArgumentList();
        }
        FUN_00d9f400(parser, '(', ')', line);
        break;
    case '{':
        parser->code->tableArgument();
        FUN_00da2410(parser);
        break;
    case 0x400023:
        parser->code->stringArgument(parser->lex->currentToken().string);
        nextToken(parser->lex);
        break;
    default:
        parser->reporter->error("function arguments expected");
        break;
    }
    parser->code->endArguments(line);
}
