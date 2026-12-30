/* src/include/tlg_game_object057c9390.h: the game record the pointer at
 * 0x57c9390 holds, as the options menu and the treasure functions read it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT057C9390_H
#define TLG_GAME_OBJECT057C9390_H

#include "tlg_game_object016b1c18.h"

/* the record at +0x100 of D_57c9390 the sliders read and write: values
 * from 0 to 1 (or 0 to 2), shown as percentages */
struct Settings057c9390 { /* derived name */
    u8 unknown0[0x40];
    float unknown40;    /* +0x40 */
    float unknown44;    /* +0x44 */
    float unknown48;    /* +0x48 */
    unsigned unknown4c; /* +0x4c */
    float unknown50;    /* +0x50 */
    float unknown54;    /* +0x54 */
    float unknown58;    /* +0x58 */
};

struct Object00481ec0;

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Object00481ec0 *unknown900; /* +0x900: the soldiers (tlg_game_soldiers00481ec0.h) */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
    u8 unknown40[0x100 - 0x40];
    Settings057c9390 *unknown100; /* +0x100 */
    Object016b1c18 *unknown108;   /* +0x108: the save record (tlg_game_object016b1c18.h) */
};

extern Object057c9390 *D_57c9390;

#endif
