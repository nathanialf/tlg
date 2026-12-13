/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00228d90.cpp, leaf_00228ee0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00228d90(void *, const Name &name);
void FUN_00228ee0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2PulseManager */
extern Type00503fb0 *D_57ca840; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca858 (guard 0x57ca850), 0x57ca868 (guard 0x57ca860), 0x57ca878 (guard 0x57ca870), 0x57ca888 (guard 0x57ca880), 0x57ca898 (guard 0x57ca890), 0x57ca8a8 (guard 0x57ca8a0), 0x57c9c48 (guard 0x57c9c40), 0x57ca8b8 (guard 0x57ca8b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &sceneRootName() /* derived name */
{
    static Name D_57ca858("SceneRoot", false);
    return D_57ca858;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &gameObjectExtName() /* derived name */
{
    static Name D_57ca878("GameObjectExt", false);
    return D_57ca878;
}

inline const Name &electricityLocatorName() /* derived name */
{
    static Name D_57ca888("ElectricityLocator", false);
    return D_57ca888;
}

inline const Name &tricoEmitterName() /* derived name */
{
    static Name D_57ca898("TricoEmitter", false);
    return D_57ca898;
}

inline const Name &windSendExtName() /* derived name */
{
    static Name D_57ca8a8("WindSendExt", false);
    return D_57ca8a8;
}

inline const Name &debugGeometryName() /* derived name */
{
    static Name D_57c9c48("DebugGeometry", false);
    return D_57c9c48;
}

inline const Name &ai2PulseManagerName() /* derived name */
{
    static Name D_57ca8b8("Ai2PulseManager", false);
    return D_57ca8b8;
}

/* derived names: the registration of the class "Ai2PulseManager" under "Object" (0x670 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "srcBoneName" at +0x24 (kind 0xa); "srcAi2ExtName" at +0x28 (kind 0xa); "targetEntName" at +0x2c
 * (kind 0xa); "isStartEffect" at +0x30 (kind 0x0); "sleepEffectElapsedTime" at +0x34 (kind 0x4);
 * "isAimComplete" at +0x38 (kind 0x0); "aimCompleteRatio" at +0x3c (kind 0x4); "emblemEffect" at
 * +0xf0 (kind 0xc); "isEnableEmblemEffect" at +0xf8 (kind 0x0); "emblemLocator" at +0x100 (kind
 * 0xc); "pulseHitGameObj" at +0x108 (kind 0xc); "isEnablePulseHitGameObj" at +0x110 (kind 0x0);
 * "forceFieldElapsedTime" at +0x520 (kind 0x4); "forceFieldSetIdx" at +0x524 (kind 0x1);
 * "bulletForceFieldNum" at +0x528 (kind 0x1); "isEnableTailLight" at +0x52c (kind 0x0);
 * "srcElectricityLocatorExt" at +0x530 (kind 0xc); "dstElectricityLocatorExt" at +0x538 (kind 0xc);
 * "electricityLight" at +0x540 (kind 0xc); "isEnableElectricity" at +0x548 (kind 0x0);
 * "isLockElectricity" at +0x54c (kind 0x0); "heatRate" at +0x550 (kind 0x4); "elctShakeElapsedTime"
 * at +0x554 (kind 0x4); "hasBullets" at +0x570 (kind 0x0); "hasReserveBullets" at +0x574 (kind
 * 0x0); "bulletModel" at +0x578 (kind 0xc); "bulletMiddleModel" at +0x580 (kind 0xc);
 * "bulletSmallModel" at +0x588 (kind 0xc); "isRequestPulseHitParticle" at +0x590 (kind 0x0);
 * "isStartPulseHitParticle" at +0x594 (kind 0x0); "reqPulseHitMaterial" at +0x598 (kind 0x1);
 * "curPulseHitMaterial" at +0x59c (kind 0x1); "endPulseHitEmitters" at +0x5a0 (kind 0xc, flags
 * 0x10000); "endBullets" at +0x5b8 (kind 0xc, flags 0x10000); "charaWindSendExt" at +0x5d0 (kind
 * 0xc); "grassWindSendExt" at +0x5d8 (kind 0xc); "param_keepSleepEffectTime" at +0x5e8 (kind 0x4);
 * "param_forceFieldIntervalTime" at +0x5ec (kind 0x4); "param_elctShakeIntervalTime" at +0x5f0
 * (kind 0x4); "param_bulletSpeed" at +0x5f4 (kind 0x4); "param_bulletMinNum" at +0x5f8 (kind 0x0);
 * "param_bulletMaxNum" at +0x5fc (kind 0x0); "param_bulletTargetExtent" at +0x600 (kind 0x4);
 * "param_bulletScatteringMinRate" at +0x604 (kind 0x4); "param_bulletScatteringMaxRate" at +0x608
 * (kind 0x4); "param_bulletShockBallCharaRadius" at +0x60c (kind 0x4);
 * "param_bulletShockBallCharaForce" at +0x610 (kind 0x4); "param_bulletShockBallCharaLife" at
 * +0x614 (kind 0x0); "param_bulletShockBallGrassRadius" at +0x618 (kind 0x4);
 * "param_bulletShockBallGrassForce" at +0x61c (kind 0x4); "param_bulletShockBallGrassLife" at
 * +0x620 (kind 0x0); "param_electricityRedhotRadius" at +0x624 (kind 0x4);
 * "param_electricityRedhotThickness" at +0x628 (kind 0x4); "param_electricityHeatingColorTime" at
 * +0x62c (kind 0x4); "param_bulletRedhotRadius" at +0x630 (kind 0x4); "param_bulletRedhotThickness"
 * at +0x634 (kind 0x4); "param_bulletHeatingColorTime" at +0x638 (kind 0x4); "param_elctLightColor"
 * at +0x63c (kind 0x9); "param_bulletLightColor" at +0x644 (kind 0x9);
 * "param_elctLightColorShiftTime" at +0x64c (kind 0x5); "param_bulletLightColorShiftTime" at +0x654
 * (kind 0x5); "debugDisp" at +0x65c (kind 0x0); "debugGeometry" at +0x660 (kind 0xc); then the
 * registry's entry (0x22f0af) */
// NONMATCHING: module only: 5243/5246 in the wide mini with leaf_00d0c810.cpp, 25442 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00228ef0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57ca840) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("srcBoneName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("srcAi2ExtName", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("targetEntName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isStartEffect", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("sleepEffectElapsedTime", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAimComplete", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("aimCompleteRatio", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0xc, 0x0, Name("emblemEffect", false), sceneRootName(), 0xf0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isEnableEmblemEffect", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0xc, 0x0, Name("emblemLocator", false), entityName(), 0x100);
        fields.push(field);
        field.set(0xc, 0x0, Name("pulseHitGameObj", false), gameObjectExtName(), 0x108);
        fields.push(field);
        field.set(0x0, 0x0, Name("isEnablePulseHitGameObj", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("forceFieldElapsedTime", false), noTypeName(), 0x520);
        fields.push(field);
        field.set(0x1, 0x0, Name("forceFieldSetIdx", false), noTypeName(), 0x524);
        fields.push(field);
        field.set(0x1, 0x0, Name("bulletForceFieldNum", false), noTypeName(), 0x528);
        fields.push(field);
        field.set(0x0, 0x0, Name("isEnableTailLight", false), noTypeName(), 0x52c);
        fields.push(field);
        field.set(0xc, 0x0, Name("srcElectricityLocatorExt", false), electricityLocatorName(),
                  0x530);
        fields.push(field);
        field.set(0xc, 0x0, Name("dstElectricityLocatorExt", false), electricityLocatorName(),
                  0x538);
        fields.push(field);
        field.set(0xc, 0x0, Name("electricityLight", false), sceneRootName(), 0x540);
        fields.push(field);
        field.set(0x0, 0x0, Name("isEnableElectricity", false), noTypeName(), 0x548);
        fields.push(field);
        field.set(0x0, 0x0, Name("isLockElectricity", false), noTypeName(), 0x54c);
        fields.push(field);
        field.set(0x4, 0x0, Name("heatRate", false), noTypeName(), 0x550);
        fields.push(field);
        field.set(0x4, 0x0, Name("elctShakeElapsedTime", false), noTypeName(), 0x554);
        fields.push(field);
        field.set(0x0, 0x0, Name("hasBullets", false), noTypeName(), 0x570);
        fields.push(field);
        field.set(0x0, 0x0, Name("hasReserveBullets", false), noTypeName(), 0x574);
        fields.push(field);
        field.set(0xc, 0x0, Name("bulletModel", false), entityName(), 0x578);
        fields.push(field);
        field.set(0xc, 0x0, Name("bulletMiddleModel", false), entityName(), 0x580);
        fields.push(field);
        field.set(0xc, 0x0, Name("bulletSmallModel", false), entityName(), 0x588);
        fields.push(field);
        field.set(0x0, 0x0, Name("isRequestPulseHitParticle", false), noTypeName(), 0x590);
        fields.push(field);
        field.set(0x0, 0x0, Name("isStartPulseHitParticle", false), noTypeName(), 0x594);
        fields.push(field);
        field.set(0x1, 0x0, Name("reqPulseHitMaterial", false), noTypeName(), 0x598);
        fields.push(field);
        field.set(0x1, 0x0, Name("curPulseHitMaterial", false), noTypeName(), 0x59c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("endPulseHitEmitters", false), tricoEmitterName(), 0x5a0);
        fields.push(field);
        field.set(0xc, 0x10000, Name("endBullets", false), entityName(), 0x5b8);
        fields.push(field);
        field.set(0xc, 0x0, Name("charaWindSendExt", false), windSendExtName(), 0x5d0);
        fields.push(field);
        field.set(0xc, 0x0, Name("grassWindSendExt", false), windSendExtName(), 0x5d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_keepSleepEffectTime", false), noTypeName(), 0x5e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_forceFieldIntervalTime", false), noTypeName(), 0x5ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_elctShakeIntervalTime", false), noTypeName(), 0x5f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletSpeed", false), noTypeName(), 0x5f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("param_bulletMinNum", false), noTypeName(), 0x5f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("param_bulletMaxNum", false), noTypeName(), 0x5fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletTargetExtent", false), noTypeName(), 0x600);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletScatteringMinRate", false), noTypeName(), 0x604);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletScatteringMaxRate", false), noTypeName(), 0x608);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletShockBallCharaRadius", false), noTypeName(), 0x60c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletShockBallCharaForce", false), noTypeName(), 0x610);
        fields.push(field);
        field.set(0x0, 0x0, Name("param_bulletShockBallCharaLife", false), noTypeName(), 0x614);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletShockBallGrassRadius", false), noTypeName(), 0x618);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletShockBallGrassForce", false), noTypeName(), 0x61c);
        fields.push(field);
        field.set(0x0, 0x0, Name("param_bulletShockBallGrassLife", false), noTypeName(), 0x620);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_electricityRedhotRadius", false), noTypeName(), 0x624);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_electricityRedhotThickness", false), noTypeName(), 0x628);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_electricityHeatingColorTime", false), noTypeName(), 0x62c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletRedhotRadius", false), noTypeName(), 0x630);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletRedhotThickness", false), noTypeName(), 0x634);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_bulletHeatingColorTime", false), noTypeName(), 0x638);
        fields.push(field);
        field.set(0x9, 0x0, Name("param_elctLightColor", false), noTypeName(), 0x63c);
        fields.push(field);
        field.set(0x9, 0x0, Name("param_bulletLightColor", false), noTypeName(), 0x644);
        fields.push(field);
        field.set(0x5, 0x0, Name("param_elctLightColorShiftTime", false), noTypeName(), 0x64c);
        fields.push(field);
        field.set(0x5, 0x0, Name("param_bulletLightColorShiftTime", false), noTypeName(), 0x654);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugDisp", false), noTypeName(), 0x65c);
        fields.push(field);
        field.set(0xc, 0x0, Name("debugGeometry", false), debugGeometryName(), 0x660);
        fields.push(field);
        fields.lock.unlock();
        D_57ca840 = FUN_00cbb0e0(D_5945a38, ai2PulseManagerName(), D_5949950[0].index, 0x670,
                                 &fields, 0x100, FUN_00228d90, FUN_00228ee0, 0, 0);
    }
    D_16dc090 = saved;
}
