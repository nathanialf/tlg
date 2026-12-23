/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: whether either of the two names at 0x57d54b0 and 0x57d54b4 is in one of the three
 * arrays of names of the soldier's record at +0x340. Its callers are FUN_004315b0 and
 * FUN_0043c7b0. */
extern const Name D_57d54b0; /* derived name */
extern const Name D_57d54b4; /* derived name */

bool FUN_0045e660(SimpleSoldierAi2Ext *self) /* derived name */
{
    const Motion0043c0c0 *record = self->motion340;
    return record->has(D_57d54b0) || record->has(D_57d54b4);
}
