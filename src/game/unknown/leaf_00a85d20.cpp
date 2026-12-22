/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00a85bc0.cpp, leaf_00a85d10.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a85bc0(void *, const Name &name);
void FUN_00a85d10(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2Ext */
extern Type00503fb0 *D_5829020; /* derived name */

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* derived names: guarded name statics (0x57d4a78 (guard 0x57d4a70), 0x57cc6e8 (guard 0x57cc6e0), 0x57d4f38 (guard 0x57d4f30), 0x5829030 (guard 0x5829028), 0x5829040 (guard 0x5829038), 0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0), 0x57fd1b0 (guard 0x57fd1a8), 0x57cd060 (guard 0x57cd058), 0x57cbaf8 (guard 0x57cbaf0)), each registered with Name's destructor 0x1331800 */
inline const Name &navmeshName() /* derived name */
{
    static Name D_57d4a78("Navmesh", false);
    return D_57d4a78;
}

inline const Name &detailPathName() /* derived name */
{
    static Name D_57cc6e8("DetailPath", false);
    return D_57cc6e8;
}

inline const Name &ai2ApproachDataName() /* derived name */
{
    static Name D_57d4f38("Ai2ApproachData", false);
    return D_57d4f38;
}

inline const Name &ai2InterestSystemName() /* derived name */
{
    static Name D_5829030("Ai2InterestSystem", false);
    return D_5829030;
}

inline const Name &bhvNodeInstanceSetName() /* derived name */
{
    static Name D_5829040("BhvNodeInstanceSet", false);
    return D_5829040;
}

inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &objectArrayName() /* derived name */
{
    static Name D_57fd1b0("ObjectArray", false);
    return D_57fd1b0;
}

inline const Name &ai2ExtName() /* derived name */
{
    static Name D_57cd060("Ai2Ext", false);
    return D_57cd060;
}

inline const Name &simpleAi2ExtName() /* derived name */
{
    static Name D_57cbaf8("SimpleAi2Ext", false);
    return D_57cbaf8;
}

/* derived names: the named values of "partialSuspend", "debugDisp", "debugSuspend", "overwriteAprroach": guarded static tables (0x5829050, guard 0x5829048, vtable 0x16c7020; 0x5829178, guard 0x5829170, vtable 0x16c7020; 0x58292a0, guard 0x5829298, vtable 0x16c7020; 0x58293c8, guard 0x58293c0, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &partialSuspendNames05829050() /* derived name */
{
    static Object016c7020 D_5829050;
    return D_5829050;
}

inline Object016c7020 &debugDispNames05829178() /* derived name */
{
    static Object016c7020 D_5829178;
    return D_5829178;
}

inline Object016c7020 &debugSuspendNames058292a0() /* derived name */
{
    static Object016c7020 D_58292a0;
    return D_58292a0;
}

inline Object016c7020 &overwriteAprroachNames058293c8() /* derived name */
{
    static Object016c7020 D_58293c8;
    return D_58293c8;
}

