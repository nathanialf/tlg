/* src/include/tlg_game_owner00481010.h: the object at +0x18 of the soldiers'
 * link (leaf_00481010.cpp) (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OWNER00481010_H
#define TLG_GAME_OWNER00481010_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: the object at +0x18 of the one at +0x50 of the soldiers'
 * list: a name at +0x4e8 (copied by FUN_004ba110, 0x4ba13b), a locked array
 * of names at +0x508 (its count at +0x510 and lock at +0x51c, searched by
 * FUN_004ba110 under the lock, 0x4ba185 to 0x4ba287), the ints at +0x5ac
 * and +0x5b0 (FUN_00469f90) and at +0x5d8 */
struct Owner00481010 /* derived name */
{
    u8 unknown0[0x4e8];
    Name name4e8; /* +0x4e8 */
    u8 unknown4ec[0x1c];
    Array01343a80<Name> names508; /* +0x508 */
    u8 unknown520[0x8c];
    int unknown5ac; /* +0x5ac */
    int unknown5b0; /* +0x5b0 */
    u8 unknown5b4[0x24];
    int unknown5d8; /* +0x5d8 */
};

bool FUN_004ba110(Owner00481010 *owner); /* derived name */

#endif
