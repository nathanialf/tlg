/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's listfield */
static inline void listField(Parser00d9f400 *parser)
{
    parser->code->beginListField();
    expression(parser);
    parser->code->endListField();
}

/* derived name: Lua's constructor: the fields between braces, a name
 * followed by '=' or a bracket a record field, else a list item; the token
 * after the opening brace and after each separator read at the loop's top */
// NONMATCHING: equal but the separators' test: the base tests ';' first, here the two compares of
// one load become a switch whose two cases (one target, equal weights) are lowered in value order,
// ',' first (SelectionDAGBuilder lowerWorkItem sorts by weight). With checknext and two testnexts
// the order is the base's but the separators' token copy keeps its own pointer and the three
// next() blocks do not merge into the base's one
void FUN_00da2410(Parser00d9f400 *parser) /* derived name */
{
    const int line = parser->lex->lineNumber;
    parser->code->beginConstructor();
    check(parser, '{');
    do {
        nextToken(parser->lex);
        if (parser->lex->currentToken().token == '}')
            break;
        parser->code->closeListField();
        switch (parser->lex->currentToken().token) {
        case 0x400022: {
            LexState00d9eb40 *lex = parser->lex;
            lookAhead(lex);
            if (lex->lookahead.token != '=')
                listField(parser);
            else
                FUN_00da2060(parser);
            break;
        }
        case '[':
            FUN_00da2060(parser);
            break;
        default:
            listField(parser);
            break;
        }
    } while (parser->lex->currentToken().token == ',' || parser->lex->currentToken().token == ';');
    FUN_00d9f400(parser, '{', '}', line);
    parser->code->endConstructor();
}