/* derived names: the registration of the class "Ai2Ext" under "SimpleAi2Ext" (0x520 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "navMesh" at +0x118 (kind 0xc); "detailPath" at +0x120 (kind 0xc); "approachData" at +0x128 (kind
 * 0xc); "interestSystem" at +0x138 (kind 0xc); "bhvInstanceSet" at +0x140 (kind 0xc, flags 0x3);
 * "bhvRoot" at +0x148 (kind 0xc, flags 0x14); "activeBhvRoot" at +0x150 (kind 0xc, flags 0x13);
 * "eyePos" at +0x170 (kind 0x7); "eyeDir" at +0x180 (kind 0x7); "bodyFrontPos" at +0x190 (kind
 * 0x7); "bodyFrontDir" at +0x1a0 (kind 0x7); "isDemoPlaying" at +0x1b0 (kind 0x0); "onDemoEnd" at
 * +0x1b4 (kind 0x0); "aiLclDemoPos" at +0x1c0 (kind 0x7); "aiLclDemoDir" at +0x1d0 (kind 0x7);
 * "reqAiLclDemoPos" at +0x1e0 (kind 0x7); "reqAiLclDemoDir" at +0x1f0 (kind 0x7); "isReqAiLclDemo"
 * at +0x200 (kind 0x0); "UpdateNavmeshValid" at +0x208 (kind 0x0); "reqUpdatePosture" at +0x204
 * (kind 0x0); "mainPlayingAnim" at +0x20c (kind 0xa); "lastMainPlayingAnim" at +0x210 (kind 0xa);
 * "mainPlayingAnimGroups" at +0x218 (kind 0xa, flags 0x10000); "lastMainPlayingAnimGroups" at
 * +0x230 (kind 0xa, flags 0x10000); "PlayingAnimStates" at +0x248 (kind 0xa, flags 0x10000);
 * "LastPlayingAnimStates" at +0x260 (kind 0xa, flags 0x10000); "PlayingAdditiveAnimStates" at
 * +0x278 (kind 0xa, flags 0x10000); "LastPlayingAdditiveAnimStates" at +0x290 (kind 0xa, flags
 * 0x10000); "PlayingAnimGroups" at +0x2a8 (kind 0xa, flags 0x10000); "LastPlayingAnimGroups" at
 * +0x2c0 (kind 0xa, flags 0x10000); "pickUpInterests" at +0x2d8 (kind 0xa, flags 0x10000);
 * "equipmentInterests" at +0x2f0 (kind 0xa, flags 0x10000); "volumeReference" at +0x308 (kind 0xc,
 * flags 0x12); "SelectedClipName" at +0x318 (kind 0xa); "spaceCheckFilter" at +0x438 (kind 0x1, on
 * the table D_59460d0); "partialSuspend" at +0x43c (kind 0x1, on the table partialSuspendNames);
 * "debugDisp" at +0x468 (kind 0x1, on the table debugDispNames); "debugDispPos" at +0x470 (kind
 * 0x7); "debugDispLineOffset" at +0x480 (kind 0x1); "debugSuspend" at +0x44c (kind 0x1, on the
 * table debugSuspendNames); "overwriteAprroach" at +0x4f8 (kind 0x1, on the table
 * overwriteAprroachNames); "debugApproachData" at +0x500 (kind 0xc); "debugAnimParallel" at +0x508
 * (kind 0x0); "debugCppPorting" at +0x50c (kind 0x0); "debugNewApproachGen" at +0x510 (kind 0x0);
 * "isPS4Build" at +0x514 (kind 0x0); then the registry's entry (0xa8b45b) */
