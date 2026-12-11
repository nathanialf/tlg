/* src/include/tlg_game_trophysetting.h: the trophies' thresholds, the
 * object FUN_00a285e0 returns (game region; docs/TARGETS.md). The executable
 * registers the class as "TrophySetting", 0x58 bytes, a child of the root
 * class (the type at 0x58272f0, registered in FUN_00a285e0 at 0xa29a0d),
 * with the twelve fields below: the class's and the fields' names are
 * facts. */
#ifndef TLG_GAME_TROPHYSETTING_H
#define TLG_GAME_TROPHYSETTING_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

class TrophySetting : public Object016b9108
{
  public:
    float speedrunLv3;        /* +0x24 */
    float speedrunLv2;        /* +0x28 */
    float speedrunLv1;        /* +0x2c */
    int soldierItemHit;       /* +0x30 */
    int soldierHelmetDefeat;  /* +0x34 */
    float soldierClingTime;   /* +0x38 */
    u8 soldierMinimumKill[4]; /* +0x3c: no reader in the tree yet; its type is not traced */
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
