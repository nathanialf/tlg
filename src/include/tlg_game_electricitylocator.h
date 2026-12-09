/* src/include/tlg_game_electricitylocator.h: the component class whose type
 * registers as "ElectricityLocator" (game region; docs/TARGETS.md). The
 * class and field names in quotes are the registration's strings; every
 * other name here is derived. */
#ifndef TLG_GAME_ELECTRICITYLOCATOR_H
#define TLG_GAME_ELECTRICITYLOCATOR_H

#include <stddef.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* the class of the type D_581b260 points to: FUN_001bd010 registers it
 * (FUN_00cbb0e0 at 0x1c3e18: the name "ElectricityLocator", the parent
 * "EntityExt", the size 0x48) with the field records "flags" at +0x34,
 * "type" +0x38, "locatorName" +0x3c and "settingsName" +0x40 */
struct ElectricityLocator : Component00503fb0 {
    unsigned flags34;  /* +0x34: "flags" */
    int type;          /* +0x38: "type" */
    Name locatorName;  /* +0x3c: "locatorName" */
    Name settingsName; /* +0x40: "settingsName" */
};

static_assert(offsetof(ElectricityLocator, flags34) == 0x34 &&
                  offsetof(ElectricityLocator, locatorName) == 0x3c &&
                  sizeof(ElectricityLocator) == 0x48,
              "ElectricityLocator");

#endif
