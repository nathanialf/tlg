/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_holder057ca570.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_003f70d0.cpp, leaf_003f7220.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_003f70d0(void *, const Name &name);
void FUN_003f7220(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PlayerAi2Ext */
extern Type00503fb0 *D_57d35a8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d35b8 (guard 0x57d35b0), 0x57d35c8 (guard 0x57d35c0), 0x57d35d8 (guard 0x57d35d0), 0x57d3458 (guard 0x57d3450), 0x57d35e8 (guard 0x57d35e0), 0x57d2a90 (guard 0x57d2a88), 0x57d35f8 (guard 0x57d35f0), 0x57cd060 (guard 0x57cd058)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &playerAi2InstructionName() /* derived name */
{
    static Name D_57d35b8("PlayerAi2Instruction", false);
    return D_57d35b8;
}

inline const Name &playerAi2ParamManagerName() /* derived name */
{
    static Name D_57d35c8("PlayerAi2ParamManager", false);
    return D_57d35c8;
}

inline const Name &playerAi2StruggleName() /* derived name */
{
    static Name D_57d35d8("PlayerAi2Struggle", false);
    return D_57d35d8;
}

inline const Name &playerAi2ApproachInterestName() /* derived name */
{
    static Name D_57d3458("PlayerAi2ApproachInterest", false);
    return D_57d3458;
}

inline const Name &playerAi2GazeName() /* derived name */
{
    static Name D_57d35e8("PlayerAi2Gaze", false);
    return D_57d35e8;
}

inline const Name &playerAi2ActionWorkName() /* derived name */
{
    static Name D_57d2a90("PlayerAi2ActionWork", false);
    return D_57d2a90;
}

inline const Name &playerAi2ExtName() /* derived name */
{
    static Name D_57d35f8("PlayerAi2Ext", false);
    return D_57d35f8;
}

inline const Name &ai2ExtName() /* derived name */
{
    static Name D_57cd060("Ai2Ext", false);
    return D_57cd060;
}

/* derived names: the registration of the class "PlayerAi2Ext" under "Ai2Ext" (0x650 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "virtualPadDir" at +0x520 (kind 0x7, flags 0x0); "virtualPadDirIsMs" at +0x548 (kind 0x0, flags 0x0); "virtualPadPressButtonNames" at +0x530 (kind 0xa, flags 0x10000); "parentCondorAttr" at +0x558 (kind 0x0, flags 0x0, on the table the object at 0x57ca570 leads to); "nearCondorAttr" at +0x560 (kind 0x0, flags 0x0, on the table the object at 0x57ca570 leads to); "parentCondor" at +0x54c (kind 0x0, flags 0x0); "parentCondorRough" at +0x550 (kind 0x0, flags 0x0); "parentCondorName" at +0x55c (kind 0xa, flags 0x0); "isParentTail" at +0x564 (kind 0x0, flags 0x0); "isCarryTail" at +0x568 (kind 0x0, flags 0x0); "instruction" at +0x570 (kind 0xc, flags 0x0); "paramManager" at +0x578 (kind 0xc, flags 0x0); "struggle" at +0x580 (kind 0xc, flags 0x0); "approachInterest" at +0x588 (kind 0xc, flags 0x0); "gaze" at +0x590 (kind 0xc, flags 0x0); "action" at +0x598 (kind 0xc, flags 0x0); "actWork" at +0x5a0 (kind 0xc, flags 0x0); "previousHaveItem" at +0x640 (kind 0x0, flags 0x0); "attachingInterestName" at +0x5a8 (kind 0xa, flags 0x0); "previousAttachedInterestName" at +0x5ac (kind 0xa, flags 0x0); "approachInterestName" at +0x5b0 (kind 0xa, flags 0x0); "possibleApproachInterestName" at +0x5b4 (kind 0xa, flags 0x0); "approachTimeCount" at +0x5b8 (kind 0x4, flags 0x0); "isApproachDummy" at +0x5bc (kind 0x0, flags 0x0); "isPossibleApproach" at +0x5c0 (kind 0x0, flags 0x0); "isPossibleApproachDummy" at +0x5c4 (kind 0x0, flags 0x0); "isContinousApproach" at +0x5c8 (kind 0x0, flags 0x0); "triggerAttached" at +0x5cc (kind 0x0, flags 0x0); "triggerAutoDettached" at +0x5d0 (kind 0x0, flags 0x0); "condorPlayToyAttached" at +0x5d4 (kind 0x0, flags 0x0); "condorPlayToyAutoDettached" at +0x5d8 (kind 0x0, flags 0x0); "featherAttached" at +0x5dc (kind 0x0, flags 0x0); "attachingFeatherName" at +0x5e0 (kind 0xa, flags 0x0); "colorSprayAttached" at +0x5e4 (kind 0x0, flags 0x0); "colorEraserAttached" at +0x5e8 (kind 0x0, flags 0x0); "tricoAccessoryAttached" at +0x5ec (kind 0x0, flags 0x0); "fakeTriggerAttached" at +0x5f0 (kind 0x0, flags 0x0); "fakeTriggerAutoDettached" at +0x5f4 (kind 0x0, flags 0x0); "handyMirrorAttached" at +0x5f8 (kind 0x0, flags 0x0); "handyMirrorAutoDettached" at +0x5fc (kind 0x0, flags 0x0); "findBySoldier" at +0x600 (kind 0x0, flags 0x0); "findSoldier" at +0x604 (kind 0x0, flags 0x0); "pullOutSpearApproachInrange" at +0x608 (kind 0x0, flags 0x0); "isTired" at +0x60c (kind 0x0, flags 0x0); "grabInputFlag" at +0x614 (kind 0x0, flags 0x0); "isSpeaking" at +0x618 (kind 0x0, flags 0x0); "emotionType" at +0x61c (kind 0x1, flags 0x0); then the registry's entry (0x3fbaaf) */
void FUN_003f7230()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d35a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("virtualPadDir", false), noTypeName(), 0x520);
        fields.push(field);
        field.set(0x0, 0x0, Name("virtualPadDirIsMs", false), noTypeName(), 0x548);
        fields.push(field);
        field.set(0xa, 0x10000, Name("virtualPadPressButtonNames", false), noTypeName(), 0x530);
        fields.push(field);
        /* the condor attributes' table, the base at +0x68 of the object the
         * reference at 0x57ca570 leads to, read once for both fields (0x3f7819,
         * +0x68 at 0x3f78b7, kept in r14) */
        const Table007d8e60 &condorAttr =
            **static_cast<Holder057ca570 *>(D_57ca570.get())->object28;
        field.setNamed(0x0, 0x0, &condorAttr, Name("parentCondorAttr", false), 0x558);
        fields.push(field);
        field.setNamed(0x0, 0x0, &condorAttr, Name("nearCondorAttr", false), 0x560);
        fields.push(field);
        field.set(0x0, 0x0, Name("parentCondor", false), noTypeName(), 0x54c);
        fields.push(field);
        field.set(0x0, 0x0, Name("parentCondorRough", false), noTypeName(), 0x550);
        fields.push(field);
        field.set(0xa, 0x0, Name("parentCondorName", false), noTypeName(), 0x55c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isParentTail", false), noTypeName(), 0x564);
        fields.push(field);
        field.set(0x0, 0x0, Name("isCarryTail", false), noTypeName(), 0x568);
        fields.push(field);
        field.set(0xc, 0x0, Name("instruction", false), playerAi2InstructionName(), 0x570);
        fields.push(field);
        field.set(0xc, 0x0, Name("paramManager", false), playerAi2ParamManagerName(), 0x578);
        fields.push(field);
        field.set(0xc, 0x0, Name("struggle", false), playerAi2StruggleName(), 0x580);
        fields.push(field);
        field.set(0xc, 0x0, Name("approachInterest", false), playerAi2ApproachInterestName(),
                  0x588);
        fields.push(field);
        field.set(0xc, 0x0, Name("gaze", false), playerAi2GazeName(), 0x590);
        fields.push(field);
        field.set(0xc, 0x0, Name("action", false), D_5949950[0], 0x598);
        fields.push(field);
        field.set(0xc, 0x0, Name("actWork", false), playerAi2ActionWorkName(), 0x5a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("previousHaveItem", false), noTypeName(), 0x640);
        fields.push(field);
        field.set(0xa, 0x0, Name("attachingInterestName", false), noTypeName(), 0x5a8);
        fields.push(field);
        field.set(0xa, 0x0, Name("previousAttachedInterestName", false), noTypeName(), 0x5ac);
        fields.push(field);
        field.set(0xa, 0x0, Name("approachInterestName", false), noTypeName(), 0x5b0);
        fields.push(field);
        field.set(0xa, 0x0, Name("possibleApproachInterestName", false), noTypeName(), 0x5b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("approachTimeCount", false), noTypeName(), 0x5b8);
        fields.push(field);
        field.set(0x0, 0x0, Name("isApproachDummy", false), noTypeName(), 0x5bc);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPossibleApproach", false), noTypeName(), 0x5c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPossibleApproachDummy", false), noTypeName(), 0x5c4);
        fields.push(field);
        field.set(0x0, 0x0, Name("isContinousApproach", false), noTypeName(), 0x5c8);
        fields.push(field);
        field.set(0x0, 0x0, Name("triggerAttached", false), noTypeName(), 0x5cc);
        fields.push(field);
        field.set(0x0, 0x0, Name("triggerAutoDettached", false), noTypeName(), 0x5d0);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorPlayToyAttached", false), noTypeName(), 0x5d4);
        fields.push(field);
        field.set(0x0, 0x0, Name("condorPlayToyAutoDettached", false), noTypeName(), 0x5d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("featherAttached", false), noTypeName(), 0x5dc);
        fields.push(field);
        field.set(0xa, 0x0, Name("attachingFeatherName", false), noTypeName(), 0x5e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("colorSprayAttached", false), noTypeName(), 0x5e4);
        fields.push(field);
        field.set(0x0, 0x0, Name("colorEraserAttached", false), noTypeName(), 0x5e8);
        fields.push(field);
        field.set(0x0, 0x0, Name("tricoAccessoryAttached", false), noTypeName(), 0x5ec);
        fields.push(field);
        field.set(0x0, 0x0, Name("fakeTriggerAttached", false), noTypeName(), 0x5f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("fakeTriggerAutoDettached", false), noTypeName(), 0x5f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("handyMirrorAttached", false), noTypeName(), 0x5f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("handyMirrorAutoDettached", false), noTypeName(), 0x5fc);
        fields.push(field);
        field.set(0x0, 0x0, Name("findBySoldier", false), noTypeName(), 0x600);
        fields.push(field);
        field.set(0x0, 0x0, Name("findSoldier", false), noTypeName(), 0x604);
        fields.push(field);
        field.set(0x0, 0x0, Name("pullOutSpearApproachInrange", false), noTypeName(), 0x608);
        fields.push(field);
        field.set(0x0, 0x0, Name("isTired", false), noTypeName(), 0x60c);
        fields.push(field);
        field.set(0x0, 0x0, Name("grabInputFlag", false), noTypeName(), 0x614);
        fields.push(field);
        field.set(0x0, 0x0, Name("isSpeaking", false), noTypeName(), 0x618);
        fields.push(field);
        field.set(0x1, 0x0, Name("emotionType", false), noTypeName(), 0x61c);
        fields.push(field);
        fields.lock.unlock();
        D_57d35a8 = FUN_00cbb0e0(D_5945a38, playerAi2ExtName(), ai2ExtName().index, 0x650, &fields,
                                 0x100, FUN_003f70d0, FUN_003f7220, 0, 0);
    }
    D_16dc090 = saved;
}
