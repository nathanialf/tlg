/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9a90.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (func_004294d0.cpp, leaf_00423710.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_004233f0(void *, const Name &name);
void FUN_00423710(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PlayerAi2SensorExt */
extern Type00503fb0 *D_57d44f0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d4518 (guard 0x57d4510), 0x57d4528 (guard 0x57d4520)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &playerAi2SensorExtName() /* derived name */
{
    static Name D_57d4518("PlayerAi2SensorExt", false);
    return D_57d4518;
}

inline const Name &sensorExtName() /* derived name */
{
    static Name D_57d4528("SensorExt", false);
    return D_57d4528;
}

/* derived names: the registration of the class "PlayerAi2SensorExt" under "SensorExt" (0x270 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "attachingInterestName" at +0x160 (kind 0xa, flags 0x3); "previousAttachedInterestName" at +0x164 (kind 0xa, flags 0x3); "approachInterestName" at +0x168 (kind 0xa, flags 0x3); "approachTimeCount" at +0x170 (kind 0x4, flags 0x3); "isApproachDummy" at +0x174 (kind 0x0, flags 0x3); "isPossibleApproach" at +0x178 (kind 0x0, flags 0x3); "isPossibleApproachDummy" at +0x17c (kind 0x0, flags 0x3); "isContinousApproach" at +0x180 (kind 0x0, flags 0x3); "possibleApproachDistance" at +0x224 (kind 0x4, flags 0x3); "possibleApproachSubType" at +0x228 (kind 0xa, flags 0x3); "approachDummyTargetName" at +0x220 (kind 0xa, flags 0x3); "approachOrAttachingDirection" at +0x230 (kind 0x7, flags 0x3); "approachOrAttachingDistance" at +0x244 (kind 0x4, flags 0x3); "approachOrAttachingHeight" at +0x240 (kind 0x4, flags 0x3); "approachOrAttachingHeightByLiftPa" at +0x248 (kind 0x4, flags 0x3); "approachOrAttachingBaseHeightByLiftPa" at +0x24c (kind 0x4, flags 0x3); "approachOrAttachingAngle" at +0x250 (kind 0x4, flags 0x3); "approachOrAttachingAngleToHit" at +0x254 (kind 0x4, flags 0x3); "approachOrAttachingSubType" at +0x258 (kind 0xa, flags 0x3); "approachOrAttachingActiveConstraint" at +0x260 (kind 0x0, flags 0x3); "approachOrAttachingRigidBodyType" at +0x25c (kind 0x0, flags 0x3, on the table approachOrAttachingRigidBodyTypeNames); "triggerAttached" at +0x184 (kind 0x0, flags 0x3); "triggerAutoDettached" at +0x188 (kind 0x0, flags 0x3); "condorPlayToyAttached" at +0x18c (kind 0x0, flags 0x3); "condorPlayToyAutoDettached" at +0x190 (kind 0x0, flags 0x3); "featherAttached" at +0x194 (kind 0x0, flags 0x3); "attachingFeatherName" at +0x198 (kind 0xa, flags 0x3); "colorSprayAttached" at +0x19c (kind 0x0, flags 0x3); "colorEraserAttached" at +0x1a0 (kind 0x0, flags 0x3); "tricoAccessoryAttached" at +0x1a4 (kind 0x0, flags 0x3); "fakeTriggerAttached" at +0x1a8 (kind 0x0, flags 0x3); "fakeTriggerAutoDettached" at +0x1ac (kind 0x0, flags 0x3); "handyMirrorAttached" at +0x1b0 (kind 0x0, flags 0x3); "handyMirrorAutoDettached" at +0x1b4 (kind 0x0, flags 0x3); "findBySoldier" at +0x1b8 (kind 0x0, flags 0x3); "findSoldier" at +0x1bc (kind 0x0, flags 0x3); "pullOutSpearApproachInrange" at +0x1c0 (kind 0x0, flags 0x3); "isTired" at +0x1c4 (kind 0x0, flags 0x3); "isCursed" at +0x1c8 (kind 0x0, flags 0x3); "grabInputFlag" at +0x1cc (kind 0x0, flags 0x3); "isSpeaking" at +0x1d0 (kind 0x0, flags 0x3); "emotionType" at +0x1d4 (kind 0x1, flags 0x3); "Stamina_CurVal" at +0x1d8 (kind 0x4, flags 0x3); "Oxygen_CurVal" at +0x204 (kind 0x4, flags 0x3); then the registry's entry (0x427b13) */
void FUN_00423720()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d44f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x3, Name("attachingInterestName", false), noTypeName(), 0x160);
        fields.push(field);
        field.set(0xa, 0x3, Name("previousAttachedInterestName", false), noTypeName(), 0x164);
        fields.push(field);
        field.set(0xa, 0x3, Name("approachInterestName", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachTimeCount", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x0, 0x3, Name("isApproachDummy", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x0, 0x3, Name("isPossibleApproach", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x0, 0x3, Name("isPossibleApproachDummy", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x0, 0x3, Name("isContinousApproach", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x4, 0x3, Name("possibleApproachDistance", false), noTypeName(), 0x224);
        fields.push(field);
        field.set(0xa, 0x3, Name("possibleApproachSubType", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0xa, 0x3, Name("approachDummyTargetName", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x7, 0x3, Name("approachOrAttachingDirection", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachOrAttachingDistance", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachOrAttachingHeight", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachOrAttachingHeightByLiftPa", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachOrAttachingBaseHeightByLiftPa", false), noTypeName(),
                  0x24c);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachOrAttachingAngle", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x3, Name("approachOrAttachingAngleToHit", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0xa, 0x3, Name("approachOrAttachingSubType", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x0, 0x3, Name("approachOrAttachingActiveConstraint", false), noTypeName(),
                  0x260);
        fields.push(field);
        field.setNamed(0x0, 0x3, &D_5946a60, Name("approachOrAttachingRigidBodyType", false),
                       0x25c);
        fields.push(field);
        field.set(0x0, 0x3, Name("triggerAttached", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x0, 0x3, Name("triggerAutoDettached", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x0, 0x3, Name("condorPlayToyAttached", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x0, 0x3, Name("condorPlayToyAutoDettached", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x0, 0x3, Name("featherAttached", false), noTypeName(), 0x194);
        fields.push(field);
        field.set(0xa, 0x3, Name("attachingFeatherName", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x0, 0x3, Name("colorSprayAttached", false), noTypeName(), 0x19c);
        fields.push(field);
        field.set(0x0, 0x3, Name("colorEraserAttached", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x0, 0x3, Name("tricoAccessoryAttached", false), noTypeName(), 0x1a4);
        fields.push(field);
        field.set(0x0, 0x3, Name("fakeTriggerAttached", false), noTypeName(), 0x1a8);
        fields.push(field);
        field.set(0x0, 0x3, Name("fakeTriggerAutoDettached", false), noTypeName(), 0x1ac);
        fields.push(field);
        field.set(0x0, 0x3, Name("handyMirrorAttached", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x0, 0x3, Name("handyMirrorAutoDettached", false), noTypeName(), 0x1b4);
        fields.push(field);
        field.set(0x0, 0x3, Name("findBySoldier", false), noTypeName(), 0x1b8);
        fields.push(field);
        field.set(0x0, 0x3, Name("findSoldier", false), noTypeName(), 0x1bc);
        fields.push(field);
        field.set(0x0, 0x3, Name("pullOutSpearApproachInrange", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x0, 0x3, Name("isTired", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x0, 0x3, Name("isCursed", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x0, 0x3, Name("grabInputFlag", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x0, 0x3, Name("isSpeaking", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x1, 0x3, Name("emotionType", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x3, Name("Stamina_CurVal", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x3, Name("Oxygen_CurVal", false), noTypeName(), 0x204);
        fields.push(field);
        fields.lock.unlock();
        D_57d44f0 = FUN_00cbb0e0(D_5945a38, playerAi2SensorExtName(), sensorExtName().index, 0x270,
                                 &fields, 0x100, FUN_004233f0, FUN_00423710, 0, 0);
    }
    D_16dc090 = saved;
}
