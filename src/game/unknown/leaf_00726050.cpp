/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_fieldtable.h"

/* derived names: whether the field of the table's record 4 (0x57ca4e8) is
 * set in the word `index` of the node's component of the type at 0x57ca3d0;
 * true when the node has no such component. Set in a record of hits (func_007253f0.cpp), which
 * hands it an object of the record's (FUN_00b95110, 0xb95301) */
int FUN_00726050(Counted00760920 *object, unsigned index)
{
    if (Object01343880 *found = object->node->component(D_57ca3d0)) {
        if (!wordsOf(found)->value(4, index))
            return 0;
    }
    return 1;
}
