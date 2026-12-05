/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_parser.h"

/* derived name: Lua's restassign: the targets of an assignment after the
 * first, then the values (too many targets for the depth reported) */
void FUN_00da27b0(Parser00d9f400 *parser, int variables) /* derived name */
{
    parser->code->beginAssignment(variables);
    if (testNext(parser, ',')) {
        parser->code->beginTarget();
        int call = 0;
        FUN_00da29b0(parser, &call);
        if (parser->depth + variables > 128)
            parser->reporter->error("too many variables in an assignment");
        parser->code->endTarget();
        FUN_00da27b0(parser, variables + 1);
    } else {
        parser->code->beginValues();
        checkNext(parser, '=');
        const int count = FUN_00da1a60(parser);
        parser->code->endValues(count);
    }
    parser->code->endAssignment(variables);
}
