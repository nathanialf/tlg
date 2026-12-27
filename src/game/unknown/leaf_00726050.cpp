/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fieldtable.h"
#include "tlg_game_object016b85e0.h"

struct Object00726050 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
};

/* derived names: whether the field of the table's record 4 (0x57ca4e8) is
 * set in the word `index` of the node's component of the type at 0x57ca3d0;
 * true when the node has no such component */
int FUN_00726050(Object00726050 *self, unsigned index) /* derived name */
{
    if (Object01343880 *found = self->node->component(D_57ca3d0)) {
        if (!wordsOf(found)->value(4, index))
            return 0;
    }
    return 1;
}
