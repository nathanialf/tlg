/* src/include/tlg_game_object016b1c88.h: the class whose vtable is at 0x016b1c88 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016B1C88_H
#define TLG_GAME_OBJECT016B1C88_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b1c88
 * (config/vtables.derived.base.txt, stored by FUN_00a28440), derived from
 * Object016b9108: its slots 2 to 4 are the base's. One instance exists at a
 * time: D_5827308 names it (stored at 0xa29bdb, read at 0xa28602 and
 * 0xa29c0a) and its destructor clears the pointer. Its own fields from
 * +0x24 are not traced. */
class Object016b1c88 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a28440 (TrophySetting, regs 0x58272f0:
     * 0x58 bytes): the trophies' thresholds (0xa2854d to 0xa285a1; the
     * four counts from +0x3c one 16-byte store from 0x153c730) */
    Object016b1c88(const Name &name)
        : Object016b9108(name), speedrunLv3(25200.0f), speedrunLv2(18000.0f), speedrunLv1(10800.0f),
          soldierItemHit(20), soldierHelmetDefeat(10), soldierClingTime(30.0f),
          soldierMinimumKill(10), soldierPulseKill(20), soldierRescueKill(20),
          condorCatchBarrels(20), condorTailRescue(10), minimumPainCounter(3600.0f)
    {
    }

    virtual ~Object016b1c88();

  private:
    float speedrunLv3;        /* +0x24 */
    float speedrunLv2;        /* +0x28 */
    float speedrunLv1;        /* +0x2c */
    u32 soldierItemHit;       /* +0x30 */
    u32 soldierHelmetDefeat;  /* +0x34 */
    float soldierClingTime;   /* +0x38 */
    int soldierMinimumKill;   /* +0x3c */
    u32 soldierPulseKill;     /* +0x40 */
    u32 soldierRescueKill;    /* +0x44 */
    u32 condorCatchBarrels;   /* +0x48 */
    u32 condorTailRescue;     /* +0x4c */
    float minimumPainCounter; /* +0x50 */
};

#endif
