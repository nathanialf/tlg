/* src/include/tlg_game_trophysetting.h: the trophies' thresholds, the
 * object FUN_00a285e0 returns (game region; docs/TARGETS.md). The executable
 * registers the class as "TrophySetting", 0x58 bytes, a child of the root
 * class (the type at 0x58272f0, registered in FUN_00a285e0 at 0xa29a0d),
 * with the twelve fields below: the class's and the fields' names are
 * facts. Its vtable is at 0x16b1c88 (stored by the creator FUN_00a28440;
 * slots 2 to 4 are the base's). One instance exists at a time: D_5827308
 * names it (stored at 0xa29bdb, read at 0xa28602 and 0xa29c0a) and its
 * destructor clears the pointer. */
#ifndef TLG_GAME_TROPHYSETTING_H
#define TLG_GAME_TROPHYSETTING_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

class TrophySetting : public Object016b9108
{
  public:
    /* inlined in the creator FUN_00a28440: the trophies' thresholds
     * (0xa2854d to 0xa285a1; the four counts from +0x3c one 16-byte store
     * from 0x153c730) */
    TrophySetting(const Name &name)
        : Object016b9108(name), speedrunLv3(25200.0f), speedrunLv2(18000.0f), speedrunLv1(10800.0f),
          soldierItemHit(20), soldierHelmetDefeat(10), soldierClingTime(30.0f),
          soldierMinimumKill(10), soldierPulseKill(20), soldierRescueKill(20),
          condorCatchBarrels(20), condorTailRescue(10), minimumPainCounter(3600.0f)
    {
    }

    virtual ~TrophySetting();

    float speedrunLv3;        /* +0x24 */
    float speedrunLv2;        /* +0x28 */
    float speedrunLv1;        /* +0x2c */
    int soldierItemHit;       /* +0x30 */
    int soldierHelmetDefeat;  /* +0x34 */
    float soldierClingTime;   /* +0x38 */
    int soldierMinimumKill;   /* +0x3c: 10 in the constructor; no reader in the tree yet */
    int soldierPulseKill;     /* +0x40 */
    int soldierRescueKill;    /* +0x44 */
    int condorCatchBarrels;   /* +0x48 */
    int condorTailRescue;     /* +0x4c */
    float minimumPainCounter; /* +0x50 */
};

static_assert(sizeof(TrophySetting) == 0x58 &&
                  __builtin_offsetof(TrophySetting, minimumPainCounter) == 0x50,
              "TrophySetting's registered size");

TrophySetting *FUN_00a285e0(); /* derived name */

#endif
