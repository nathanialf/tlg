/* the part of the character's record at +0x5f50 (Object016ac7c8 and Body0077bac0 name one record), 0x140
 * bytes up to the next int of the sensors' flags at +0x6090. That it is one object: FUN_007595d0, handed
 * its address (0x79d66a), clears eight bytes at +0x120 of it (0x759af6, 0x759b06). Names are derived */
#ifndef TLG_GAME_PART007595D0_H
#define TLG_GAME_PART007595D0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7620.h"

/* derived names: what the body holds at +0x6000 of the place it is drawn to, read by Object016ad9f8's
 * slot 9 (FUN_0079ce90): two heights, a point and a velocity, each with the int that says it is set */
struct Placement6000 { /* derived name */
    int hasHeight10;   /* +0x0 (0x79d20b) */
    u8 unknown4[0x8];
    float heightc;  /* +0xc (0x79d13b) */
    float height10; /* +0x10 (0x79d218) */
    u8 unknown14[0x10];
    int hasPoint; /* +0x24 (0x79d16a) */
    u8 unknown28[0x8];
    Float4A point; /* +0x30 (0x79d1be) */
    u8 unknown40[0x10];
    int hasVelocity; /* +0x50 (0x79d074) */
    u8 unknown54[0xc];
    Float4A velocity; /* +0x60 (0x79d087) */
};

struct Part007595d0 { /* derived name */
    int flags;        /* +0x0: the sensors' flags (0x71be82); bit 14 asks for placeRay (0x71d338) */
    u8 unknown4[0x80];
    /* +0x84, +0x88, +0x8c: the kinds of three messages about the array behind them: one
     * keeps the message (0x7211a6), one drops those kept with its second name (0x720b4a), one
     * empties the array and keeps itself alone (0x720caf) */
    Name addKind;
    Name removeKind;
    Name setKind;
    Array01343a80<Ref00503fb0<Counted007261e0>> kept; /* +0x90 */
    int current; /* +0xa8: the one picked, -1 for none (0x70b077; FUN_0079d640 reads it) */
    u8 unknownac[0x4];
    Placement6000 placement; /* +0xb0 */
    u8 unknown120[0x20];     /* +0x120: FUN_007595d0 clears the first eight bytes */
};

static_assert(sizeof(Part007595d0) == 0x140 && __builtin_offsetof(Part007595d0, addKind) == 0x84 &&
                  __builtin_offsetof(Part007595d0, kept) == 0x90 &&
                  __builtin_offsetof(Part007595d0, current) == 0xa8 &&
                  __builtin_offsetof(Part007595d0, placement) == 0xb0,
              "Part007595d0 layout");

#endif
