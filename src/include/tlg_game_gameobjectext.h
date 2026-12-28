/* src/include/tlg_game_gameobjectext.h: the component class whose type
 * registers as "GameObjectExt" (game region; docs/TARGETS.md). The class
 * and field names in quotes are the registration's strings; every other
 * name here is derived. */
#ifndef TLG_GAME_GAMEOBJECTEXT_H
#define TLG_GAME_GAMEOBJECTEXT_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_math.h"

/* the class of the type D_581b510 points to: FUN_001bd010 registers it
 * (FUN_00cbb0e0 at 0x1c169e: the name "GameObjectExt", the parent
 * "EntityExt", the size 0xa0) with the field records "AliveTimeCount" at
 * +0x50, "Type" +0x54, "SubType" +0x58, "Flags" +0x5c, "Flags_Temp" +0x60,
 * "Attributes" +0x68, "References" +0x80 and "AliveTime" +0x98. A node's
 * record of a key (FUN_002a45c0) is one of these, found by its "Type" */
struct GameObjectExt : Object01343880 {
    /* +0x34: set while the table of the game objects holds the object (FUN_0081a530 sets it,
     * 0x81a5b3; FUN_00819d60 clears it, 0x819d99) */
    int unknown34;
    Name type38; /* +0x38: the Type it stands under in that table (derived name) */
    /* +0x3c: set, a volume judges the object though the volume has not
     * moved (0x83f46f) */
    int unknown3c;
    /* +0x40: the node's place as the table's last walk saw it (0x81a33f to 0x81a34e; derived name) */
    Float4A place40;
    float aliveTimeCount; /* +0x50: "AliveTimeCount", a float (record kind 4) */
    /* +0x54: "Type", the name FUN_002a45c0 finds the record by */
    Name name;
    /* +0x58: "SubType", which the scripts
     * Soldier_SoldierHelmet_TractionInvalidArea_Enter and _Leave assign
     * (FUN_0046f770, FUN_0046f980) */
    Name name58;
    /* +0x5c: "Flags"; a record with bit 1 set is passed over by FUN_01003640
     * and FUN_0126eb60; a dword (FUN_008eed30 stores 1 and 0 with `mov dword
     * ptr [rax + 0x5c]`, its readers' `test byte` narrowed) */
    unsigned flags5c;
    unsigned flagsTemp; /* +0x60: "Flags_Temp", flags (record kind 1) */
    u8 unknown64[0x4];
    /* +0x68: "Attributes", the objects of the record (FUN_0075e950 returns
     * the first one of the class of the type D_5826740 points to: the block
     * at +0x68, the count at +0x70) */
    Array05943280<Object016b9108 *> attributes;
    /* +0x80: "References", an array of references (record kind 0xc with
     * the array bit, as "Attributes") */
    Array05943280<Object016b9108 *> references;
    /* +0x98: "AliveTime", a float (record kind 4); +0x9c to 0xa0 is the
     * tail padding, where IndicatorGOExt registers "ExtraAttributes" */
    float aliveTime;
};

static_assert(offsetof(GameObjectExt, aliveTimeCount) == 0x50 &&
                  offsetof(GameObjectExt, name) == 0x54 &&
                  offsetof(GameObjectExt, name58) == 0x58 &&
                  offsetof(GameObjectExt, flags5c) == 0x5c &&
                  offsetof(GameObjectExt, flagsTemp) == 0x60 &&
                  offsetof(GameObjectExt, attributes) == 0x68 &&
                  offsetof(GameObjectExt, references) == 0x80 &&
                  offsetof(GameObjectExt, aliveTime) == 0x98 && sizeof(GameObjectExt) == 0xa0,
              "GameObjectExt");

#endif
