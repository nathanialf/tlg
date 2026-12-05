/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's test_then_block: `if` or `elseif` skipped, the
 * condition, `then` and the block, each step announced to the code
 * generator */
void FUN_00da0ee0(Parser00d9f400 *parser) /* derived name */
{
    parser->code->beginTestThen();
    nextToken(parser->lex);
    parser->code->beginCondition();
    expression(parser);
    parser->code->endCondition();
    checkNext(parser, 0x400012);
    parser->code->beginThen();
    parser->code->enterBlock(0);
    FUN_00d9f6f0(parser);
    parser->code->leaveBlock();
    parser->code->endTestThen();
}
