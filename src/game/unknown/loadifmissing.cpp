/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bda38.h"

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived name: a node a look-up did not find is found, or made, by its name
 * in the record at +0x38 of the object the pointer at 0x5938c40 holds. No
 * address of its own: in line behind the look-up in FUN_00503b30 (0x503bd9),
 * in FUN_004d0dc0 (0x4d1335 on) and four times in FUN_007fa080 (the first at
 * 0x7fba48) */
void loadIfMissing(Object016b9108 *&node, const Name &name)
{
    if (!node)
        FUN_00d44120(D_5938c40->unknown38, &node, name, 0);
}
