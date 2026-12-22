/* src/include/tlg_game_state0140cfe0.h: the three-state step of a track
 * (FUN_0140cfe0 and its copy FUN_01491520; game region, docs/TARGETS.md),
 * read from their bytes. Every name here is derived. */
#ifndef TLG_GAME_STATE0140CFE0_H
#define TLG_GAME_STATE0140CFE0_H

#include "tlg_game_fade013e7030.h"

/* derived names: the control at +0x228 of the track's owner as this state
 * reads it: a flag at +0x1c and a mode at +0x20. The rest is not traced. */
struct OwnerControl0140cfe0 { /* derived name */
    u8 unknown0[0x1c];
    int unknown1c; /* +0x1c */
    int mode;      /* +0x20 */
};

/* derived names: an entry of 0x960 bytes of the owner, indexed by the
 * state's index; only its flag (at +0x1c34 of the owner for the first) is
 * read */
struct OwnerEntry0140cfe0 { /* derived name */
    int active;
    u8 unknown4[0x95c];
};

struct Owner0140cfe0 { /* derived name */
    u8 unknown0[0x228];
    OwnerControl0140cfe0 *control; /* +0x228 */
    u8 unknown230[0x1a04];
    OwnerEntry0140cfe0 entries[1]; /* +0x1c34 */
};

/* derived names: the track the state belongs to: its owner at +0x8 and its
 * fade control at +0x10 (whose step it reads) */
struct Track0140cfe0 { /* derived name */
    u8 unknown0[0x8];
    Owner0140cfe0 *owner;         /* +0x8 */
    FadeControl013e7030 *control; /* +0x10 */
};

/* derived names: the three values the state copies when it starts */
struct Source0140cfe0 { /* derived name */
    u8 unknown0[0x4];
    int unknown4; /* +0x4 */
    u8 unknown8[0x4];
    int unknownc;  /* +0xc */
    int unknown10; /* +0x10 */
};

/* derived names: the state FUN_010c79e0 steps three of (and FUN_012d3850, its copy) (0x2d0 apart): the
 * track at +0x0, the owner's entry index at +0x8, a value at +0x2c copied
 * to +0x54 on a start with the source's three, whether it is enabled at
 * +0xe0, whether it fired at +0xe4, the state at +0x110 (0 off, 1
 * started, 2 running) and the time to the next firing at +0x170 */
struct State0140cfe0 {    /* derived name */
    Track0140cfe0 *track; /* +0x0 */
    int index;            /* +0x8 */
    u8 unknownc[0x20];
    int unknown2c; /* +0x2c */
    u8 unknown30[0x24];
    int unknown54; /* +0x54 */
    int unknown58; /* +0x58 */
    int unknown5c; /* +0x5c */
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    u8 unknown68[0x78];
    int enabled; /* +0xe0 */
    int fired;   /* +0xe4 */
    u8 unknowne8[0x28];
    int state; /* +0x110 */
    u8 unknown114[0x5c];
    float time; /* +0x170 */
};

#endif
