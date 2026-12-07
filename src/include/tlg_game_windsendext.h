/* src/include/tlg_game_windsendext.h: the component class whose type
 * registers as "WindSendExt" (game region; docs/TARGETS.md). The class and
 * field names in quotes are the registration's strings; every other name
 * here is derived. */
#ifndef TLG_GAME_WINDSENDEXT_H
#define TLG_GAME_WINDSENDEXT_H

#include <stddef.h>

#include "tlg_game_node.h"

/* the class of the type D_598a010 points to: FUN_00d74760 registers it
 * (FUN_00cbb0e0 at 0xd7634d: the name "WindSendExt", the parent
 * "EntityExt", the size 0xc0) with the field records "ShowDebug" at +0x40,
 * "Pos" +0x50, "Vel" +0x60 and +0x70, "Radius2" +0x74, "Force" +0x78,
 * "Turbulence" +0x7c, "Blood" +0x80, "Dirty" +0x84, "Water" +0x88,
 * "BloodTime" +0x8c and "DirtyTime" +0x90 */
struct WindSendExt : Component00503fb0 {
    u8 unknown34[0xc];
    /* +0x40: "ShowDebug"; FUN_00456f30 sets its flag 0x800 */
    int showDebug;
    u8 unknown44[0x7c];
};

static_assert(offsetof(WindSendExt, showDebug) == 0x40 && sizeof(WindSendExt) == 0xc0,
              "WindSendExt");

#endif