void FUN_00a85d20()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5829020) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("navMesh", false), navmeshName(), 0x118);
        fields.push(field);
        field.set(0xc, 0x0, Name("detailPath", false), detailPathName(), 0x120);
        fields.push(field);
        field.set(0xc, 0x0, Name("approachData", false), ai2ApproachDataName(), 0x128);
        fields.push(field);
        field.set(0xc, 0x0, Name("interestSystem", false), ai2InterestSystemName(), 0x138);
        fields.push(field);
        field.set(0xc, 0x3, Name("bhvInstanceSet", false), bhvNodeInstanceSetName(), 0x140);
        fields.push(field);
        field.set(0xc, 0x14, Name("bhvRoot", false), bhvNodeName(), 0x148);
        fields.push(field);
        field.set(0xc, 0x13, Name("activeBhvRoot", false), bhvNodeName(), 0x150);
        fields.push(field);
        field.set(0x7, 0x0, Name("eyePos", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x7, 0x0, Name("eyeDir", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x7, 0x0, Name("bodyFrontPos", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x7, 0x0, Name("bodyFrontDir", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isDemoPlaying", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x0, 0x0, Name("onDemoEnd", false), noTypeName(), 0x1b4);
        fields.push(field);
        field.set(0x7, 0x0, Name("aiLclDemoPos", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("aiLclDemoDir", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("reqAiLclDemoPos", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("reqAiLclDemoDir", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isReqAiLclDemo", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x0, 0x0, Name("UpdateNavmeshValid", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqUpdatePosture", false), noTypeName(), 0x204);
        fields.push(field);
        field.set(0xa, 0x0, Name("mainPlayingAnim", false), noTypeName(), 0x20c);
        fields.push(field);
        field.set(0xa, 0x0, Name("lastMainPlayingAnim", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0xa, 0x10000, Name("mainPlayingAnimGroups", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0xa, 0x10000, Name("lastMainPlayingAnimGroups", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0xa, 0x10000, Name("PlayingAnimStates", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0xa, 0x10000, Name("LastPlayingAnimStates", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0xa, 0x10000, Name("PlayingAdditiveAnimStates", false), noTypeName(), 0x278);
        fields.push(field);
        field.set(0xa, 0x10000, Name("LastPlayingAdditiveAnimStates", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0xa, 0x10000, Name("PlayingAnimGroups", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0xa, 0x10000, Name("LastPlayingAnimGroups", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0xa, 0x10000, Name("pickUpInterests", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0xa, 0x10000, Name("equipmentInterests", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0xc, 0x12, Name("volumeReference", false), objectArrayName(), 0x308);
        fields.push(field);
        field.set(0xa, 0x0, Name("SelectedClipName", false), noTypeName(), 0x318);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("spaceCheckFilter", false), 0x438);
        fields.push(field);
        Object016c7020 &partialSuspendTable = partialSuspendNames05829050();
        if (partialSuspendTable.size() == 0) {
            partialSuspendTable.set(Name("SpEdgeSelect"), 0, 0, 0);
            partialSuspendTable.set(Name("Gaze"), 1, 0, 0);
            partialSuspendTable.set(Name("AssumedGaze"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &partialSuspendTable, Name("partialSuspend", false), 0x43c);
        fields.push(field);
        Object016c7020 &debugDispTable = debugDispNames05829178();
        if (debugDispTable.size() == 0) {
            debugDispTable.set(Name("Approach"), 0, 0, 0);
            debugDispTable.set(Name("ApproachVbs"), 1, 0, 0);
            debugDispTable.set(Name("Interest"), 2, 0, 0);
            debugDispTable.set(Name("InterestVbs"), 3, 0, 0);
            debugDispTable.set(Name("GazeVbs"), 4, 0, 0);
            debugDispTable.set(Name("SpEdge"), 5, 0, 0);
            debugDispTable.set(Name("VolumeSensors"), 6, 0, 0);
            debugDispTable.set(Name("InterestObjAreaInfo"), 7, 0, 0);
            debugDispTable.set(Name("CtrlCmds"), 8, 0, 0);
            debugDispTable.set(Name("AnimStates"), 9, 0, 0);
            debugDispTable.set(Name("NamePlate"), 10, 0, 0);
            debugDispTable.set(Name("SpaceCheckVolume"), 11, 0, 0);
            debugDispTable.set(Name("ImpulseSensor"), 12, 0, 0);
            debugDispTable.set(Name("InterestAct"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugDispTable, Name("debugDisp", false), 0x468);
        fields.push(field);
        field.set(0x7, 0x0, Name("debugDispPos", false), noTypeName(), 0x470);
        fields.push(field);
        field.set(0x1, 0x0, Name("debugDispLineOffset", false), noTypeName(), 0x480);
        fields.push(field);
        Object016c7020 &debugSuspendTable = debugSuspendNames058292a0();
        if (debugSuspendTable.size() == 0) {
            debugSuspendTable.set(Name("All"), 0, 0, 0);
            debugSuspendTable.set(Name("Move"), 1, 0, 0);
            debugSuspendTable.set(Name("ReqCommand"), 2, 0, 0);
            debugSuspendTable.set(Name("Action"), 3, 0, 0);
            debugSuspendTable.set(Name("SpAction"), 4, 0, 0);
            debugSuspendTable.set(Name("Gaze"), 5, 0, 0);
            debugSuspendTable.set(Name("Spchk"), 6, 0, 0);
            debugSuspendTable.set(Name("IntActSpchk"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugSuspendTable, Name("debugSuspend", false), 0x44c);
        fields.push(field);
        Object016c7020 &overwriteAprroachTable = overwriteAprroachNames058293c8();
        if (overwriteAprroachTable.size() == 0) {
            overwriteAprroachTable.set(Name("All"), 0, 0, 0);
            overwriteAprroachTable.set(Name("Shape"), 1, 0, 0);
            overwriteAprroachTable.set(Name("Posture"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &overwriteAprroachTable, Name("overwriteAprroach", false), 0x4f8);
        fields.push(field);
        field.set(0xc, 0x0, Name("debugApproachData", false), ai2ApproachDataName(), 0x500);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugAnimParallel", false), noTypeName(), 0x508);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugCppPorting", false), noTypeName(), 0x50c);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugNewApproachGen", false), noTypeName(), 0x510);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPS4Build", false), noTypeName(), 0x514);
        fields.push(field);
        fields.lock.unlock();
        D_5829020 = FUN_00cbb0e0(D_5945a38, ai2ExtName(), simpleAi2ExtName().index, 0x520, &fields,
                                 0x100, FUN_00a85bc0, FUN_00a85d10, 0, 2);
    }
    D_16dc090 = saved;
}
