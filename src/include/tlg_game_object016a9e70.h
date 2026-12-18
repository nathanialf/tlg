/* src/include/tlg_game_object016a9e70.h: the class whose vtable is at
 * 0x16a9e70 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016A9E70_H
#define TLG_GAME_OBJECT016A9E70_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16a9e70 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_0047e4e0): it stores the vtable, releases its Name at +0x248, then
 * tail-calls its base's destructor (0xc55550). FUN_00490090, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_00490030.cpp
 * emits the vtable. The other members are not traced.
 * Registered as "SoldiersEntity" (regs.txt: 0x270 bytes, parent "Entity",
 * FUN_00490100 0x49a171), every field named there; its creator FUN_0047e4e0
 * inlines the constructor after the base's 0xc55320. */
class Object016a9e70 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the Name's
     * constructor (its store first, 0x47e60e), then the fields set in the body
     * (0x47e619..0x47e64e), the integers before the floats: the floats' vector
     * store (0x47e64e) ends the run, so the three dwords +0x260..+0x268 stay
     * apart as the base's */
    Object016a9e70(const Name &name) : Object016b85e0(name)
    {
        debugDisp = 0;
        debugDispSoldier = 0;
        debugSuspend = 0;
        debugSoldier = 0x80;
        debugEnableNeckHeightDiff = 0;
        debugUseTwoHandsCapture = 1;
        debugNeverDying = 0;
        debugPartsParticle = 1;
        debugNeckHeightDiff = 0.0f;
        debugThowSpearIntervalTimeAL = -1.0f;
        debugThowSpearIntervalTimeCHBefore = -1.0f;
        debugThowSpearIntervalTimeCHAfter = -1.0f;
    }

    virtual ~Object016a9e70();

  private:
    unsigned debugDisp;                       /* +0x238: "debugDisp" */
    unsigned debugDispSoldier;                /* +0x23c: "debugDispSoldier" */
    unsigned debugSuspend;                    /* +0x240: "debugSuspend" */
    unsigned debugSoldier;                    /* +0x244: "debugSoldier" */
    Name debugControlCommand;                 /* +0x248: "debugControlCommand" */
    int debugEnableNeckHeightDiff;            /* +0x24c: "debugEnableNeckHeightDiff" */
    float debugNeckHeightDiff;                /* +0x250: "debugNeckHeightDiff" */
    float debugThowSpearIntervalTimeAL;       /* +0x254: "debugThowSpearIntervalTimeAL" (sic) */
    float debugThowSpearIntervalTimeCHBefore; /* +0x258: "debugThowSpearIntervalTimeCHBefore" */
    float debugThowSpearIntervalTimeCHAfter;  /* +0x25c: "debugThowSpearIntervalTimeCHAfter" */
    int debugUseTwoHandsCapture;              /* +0x260: "debugUseTwoHandsCapture" */
    int debugNeverDying;                      /* +0x264: "debugNeverDying" */
    int debugPartsParticle;                   /* +0x268: "debugPartsParticle" */
};

extern Type00503fb0 *D_57d6660; /* derived name: the type of Object016a9e70 */

#endif
