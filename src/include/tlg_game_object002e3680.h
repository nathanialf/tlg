/* src/include/tlg_game_object002e3680.h: the registered "CondorAi2ActiveMove"
 * as far as its resets read it (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT002E3680_H
#define TLG_GAME_OBJECT002E3680_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: one of five 0xb0-byte slots from +0xa0 of the object
 * below (`imul r12, r13, 0xb0` at 0x2e3760); only the fields its reset
 * touches are typed */
struct Slot002e3680 { /* derived name */
    u8 unknown0[0x30];
    float unknown30; /* +0x30: -1 */
    int unknown34;   /* +0x34: -1 */
    u8 unknown38[0x48];
    u64 unknown80; /* +0x80 */
    u8 unknown88[0x10];
    AtomicRef0045c470<Counted00c14bc0> held98; /* +0x98 */
    u64 unknownA0;                             /* +0xa0 */
    u8 unknownA8[0x8];
};

/* derived names: the object FUN_002e3100 and FUN_002e38f0 reset: eight
 * counted references from +0x28 (registered as an Entity and an
 * Ai2InstructionEntity four times over), a list of counted references at
 * +0x68 and one at +0x88, the five slots, and a counted reference
 * with a word after it at +0x410. active, direction and autoStartTime are
 * registered names (FUN_002370b0). The registered
 * "CondorAi2ActiveMove" (0x440 bytes), which the condor holds at +0x780 */
class Object002e3680 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknownc[0x18];
    int active;                                         /* +0x24 */
    AtomicRef0045c470<Counted00c14bc0> held28;          /* +0x28 */
    AtomicRef0045c470<Counted00c14bc0> held30;          /* +0x30 */
    AtomicRef0045c470<Counted00c14bc0> held38;          /* +0x38 */
    AtomicRef0045c470<Counted00c14bc0> held40;          /* +0x40 */
    AtomicRef0045c470<Counted00c14bc0> held48;          /* +0x48 */
    AtomicRef0045c470<Counted00c14bc0> held50;          /* +0x50 */
    AtomicRef0045c470<Counted00c14bc0> held58;          /* +0x58 */
    AtomicRef0045c470<Counted00c14bc0> held60;          /* +0x60 */
    Array05943280<Ref00503fb0<Counted00c14bc0>> list68; /* +0x68 */
    int direction;                                      /* +0x80 */
    float autoStartTime;                                /* +0x84 */
    Array05943280<Ref00503fb0<Counted00c14bc0>> list88; /* +0x88 */
    Slot002e3680 slots[5];                              /* +0xa0 */
    AtomicRef0045c470<Counted00c14bc0> held410;         /* +0x410 */
    int unknown418;                                     /* +0x418 */
};

/* derived name: the move put back; called by FUN_002e38f0 (0x2e594c) and
 * FUN_00301810 (0x301c86) */
void FUN_002e3100(Object002e3680 *move);

/* derived name: the second list, the slots and the last reference put back
 * (leaf_002e3680.cpp) */
void FUN_002e3680(Object002e3680 *object);

#endif
