/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00a9fb50.cpp, leaf_00a9fca0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a9fb50(void *, const Name &name);
void FUN_00a9fca0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2InterestSystem */
extern Type00503fb0 *D_582a7a0;

/* derived names: guarded name statics (0x582a5b0 (guard 0x582a5a8), 0x57c9dc8 (guard 0x57c9dc0), 0x582a1b8 (guard 0x582a1b0), 0x5829030 (guard 0x5829028)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &ai2InterestObjectName() /* derived name */
{
    static Name D_582a5b0("Ai2InterestObject", false);
    return D_582a5b0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2InterestLocatorName() /* derived name */
{
    static Name D_582a1b8("Ai2InterestLocator", false);
    return D_582a1b8;
}

inline const Name &ai2InterestSystemName() /* derived name */
{
    static Name D_5829030("Ai2InterestSystem", false);
    return D_5829030;
}

/* derived names: the registration of the class "Ai2InterestSystem" under "Object", the first of the names at 0x5949950 (0x1f30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "interestObject" at +0x28 (kind 0xc, flags 0x0); "actInterestObject" at +0x30 (kind 0xc, flags 0x0); "gazeObject" at +0x38 (kind 0xc, flags 0x0); "gazeLockObject" at +0x40 (kind 0xc, flags 0x0); "subInterestObject" at +0x48 (kind 0xc, flags 0x0); "subGazeObject" at +0x50 (kind 0xc, flags 0x0); "lastInterestObject" at +0x58 (kind 0xc, flags 0x0); "lastGazeObject" at +0x60 (kind 0xc, flags 0x0); "isInterestSwitching" at +0x68 (kind 0x0, flags 0x0); "isGazeSwitching" at +0x6c (kind 0x0, flags 0x0); "currentInterestElapsedTime" at +0x70 (kind 0x4, flags 0x0); "currentGazeElapsedTime" at +0x74 (kind 0x4, flags 0x0); "currentInterestElapsedFrameCnt" at +0x78 (kind 0x0, flags 0x0); "currentGazeElapsedFlameCnt" at +0x7c (kind 0x0, flags 0x0); "gazeSpeed" at +0x80 (kind 0x4, flags 0x0); "overwriteGazeSpeed" at +0x84 (kind 0x4, flags 0x0); "overwriteGazeSpeedTime" at +0x88 (kind 0x4, flags 0x0); "overwriteGazeSpeedElapsedTime" at +0x8c (kind 0x4, flags 0x0); "gazeIsComplete" at +0x90 (kind 0x0, flags 0x0); "gazeIsRoughComplete" at +0x94 (kind 0x0, flags 0x0); "eyeGazeIsComplete" at +0x98 (kind 0x0, flags 0x0); "overwriteInflateLevel" at +0x9c (kind 0x4, flags 0x0); "interestObjects" at +0xa0 (kind 0xc, flags 0x10000); "actLocators" at +0xb8 (kind 0xc, flags 0x10000); "gazeLocator" at +0xd0 (kind 0xc, flags 0x0); "actionEntityName" at +0xd8 (kind 0xa, flags 0x0); "gazeEntityName" at +0xdc (kind 0xa, flags 0x0); "acceptIntrObjName" at +0xe0 (kind 0xa, flags 0x0); "isIntrActExec" at +0xe4 (kind 0x0, flags 0x0); "isSpActExec" at +0xe8 (kind 0x0, flags 0x0); "suspendTargetName" at +0xec (kind 0xa, flags 0x0); "intrObjPredictionPos" at +0x1dd0 (kind 0x7, flags 0x0); "isEyePenetration" at +0x1e50 (kind 0x0, flags 0x0); "debugInterestObjectName" at +0x1f28 (kind 0xa, flags 0x0); "debugGazeObjectName" at +0x1f2c (kind 0xa, flags 0x0); then the registry's entry (0xaa3453) */
void FUN_00a9fcb0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582a7a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("interestObject", false), ai2InterestObjectName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("actInterestObject", false), ai2InterestObjectName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("gazeObject", false), ai2InterestObjectName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("gazeLockObject", false), ai2InterestObjectName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x0, Name("subInterestObject", false), ai2InterestObjectName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("subGazeObject", false), ai2InterestObjectName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x0, Name("lastInterestObject", false), ai2InterestObjectName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x0, Name("lastGazeObject", false), ai2InterestObjectName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("isInterestSwitching", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x0, 0x0, Name("isGazeSwitching", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("currentInterestElapsedTime", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("currentGazeElapsedTime", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x0, 0x0, Name("currentInterestElapsedFrameCnt", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x0, 0x0, Name("currentGazeElapsedFlameCnt", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeSpeed", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("overwriteGazeSpeed", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("overwriteGazeSpeedTime", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("overwriteGazeSpeedElapsedTime", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeIsComplete", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeIsRoughComplete", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x0, 0x0, Name("eyeGazeIsComplete", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("overwriteInflateLevel", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("interestObjects", false), ai2InterestObjectName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x10000, Name("actLocators", false), ai2InterestLocatorName(), 0xb8);
        fields.push(field);
        field.set(0xc, 0x0, Name("gazeLocator", false), ai2InterestLocatorName(), 0xd0);
        fields.push(field);
        field.set(0xa, 0x0, Name("actionEntityName", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0xa, 0x0, Name("gazeEntityName", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0xa, 0x0, Name("acceptIntrObjName", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isIntrActExec", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x0, 0x0, Name("isSpActExec", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0xa, 0x0, Name("suspendTargetName", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x7, 0x0, Name("intrObjPredictionPos", false), noTypeName(), 0x1dd0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isEyePenetration", false), noTypeName(), 0x1e50);
        fields.push(field);
        field.set(0xa, 0x0, Name("debugInterestObjectName", false), noTypeName(), 0x1f28);
        fields.push(field);
        field.set(0xa, 0x0, Name("debugGazeObjectName", false), noTypeName(), 0x1f2c);
        fields.push(field);
        fields.lock.unlock();
        D_582a7a0 = FUN_00cbb0e0(D_5945a38, ai2InterestSystemName(), D_5949950[0].index, 0x1f30,
                                 &fields, 0x100, FUN_00a9fb50, FUN_00a9fca0, 0, 0);
    }
    D_16dc090 = saved;
}
