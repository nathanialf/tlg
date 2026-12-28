/* src/include/tlg_game_record0095be70.h: the record a particle renderable fills for its drawing (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0095BE70_H
#define TLG_GAME_RECORD0095BE70_H

#include "tlg_game_object016b8a10.h"
#include "tlg_game_object016b91f0.h"

/* derived names: the particle's material, the material it is drawn with, and the choices made from
 * the renderable's fields (FUN_00959ad0, FUN_0095be70) */
struct Record0095be70 { /* derived name */
    u8 unknown0[0x10];
    Object016b91f0 *particleMaterial; /* +0x10 */
    u8 unknown18[0x8];
    int unknown20;
    int unknown24;
    int unknown28;
    int unknown2c;
    int unknown30;
    int unknown34;
    int unknown38;
    int unknown3c;
    int unknown40;
    u8 unknown44[0x4];
    int unknown48;
    int unknown4c;
    int unknown50;
    u8 unknown54[0x4];
    Object016b8a10 *material; /* +0x58: its bits 0 to 2 at +0x78 the blend mode */
    int unknown60;
    u8 unknown64[0x8];
    int unknown6c;
    u8 unknown70[0x4];
    u32 unknown74; /* +0x74: the lighting */
    int unknown78;
};

#endif
