/* src/include/tlg_game_windsendext.h: the component class whose type
 * registers as "WindSendExt" (game region; docs/TARGETS.md). The class and
 * field names in quotes are the registration's strings; every other name
 * here is derived. */
#ifndef TLG_GAME_WINDSENDEXT_H
#define TLG_GAME_WINDSENDEXT_H

#include <stddef.h>

#include "tlg_game_node.h"
#include "tlg_math.h"

/* the class of the type D_598a010 points to: FUN_00d74760 registers it
 * (FUN_00cbb0e0 at 0xd7634d: the name "WindSendExt", the parent
 * "EntityExt", the size 0xc0) with the field records "Flags" at +0x40,
 * "Pos" +0x50, "Vel" +0x60 and +0x70, "Radius2" +0x74, "Force" +0x78,
 * "Turbulence" +0x7c, "Blood" +0x80, "Dirty" +0x84, "Water" +0x88,
 * "BloodTime" +0x8c and "DirtyTime" +0x90 */
struct WindSendExt : Object01343880 {
    u8 unknown34[0xc];

    /* the bits of "Flags", by the names of its table (FUN_00d74760: 0xd749c7
     * to 0xd74ff6, then "Flags" itself at 0xd75070) */
    enum {
        RadialSB = 1 << 0,
        DirectiveSB = 1 << 1,
        HideSB = 1 << 2,
        PushSB = 1 << 3,
        PaintSB = 1 << 4,
        BristleSB = 1 << 5,
        GroomSB = 1 << 6,
        TypeGrass = 1 << 7,
        TypeFur = 1 << 8,
        TypeCharacter = 1 << 9,
        TypeEffect = 1 << 10,
        Disabled = 1 << 11,
        SetAndClear = 1 << 12,
        ShowDebug = 1 << 13
    };

    int Flags; /* +0x40 */
    u8 unknown44[0xc];
    Float4A Pos; /* +0x50 */
    u8 unknown60[0x60];
};

static_assert(offsetof(WindSendExt, Flags) == 0x40 && sizeof(WindSendExt) == 0xc0, "WindSendExt");

#endif
