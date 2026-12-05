/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's explist1: expressions separated by commas, each but
 * the last put in the next register; returns their count */
int FUN_00da1a60(Parser00d9f400 *parser) /* derived name */
{
    int n = 1;
    expression(parser);
    while (testNext(parser, ',')) {
        parser->code->toNextRegister();
        expression(parser);
        ++n;
    }
    return n;
}
