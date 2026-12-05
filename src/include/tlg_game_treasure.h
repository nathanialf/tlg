/* src/include/tlg_game_treasure.h: the treasure state the treasure system's
 * script functions ("Treasure_*", registered by FUN_00a27090) read and write
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TREASURE_H
#define TLG_GAME_TREASURE_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"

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

    u8 unknown0[0x38];
    Array05943280<Treasure05827190> treasures; /* +0x38 */
};

extern TreasureTable05827190 *D_5827190;

/* derived names: the treasure state at +0x30 of the record at +0x108 of the
 * game record at 0x57c9390: the count of treasures at +0x30 and four arrays
 * of names from +0x38 (each cleared by FUN_00a27850) */
struct TreasureState00a27400 /* derived name */
{
    u8 unknown0[0x30];
    int unknown30;                 /* +0x30 */
    Array05943280<Name> opened;    /* +0x38: derived name */
    Array05943280<Name> unknown50; /* +0x50 */
    Array05943280<Name> unknown68; /* +0x68 */
    Array05943280<Name> unknown80; /* +0x80 */
};

struct TreasureHolder057c9390 { /* derived name */
    u8 unknown0[0x30];
    TreasureState00a27400 *treasure; /* +0x30: derived name */
};

struct Treasures057c9390 { /* derived name: the game record's view here */
    u8 unknown0[0x108];
    TreasureHolder057c9390 *unknown108; /* +0x108 */
};

extern Treasures057c9390 *D_57c9390;

inline Treasure05827190 *TreasureTable05827190::findEquipped(Name name)
{
    const Array05943280<Name> &equipped = D_57c9390->unknown108->treasure->unknown50;
    for (const Name *entry = equipped.begin(); entry != equipped.end(); ++entry) {
        Treasure05827190 *treasure = find(*entry);
        if (treasure->unknown14 == name)
            return treasure;
    }
    return 0;
}

#endif
