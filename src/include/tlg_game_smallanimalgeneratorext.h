/* src/include/tlg_game_smallanimalgeneratorext.h: the component class whose
 * type registers as "SmallAnimalGeneratorExt" (game region;
 * docs/TARGETS.md). The class and field names in quotes are the
 * registration's strings; every other name here is derived. */
#ifndef TLG_GAME_SMALLANIMALGENERATOREXT_H
#define TLG_GAME_SMALLANIMALGENERATOREXT_H

#include <stddef.h>

#include "tlg_game_node.h"

/* the class of the type D_57d9e90 points to: FUN_002370b0 registers it
 * (FUN_00cbb0e0 at 0x28d349: the name "SmallAnimalGeneratorExt", the
 * parent "EntityExt", the size 0x90) with the field records "flags" at
 * +0x3c, "gen_path" +0x40, "gen_num" +0x44, "gen_appear_range" +0x48,
 * "override_naviSensor" +0x4c, "override_gameObjectType_Animal" +0x50,
 * "Tag" +0x54, "useVisiblePortalBoxType" +0x58, "Entity" +0x60 and +0x68
 * and "specialType" +0x88 */
struct SmallAnimalGeneratorExt : Component00503fb0 {
    u8 unknown34[0x54];
    int specialType; /* +0x88: "specialType" (FUN_00503fb0's search wants 3) */
};

static_assert(offsetof(SmallAnimalGeneratorExt, specialType) == 0x88 &&
                  sizeof(SmallAnimalGeneratorExt) == 0x90,
              "SmallAnimalGeneratorExt");

#endif
