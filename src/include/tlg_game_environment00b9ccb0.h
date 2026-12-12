/* src/include/tlg_game_environment00b9ccb0.h: the environments the game
 * finds by name ("_default_env", "_init_env") and the objects their settings
 * are copied to (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ENVIRONMENT00B9CCB0_H
#define TLG_GAME_ENVIRONMENT00B9CCB0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_object016b9108.h"

/* derived name: a colour of four bytes and a float an environment's
 * settings hold together, copied as one (the destination's address formed
 * before the value is read, as a Float4A's copy, where a single word's
 * value is read first); FUN_0084c470 blends the bytes one by one, the last
 * first, and the float */
struct Pair00849160 { /* derived name */
    u8 colour[4];     /* +0x0 */
    float y;          /* +0x4 */
};

/* derived names: what an environment holds at +0x2b0, as FUN_00849160 and
 * FUN_0084a0a0 copy it (every field moved as it is; the floats are FUN_0084c470's)
 * and FUN_00b9ccb0 reads its flags */
struct Settings00b9ccb0 { /* derived name */
    u8 unknown0[0x50];
    float unknown50; /* +0x50 */
    float unknown54; /* +0x54 */
    u8 unknown58[0x90 - 0x58];
    Float4A unknown90; /* +0x90 */
    u8 unknowna0[0xf4 - 0xa0];
    float unknownf4; /* +0xf4 */
    float unknownf8; /* +0xf8 */
    u8 unknownfc[0x150 - 0xfc];
    Float4A unknown150;      /* +0x150 */
    Float4A unknown160;      /* +0x160 */
    Pair00849160 unknown170; /* +0x170 */
    Pair00849160 unknown178; /* +0x178 */
    Pair00849160 unknown180; /* +0x180 */
    float unknown188;        /* +0x188 */
    float unknown18c;        /* +0x18c */
    float unknown190;        /* +0x190 */
    u8 unknown194[0x1a0 - 0x194];
    Float4A unknown1a0; /* +0x1a0 */
    u8 unknown1b0[0x1e0 - 0x1b0];
    float unknown1e0; /* +0x1e0 */
    u8 unknown1e4[0x268 - 0x1e4];
    float unknown268; /* +0x268 */
    u8 unknown26c[0x2ec - 0x26c];
    u32 flags; /* +0x2ec */
};

/* derived name: an environment of the type at 0x59391e8, its settings at
 * +0x2b0 */
struct Environment00b9ccb0 : Object016b9108 { /* derived name */
    u8 unknown24[0x2b0 - 0x24];
    Settings00b9ccb0 *settings; /* +0x2b0 */
};

extern const Type00503fb0 *D_59391e8; /* derived name: the environment's type */

/* derived names: the block an environment's settings are copied into, at
 * +0x38 of the object that holds it (the same offsets in the two objects
 * of the environments' manager, +0xc8 and +0xd0 of Object016aeff0) */
struct Parameters00849160 { /* derived name */
    u8 unknown0[0x24];
    float unknown24; /* +0x24 */
    float unknown28; /* +0x28 */
    u8 unknown2c[0x4];
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40 */
    float unknown44;   /* +0x44 */
    float unknown48;   /* +0x48 */
    u8 unknown4c[0x4];
    Float4A unknown50; /* +0x50 */
    float unknown60;   /* +0x60 */
    u8 unknown64[0xc];
    Float4A unknown70;      /* +0x70 */
    Float4A unknown80;      /* +0x80 */
    Pair00849160 unknown90; /* +0x90 */
    Pair00849160 unknown98; /* +0x98 */
    Pair00849160 unknowna0; /* +0xa0 */
    float unknowna8;        /* +0xa8 */
    float unknownac;        /* +0xac */
    float unknownb0;        /* +0xb0 */
    u32 flags;              /* +0xb4: which fields are set (FUN_0084c470) */
};

/* derived names: the object that holds the block, a float at +0x40 (30 from
 * FUN_00849160) and an int at +0x44 (-1 from it) */
struct Holder00849160 : Object016b9108 { /* derived name */
    u8 unknown24[0x38 - 0x24];
    Parameters00849160 *parameters; /* +0x38 */
    float unknown40;                /* +0x40 */
    int unknown44;                  /* +0x44 */
};

#endif
