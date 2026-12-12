/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aec68.h"
#include "tlg_game_target004ad600.h"

/* FUN_00837640, the complete destructor (tlg_game_object016aec68.h): when
 * the object holds the manager's counts, the count at +0xc8 lowered (its
 * reference at +0x88 cleared when it runs out) and the count at +0xc4
 * lowered if it is not zero (FUN_004aebc0 called), the manager found again
 * each time (the chain read twice), and the flag cleared; then the members
 * released, last first, and Object0082f900's destructor. FUN_00838080,
 * slot 1, is the deleting one. */
Object016aec68::~Object016aec68()
{
    if (managerHeld) {
        Manager004ae010 *manager = D_57c9390->unknown38->unknown900->unknown88;
        if (--manager->unknownC8 <= 0)
            manager->held88.clear();
        manager = D_57c9390->unknown38->unknown900->unknown88;
        if (manager->unknownC4) {
            --manager->unknownC4;
            FUN_004aebc0(manager);
        }
        managerHeld = 0;
    }
}

/* FUN_008373c0, the constructor (called by the creator FUN_00830e50):
 * TimerExt's (Object0082f900) in line, then the settings' defaults in the
 * order of the members; the needler's two rates and the clearing of
 * TimerExt's mark at +0x16 come last. */
// NONMATCHING: mini with leaf_0139e0d0.cpp and leaf_00cb65f0.cpp 8/87 (round 1792B, one compile); every value and store place read from the base (0x8373c0), the order of the stores the base's but their grouping not: (1) +0x28 to +0x37 one 16-byte fill where the base stores +0x28, +0x30, +0x34 apart (leaf_0083cf60.cpp's class: TimerExt's dead vptr store keeps the first MemCpyOpt from merging them; the link stage's MemCpyOpt runs again after DSE removed it, which the base's build does not show); (2) the vectorizer's groups of the constant runs differ (here +0x98 xmm, +0xa8 dword, +0xac ymm where the base has +0x98 ymm, +0xb8 xmm, +0xc8 dword; +0x130 ymm and +0x150 xmm for xmm, dword, xmm; +0x1bc one xmm {5, 6, 0, 0} for two qwords; +0x21c xmm, +0x234 ymm for one ymm and dwords).
Object016aec68::Object016aec68(const Name &name)
    : Object0082f900(name), unknown68(0), hitWaveNear(1.0f), hitWaveFar(3.0f), hitWaveSpeed(25.0f),
      hitWaveScale(0.02f), unknown80(), damageMax(0.2f), damageMin(0.01f), damageRate(0.0f),
      spikeExp(1.0f), spikeWave(20.0f, 7.0f), spikeScroll(0.05f, 0.1f), pointAmount(0.25f),
      pointSpeed(0.6f), pointLo(1.7f), pointHi(4.0f), pointExp(4.0f), unknownd0(), pointRate(0.0f),
      unknowne4(0.0f), blobInterval(0.6f), blobRate(0.0f), blobApply(0.05f),
      specDir(1.0f, 1.0f, 0.0f, 0.0f), specExp(32.0f), rimExp(12.0f), darkDomeSize(0.1f, 12.0f),
      darkDomeWarnSize(2.75f), darkDomeAttackSize(2.0f), darkDomeTriggerStopTime(0.5f),
      darkDomeHealFastSpeed(0.1f), darkDomeHealSlowSpeed(0.005f), darkDomeDamageSpeed(0.02f),
      darkDomeIdlingSpeed(0.1f), unknown154(0.0f), darkDomeScale(12.0f), unknown15c(0.0f),
      unknown160(0.0f), darkDomeRotSpeed(10.0f), darkDomeStatus(0), darkDomeMode(0),
      darkDomeTransMin(0.85f), darkDomeTransMax(1.0f), darkDomeTransExp(8.0f), attackPhase(0),
      attackOutVelo(5.0f), managerHeld(0), needlerFirstAttack(5), needlerFirstMax(6), unknown1c4(0),
      unknown1c8(0), brainCoreRot(0.0f), brainCoreRotSpeed(40.0f), brainCoreScale(2.1f),
      brainCoreDieScale(1.0f, 4.0f), brainCoreDieSpeed(0.25f, 0.18f), brainCoreDieEpsilon(0.0005f),
      unknown238(0.0f), brainCoreEndTime(2.0f), unknown240(1.0f), brainCoreTriggerLight(100.0f),
      brainCoreBlink(0.0f), unknown24c(0.0f), brainCoreBlinkHz(0.7f),
      brainCoreBlinkMinMax(1.5f, 10.0f), unknown25c(1)
{
    needlerHzAttack = 20.0f;
    needlerHzBreak = 40.0f;
    flags16 &= ~1;
}
