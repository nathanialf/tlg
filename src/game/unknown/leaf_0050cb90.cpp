/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (func_00510580.cpp, leaf_0050b970.cpp, leaf_0050b980.cpp, leaf_0050bad0.cpp, leaf_0050bae0.cpp, leaf_0050bc30.cpp, leaf_0050bc40.cpp, leaf_0050bd90.cpp, leaf_0050bda0.cpp, leaf_0050bf30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0050b7f0(void *, const Name &name);
void FUN_0050b970(Object00cb65f0 *object);
Object016b9108 *FUN_0050b980(void *, const Name &name);
void FUN_0050bad0(Object00cb65f0 *object);
Object016b9108 *FUN_0050bae0(void *, const Name &name);
void FUN_0050bc30(Object00cb65f0 *object);
Object016b9108 *FUN_0050bc40(void *, const Name &name);
void FUN_0050bd90(Object00cb65f0 *object);
Object016b9108 *FUN_0050bda0(void *, const Name &name);
void FUN_0050bf30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of AiSpPath hands the registry as its ninth argument: D_179f7a8,
 * an 8-byte object: its vptr 0x16caea8 alone; its class is not modelled here, so it is declared and its address passed */
class Object016cae98;
extern Object016cae98 D_179f7a8;

/* the registered types of SpActData, AiSpPathNode, AiSpPathEdge, AiSpPath, AiSpActDebugPlayButton */
extern Type00503fb0 *D_57da740; /* derived name */
extern Type00503fb0 *D_57da748; /* derived name */
extern Type00503fb0 *D_57da750; /* derived name */
extern Type00503fb0 *D_57da758; /* derived name */
extern Type00503fb0 *D_57da760; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57da8b0 (guard 0x57da8a8), 0x57da8c0 (guard 0x57da8b8), 0x57ce920 (guard 0x57ce918), 0x57da900 (guard 0x57da8f8), 0x57cea68 (guard 0x57cea60), 0x57da910 (guard 0x57da908), 0x57ceac8 (guard 0x57ceac0), 0x57daa78 (guard 0x57daa70), 0x57ca868 (guard 0x57ca860)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &spActDataName() /* derived name */
{
    static Name D_57da8b0("SpActData", false);
    return D_57da8b0;
}

inline const Name &aiSpPathNodeName() /* derived name */
{
    static Name D_57da8c0("AiSpPathNode", false);
    return D_57da8c0;
}

inline const Name &pathNodeName() /* derived name */
{
    static Name D_57ce920("PathNode", false);
    return D_57ce920;
}

inline const Name &aiSpPathEdgeName() /* derived name */
{
    static Name D_57da900("AiSpPathEdge", false);
    return D_57da900;
}

inline const Name &pathEdgeName() /* derived name */
{
    static Name D_57cea68("PathEdge", false);
    return D_57cea68;
}

inline const Name &aiSpPathName() /* derived name */
{
    static Name D_57da910("AiSpPath", false);
    return D_57da910;
}

inline const Name &pathName() /* derived name */
{
    static Name D_57ceac8("Path", false);
    return D_57ceac8;
}

inline const Name &aiSpActDebugPlayButtonName() /* derived name */
{
    static Name D_57daa78("AiSpActDebugPlayButton", false);
    return D_57daa78;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "flags", "charaType", "dirType", "flags": guarded static tables (0x57da788, guard 0x57da780, vtable 0x16c7020; 0x57da8d0, guard 0x57da8c8, vtable 0x16c72e0; 0x57da920, guard 0x57da918, vtable 0x16c72e0; 0x57da950, guard 0x57da948, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames057da788() /* derived name */
{
    static Object016c7020 D_57da788;
    return D_57da788;
}

inline Object016c72e0 &charaTypeNames057da8d0() /* derived name */
{
    static Object016c72e0 D_57da8d0;
    return D_57da8d0;
}

inline Object016c72e0 &dirTypeNames057da920() /* derived name */
{
    static Object016c72e0 D_57da920;
    return D_57da920;
}

inline Object016c7020 &flagsNames057da950() /* derived name */
{
    static Object016c7020 D_57da950;
    return D_57da950;
}

/* derived names: the registration of the class "SpActData" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "spActHierarchy" at +0x24 (kind 0xa, flags 0x0); "spAction" at +0x28 (kind 0xa, flags 0x0); "rotOffset" at +0x2c (kind 0x4, flags 0x0); "angle" at +0x30 (kind 0x4, flags 0x0); "width" at +0x34 (kind 0x4, flags 0x0); "flags" at +0x38 (kind 0x1, flags 0x0, on the table flagsNames); "onReached" at +0x3c (kind 0xa, flags 0x0); "globalMotion" at +0x40 (kind 0xa, flags 0x0); "globalMotionRotOffset" at +0x44 (kind 0x4, flags 0x1); "narrowJumpType" at +0x48 (kind 0xa, flags 0x1); "gazeOffset" at +0x50 (kind 0x7, flags 0x0); then the registry's entry (0x50e189) */
inline void registerSpActData()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57da740) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("spActHierarchy", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("spAction", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotOffset", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("angle", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("width", false), noTypeName(), 0x34);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames057da788();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("TargetBasedWidth"), 0, 0, 0);
            flagsTable.set(Name("TargetBasedAngle"), 1, 0, 0);
            flagsTable.set(Name("SatisfyInterest"), 2, 0, 0);
            flagsTable.set(Name("DisableAssumedGaze"), 3, 0, 0);
            flagsTable.set(Name("ClimbTurn90Right"), 4, 0, 0);
            flagsTable.set(Name("ClimbTurn90Left"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("onReached", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0xa, 0x0, Name("globalMotion", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x1, Name("globalMotionRotOffset", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0xa, 0x1, Name("narrowJumpType", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x7, 0x0, Name("gazeOffset", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_57da740 = FUN_00cbb0e0(D_5945a38, spActDataName(), D_5949950[0].index, 0x70, &fields,
                                 0x100, FUN_0050b7f0, FUN_0050b970, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AiSpPathNode" under "PathNode" (0x250 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x50e565) */
inline void registerAiSpPathNode()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57da748) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57da748 = FUN_00cbb0e0(D_5945a38, aiSpPathNodeName(), pathNodeName().index, 0x250,
                                 &fields, 0x100, FUN_0050b980, FUN_0050bad0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AiSpPathEdge" under "PathEdge" (0x290 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "charaType" at +0x258 (kind 0x0, flags 0x0, on the table charaTypeNames); "forward" at +0x260 (kind 0xc, flags 0x0); "backward" at +0x268 (kind 0xc, flags 0x0); "Hash" at +0x270 (kind 0x1, flags 0xb); then the registry's entry (0x50f02c) */
inline void registerAiSpPathEdge()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57da750) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &charaTypeTable = charaTypeNames057da8d0();
        if (charaTypeTable.size() == 0) {
            charaTypeTable.add(Name("Condor"), 0);
            charaTypeTable.add(Name("Soldier"), 1);
        }
        field.setNamed(0x0, 0x0, &charaTypeTable, Name("charaType", false), 0x258);
        fields.push(field);
        field.set(0xc, 0x0, Name("forward", false), spActDataName(), 0x260);
        fields.push(field);
        field.set(0xc, 0x0, Name("backward", false), spActDataName(), 0x268);
        fields.push(field);
        field.set(0x1, 0xb, Name("Hash", false), noTypeName(), 0x270);
        fields.push(field);
        fields.lock.unlock();
        D_57da750 = FUN_00cbb0e0(D_5945a38, aiSpPathEdgeName(), pathEdgeName().index, 0x290,
                                 &fields, 0x100, FUN_0050bae0, FUN_0050bc30, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AiSpPath" under "Path" (0x2a0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x50f408) */
inline void registerAiSpPath()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57da758) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57da758 = FUN_00cbb0e0(D_5945a38, aiSpPathName(), pathName().index, 0x2a0, &fields, 0x100,
                                 FUN_0050bc40, FUN_0050bd90, &D_179f7a8, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AiSpActDebugPlayButton" under "Entity" (0x260 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "dirType" at +0x238 (kind 0x0, flags 0x0, on the table dirTypeNames); "flags" at +0x248 (kind 0x1, flags 0x0, on the table flagsNames); "playErrorActName" at +0x24c (kind 0xa, flags 0x0); "dispErrorElapsedTime" at +0x250 (kind 0x4, flags 0x0); then the registry's entry (0x50ff88) */
inline void registerAiSpActDebugPlayButton()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57da760) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &dirTypeTable = dirTypeNames057da920();
        if (dirTypeTable.size() == 0) {
            dirTypeTable.add(Name("Forward"), 0);
            dirTypeTable.add(Name("Backward"), 1);
        }
        field.setNamed(0x0, 0x0, &dirTypeTable, Name("dirType", false), 0x238);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames057da950();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x248);
        fields.push(field);
        field.set(0xa, 0x0, Name("playErrorActName", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x4, 0x0, Name("dispErrorElapsedTime", false), noTypeName(), 0x250);
        fields.push(field);
        fields.lock.unlock();
        D_57da760 = FUN_00cbb0e0(D_5945a38, aiSpActDebugPlayButtonName(), entityName().index, 0x260,
                                 &fields, 0x100, FUN_0050bda0, FUN_0050bf30, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "SpActData" and "AiSpPathNode" and "AiSpPathEdge" and "AiSpPath" and "AiSpActDebugPlayButton", in this order */
void FUN_0050cb90()
{
    registerSpActData();
    registerAiSpPathNode();
    registerAiSpPathEdge();
    registerAiSpPath();
    registerAiSpActDebugPlayButton();
}
