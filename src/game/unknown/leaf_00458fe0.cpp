/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: FUN_00481c10 gives a soldier its group (+0x3a8), whose
 * name (+0x0) becomes the soldier's at +0x3e4, the name at 0x57d4f60
 * without a group (leaf_00ac5eb0.cpp's fallback subtype). */
extern const Name D_57d4f60; /* derived name: the subtype of a soldier without one */

/* FUN_00458fe0 */
void SimpleSoldierAi2Ext::setRecord(Record00458fe0 *record)
{
    this->record = record;
    if (record)
        name3e4 = record->name;
    else
        name3e4 = D_57d4f60;
}
