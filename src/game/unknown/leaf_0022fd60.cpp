/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7978.h"
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

extern Type00503fb0 *D_598a010; /* derived name: WindSendExt's type */

/* FUN_0022f260, the constructor: the fields and the parameters at their
 * first values, the query reset, room made for sixteen spent emitters and
 * bullets and for the most bullets in flight, the force fields' first
 * values, the two wind objects made, switched off; the force fields are then
 * cleared whole. The three names are made from an empty C string: that their zero
 * was not known to this file is read from the parameters' run, whose first 16
 * stores begin at +0x5e8 (0x22f425) and end at +0x624 (0x22f494), the next at
 * +0x628 (0x22f49f): 16 counted stores stand ahead of it, the three names' and
 * isStartEffect's among them, which Name() joins into one zero of 16 bytes. The
 * spelling of the call is INFERRED: the link folds it to the zeros at 0x22f299 */
// NONMATCHING: 497 of 506 at the base's 2,815 bytes: before the second wind is made the base reads the
// manager and the type (0x22fc38, 0x22fc3f) ahead of the first wind's Flags and Pos stores (0x22fc50,
// 0x22fc5b), this text behind them; everything else is the base's. The same order stands at four sites of
// CustomProxyExt's constructor (0x70cab8, not written). Which source gives it is not known.
Object016a7978::Object016a7978(const Name &name)
    : Object016b9108(name), srcBoneName(Name::intern("")), srcAi2ExtName(Name::intern("")),
      targetEntName(Name::intern("")), isStartEffect(0), sleepEffectElapsedTime(-1.0f),
      isAimComplete(0), aimCompleteRatio(0.0f), isEnableEmblemEffect(0), isEnablePulseHitGameObj(0),
      forceFieldElapsedTime(0.0f), forceFieldSetIdx(0), bulletForceFieldNum(1),
      isEnableTailLight(0), isEnableElectricity(0), isLockElectricity(0), heatRate(0.0f),
      elctShakeElapsedTime(0.0f), hasBullets(0), hasReserveBullets(0), isRequestPulseHitParticle(0),
      isStartPulseHitParticle(0), reqPulseHitMaterial(0), curPulseHitMaterial(0), charaWindLife(0),
      grassWindLife(0), param_keepSleepEffectTime(0.3f), param_forceFieldIntervalTime(0.3f),
      param_elctShakeIntervalTime(0.5f), param_bulletSpeed(50.0f), param_bulletMinNum(4),
      param_bulletMaxNum(6), param_bulletTargetExtent(0.0f), param_bulletScatteringMinRate(0.01f),
      param_bulletScatteringMaxRate(0.06f), param_bulletShockBallCharaRadius(15.0f),
      param_bulletShockBallCharaForce(1.4f), param_bulletShockBallCharaLife(1),
      param_bulletShockBallGrassRadius(15.0f), param_bulletShockBallGrassForce(8.0f),
      param_bulletShockBallGrassLife(20), param_electricityRedhotRadius(1.0f),
      param_electricityRedhotThickness(0.8f), param_electricityHeatingColorTime(0.5f),
      param_bulletRedhotRadius(3.0f), param_bulletRedhotThickness(2.0f),
      param_bulletHeatingColorTime(0.01f), param_elctLightColor(0xb3, 0x66, 0x99, 0xff),
      elctLightColorScale(64.0f), param_bulletLightColor(0xb3, 0x66, 0x99, 0xff),
      bulletLightColorScale(256.0f), param_elctLightColorShiftTime(1.5f, 2.0f),
      param_bulletLightColorShiftTime(1.5f, 0.2f), debugDisp(0)
{
    query40.reset();
    endPulseHitEmitters.clear(16);
    endBullets.clear(16);
    entries.clear(param_bulletMaxNum);
    for (int slot = 0; slot < 4; ++slot)
        for (int side = 0; side < 2; ++side) {
            ForceField00a12cb0 &field = forceFields[slot][side];
            field.f_mode = 0;
            field.s_type = 0;
            field.s_radius = 8.0f;
            field.c_mag = 50.0f;
            field.c_attenuation = 0.75f;
            field.c_lifespan = 0.3f;
            field.c_delay = 0.0f;
        }
    charaWindSendExt.set(static_cast<Object016d25b0 *>(D_5945a38->object(Name(), D_598a010)));
    charaWindSendExt.get()->Flags |= Object016d25b0::RadialSB | Object016d25b0::TypeCharacter |
                                     Object016d25b0::Disabled | Object016d25b0::ShowDebug;
    charaWindSendExt.get()->Pos.set(0.0f, 0.0f, 0.0f, 0.0f);
    grassWindSendExt.set(static_cast<Object016d25b0 *>(D_5945a38->object(Name(), D_598a010)));
    grassWindSendExt.get()->Flags |= Object016d25b0::RadialSB | Object016d25b0::TypeGrass |
                                     Object016d25b0::Disabled | Object016d25b0::ShowDebug;
    grassWindSendExt.get()->Pos.set(0.0f, 0.0f, 0.0f, 0.0f);
    memset(forceFields, 0, sizeof(forceFields));
}

/* derived name: the complete destructor: each entry that holds a node
 * hands it to FUN_00c57220 and empties its reference by compare-and-swap
 * (FUN_00231020's loop, the index signed: `movsxd rax, r13d`), the pool
 * closed and its reference emptied, then the members released, last first (the entries through
 * their destructor 0x1347ab0, the two arrays through 0x134f620), and the
 * root's destructor inlined. FUN_002307b0 is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016a7978::~Object016a7978()
{
    for (unsigned i = 0; i < entries.size(); ++i) {
        if (entries.at(i).node.get()) {
            FUN_00c57220(entries.at(i).node.get());
            entries.at(i).node.clear();
        }
    }
    debugGeometry.closeAndClear();
}
