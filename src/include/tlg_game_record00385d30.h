/* src/include/tlg_game_record00385d30.h: a record FUN_003806f0 builds and
 * hands to FUN_00387060 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_RECORD00385D30_H
#define TLG_GAME_RECORD00385D30_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived name: what the record below refers to at +0x50; its position is read at 0x387179 */
struct Place00387060 {
    u8 unknown0[0x30];  /* not traced */
    Float4A position30; /* +0x30 */
};

/* derived names: FUN_00385d30 constructs a record that FUN_003806f0
 * builds: its fields in member order (1 at +0x28, the largest float at
 * +0x5c), the array of 16-byte vectors at +0x68 with its lock and the three
 * ints after it, then the array emptied with room for 16 vectors
 * (tlg_game_array.h's clear(size)). The bytes not named are not set here;
 * what the fields hold is not traced. */
struct Record00385d30 { /* derived name */
    Record00385d30();

    u8 unknown0[0x20];              /* not traced */
    void *unknown20;                /* +0x20 */
    int unknown28;                  /* +0x28 */
    u8 unknown2c[0x24];             /* not traced */
    const Place00387060 *unknown50; /* +0x50 */
    int unknown58;                  /* +0x58 */
    float unknown5c;                /* +0x5c */
    u8 unknown60[0x8];              /* not traced */
    Array01343a80<Vec4> vectors;    /* +0x68, copied whole (0x387154) */
    int unknown80;                  /* +0x80 */
    int unknown84;                  /* +0x84 */
    Name name88;                    /* +0x88 */
};

#endif
