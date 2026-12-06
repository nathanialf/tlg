/* src/include/tlg_sndx_node.h: a node of the sound runtime's tree (game
 * region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md), as
 * FUN_00edd740, FUN_00ede020 and FUN_00ee5950 read it. Every name here is
 * derived. */
#ifndef TLG_SNDX_NODE_H
#define TLG_SNDX_NODE_H

#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_types.h"

/* derived names: a node of the runtime's tree: its state bits at +0xe4 (bit
 * 1 or 2 one of two exclusive states, the others one bit per state), its
 * flags at +0xb8 (bit 0: state 3 is not taken, bit 1: state 3 stops at it)
 * and the list of its children (the link at +0x48 holds the first, each
 * child's link at +0x18 the next one). The other fields are not traced. */
struct SndxNode00edd740;

struct SndxLink00edd740 { /* derived name */
    u8 unknown0[0x10];
    SndxNode00edd740 *next; /* +0x10 */
};

/* derived name: what a kind of node does (the record at +0x90); the other
 * places are other units' (leaf_00ede520.cpp, leaf_00eddfb0.cpp) */
struct SndxNodeOps00edd740 { /* derived name */
    u8 unknown0[0x50];
    void (*volumeSet)(SndxNode00edd740 *node, float volume); /* +0x50 */
};

struct SndxNode00edd740 { /* derived name */
    u8 unknown0[0x18];
    SndxLink00edd740 *sibling; /* +0x18 */
    u8 unknown20[0x10];
    SndxLink00edd740 *next; /* +0x30: the next node of the runtime's list (FUN_00ee5950) */
    u8 unknown38[0x10];
    SndxLink00edd740 *children; /* +0x48 */
    u8 unknown50[0x40];
    const SndxNodeOps00edd740 *ops; /* +0x90 */
    u32 owner;                      /* +0x98: FUN_00ee5950 takes the nodes of the caller's own */
    u8 unknown9c[0x4];
    Object00efb0a0 *object; /* +0xa0: the object of the resource it plays */
    u8 unknowna8[0x4];
    u32 sound; /* +0xac: the kind and index of what it plays (FUN_00ee5950) */
    u8 unknownb0[0x8];
    u32 flags;     /* +0xb8 */
    u32 unknownbc; /* +0xbc: bit 21, the node scales its children's volume */
    u8 unknownc0[0x24];
    u8 states; /* +0xe4 */
    u8 unknowne5[0x53];
    float childVolume; /* +0x138 */
};

/* derived name: the state FUN_00ede020 sets: 8 bytes of its frame (the state
 * at rbp-0x20 under the guard at rbp-0x18, the volume kept at rbp-0x24), of
 * which the state alone is written; what the other four hold is not traced */
struct SndxStateChange00ede020 { /* derived name */
    int state;
    int unknown4;
};

int FUN_00edd740(SndxNode00edd740 *node, const int *state, int unknown); /* derived name */

#endif
