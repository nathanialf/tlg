/* src/include/tlg_game_treasure.h: the treasure state the treasure system's
 * script functions ("Treasure_*", registered by FUN_00a27090) read and write
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TREASURE_H
#define TLG_GAME_TREASURE_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"

struct lua_State;

/* derived names: one treasure of the system at 0x5827190, 0x58 bytes (the
 * search `imul rsi, rsi, 0x58` at 0xa27bc3): its name at +0x0, a second
 * name at +0x14 (compared with a script's name at 0xa27c10) and a third at
 * +0x20 (the string FUN_00a27ad0 returns). The rest is not traced. */
struct Treasure05827190 /* derived name */
{
    Name name0; /* +0x0 */
    u8 unknown4[0x10];
    Name unknown14; /* +0x14 */
    u8 unknown18[8];
    Name unknown20; /* +0x20 */
    u8 unknown24[0x34];
};

/* derived names: the treasure system the pointer at 0x5827190 holds: its
 * treasures at +0x38 (the count at +0x40, read by FUN_00a27400) */
struct TreasureTable05827190 /* derived name */
{
    /* the treasure named `name`, or null, the treasures indexed through a
     * signed index (`movsxd rsi, edx` at 0xa27bc0) and the name taken by
     * value (the copy's `lock inc` before the search at 0xa27b9e) */
    Treasure05827190 *find(Name name) /* derived name */
    {
        for (int i = 0; i < treasures.size(); ++i)
            if (treasures.at(i).name0 == name)
                return &treasures.at(i);
        return 0;
    }

    /* the treasure among those the treasure state names at +0x50 whose
     * name at +0x14 is `name`, or null (FUN_00a27ad0) */
    inline Treasure05827190 *findEquipped(Name name); /* derived name */

    u8 unknown0[0x30];
    int unknown30; /* +0x30: cleared by "SaveData_NewGame" (0x1b3032) and by FUN_00a26c10 (0xa26efd) */
    u8 unknown34[0x4];
    Array05943280<Treasure05827190> treasures; /* +0x38 */
    /* +0x50: the Names the script functions "IsTreasureEquipmentAblilities"
     * and "IsTreasureEquipmentHandAblilities" search (FUN_002a5810,
     * FUN_002a5950: `mov esi, [rdi+0x58]; mov rcx, [rdi+0x50]` at 0x2a5890
     * and 0x2a59d0) */
    Array05943280<Name> unknown50;

    /* whether the name is one of those at +0x50 (the name taken by value:
     * its copy's reference raised before the search, dropped after) */
    bool has(Name name) const /* derived name */
    {
        return unknown50.indexOf(name) >= 0;
    }
};

extern TreasureTable05827190 *D_5827190;

/* the save record at +0x108 (tlg_game_object016b1c18.h): its perpetual
 * data holds the count of treasures ("treasurePoint") and the four arrays
 * of names from +0x38, each cleared by FUN_00a27850 */
struct Treasures057c9390 { /* derived name: the game record's view here */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108 */
};

extern Treasures057c9390 *D_57c9390;

/* derived name: whether the treasure state's names at +0x50 hold the name,
 * taken by value (the copy's `lock inc` before the state is read, then its
 * release before the answer is tested: 0x883263 to 0x8832c3) */
inline bool isEquipped(Name name) /* derived name */
{
    return D_57c9390->unknown108->PerpetualData.get()->equipTreasures.indexOf(name) >= 0;
}

/* the name handed to the treasure state (leaf_00a278a0.cpp) */
void FUN_00a1c730(Object016ce308 *state, unsigned name); /* derived name */

/* derived name: the same with the name taken by value: the copy's `lock
 * inc` before the state is read, its release after the call (0x8832cf,
 * 0x8a1a27: ten of the eleven calls of FUN_00a1c730). Out of line
 * (leaf_00a278a0.cpp), the link inlines it and the executable keeps no copy:
 * its callers' units pass the copy's address, so no call after it is marked
 * a tail call there (TailCallElim's escape walk, which the link does not
 * run): FUN_00883240's slot 16 is a call and a return (0x88331e) */
void handTreasureName(Name name); /* derived name */

inline Treasure05827190 *TreasureTable05827190::findEquipped(Name name)
{
    const Array05943280<Name> &equipped =
        D_57c9390->unknown108->PerpetualData.get()->equipTreasures;
    for (const Name *entry = equipped.begin(); entry != equipped.end(); ++entry) {
        Treasure05827190 *treasure = find(*entry);
        if (treasure->unknown14 == name)
            return treasure;
    }
    return 0;
}

#endif
