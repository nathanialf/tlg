/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_002aa650.cpp, leaf_002aa7a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_002aa650(void *, const Name &name);
void FUN_002aa7a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2VolumeObject */
extern Type00503fb0 *D_57cb390; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0x2ae032): D_179f788, an 8-byte object: its vptr 0x16a7e70 alone (read at 0x179f788). The words beside
 * it are other objects of the same kind, each its own class by its vptr (0x179f790: 0x16a8078;
 * 0x179f798: 0x16aaa08). No other reference in the text; its class is not modelled here, so it
 * is declared and its address passed */
class Object016a7e60;
extern Object016a7e60 D_179f788;

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cb0b8 (guard 0x57cb0b0), 0x57ca868 (guard 0x57ca860), 0x57cb688 (guard 0x57cb680), 0x57cb698 (guard 0x57cb690)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &boneName() /* derived name */
{
    static Name D_57cb0b8("Bone", false);
    return D_57cb0b8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &ai2PathSpaceCheckParamName() /* derived name */
{
    static Name D_57cb688("Ai2PathSpaceCheckParam", false);
    return D_57cb688;
}

inline const Name &ai2VolumeObjectName() /* derived name */
{
    static Name D_57cb698("Ai2VolumeObject", false);
    return D_57cb698;
}

/* derived names: the named values of "type", "flags", "internalFlags": guarded static tables (0x57cb3f8, guard 0x57cb3f0, vtable 0x16c73a8; 0x57cb438, guard 0x57cb430, vtable 0x16c7020; 0x57cb560, guard 0x57cb558, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73a8 &typeNames() /* derived name */
{
    static Object016c73a8 D_57cb3f8;
    return D_57cb3f8;
}

inline Object016c7020 &flagsNames() /* derived name */
{
    static Object016c7020 D_57cb438;
    return D_57cb438;
}

inline Object016c7020 &internalFlagsNames() /* derived name */
{
    static Object016c7020 D_57cb560;
    return D_57cb560;
}

/* derived names: the registration of the class "Ai2VolumeObject" under "Entity" (0x420 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "actionName" at +0x238 (kind 0xa); "spaceCheckActionName" at +0x23c (kind 0xa); "includeStateKey"
 * at +0x240 (kind 0xa); "excludeStateKey" at +0x244 (kind 0xa); "offset" at +0x248 (kind 0x4);
 * "type" at +0x280 (kind 0x0, on the table typeNames); "flags" at +0x284 (kind 0x1, on the table
 * flagsNames); "internalFlags" at +0x288 (kind 0x1, flags 0x12, on the table internalFlagsNames);
 * "isRunning" at +0x2b4 (kind 0x0, flags 0x12); "isIntersect" at +0x2b8 (kind 0x0, flags 0x12);
 * "isIgnore" at +0x2bc (kind 0x0, flags 0x12); "parentBoneAssetName" at +0x28c (kind 0xa);
 * "parentBone" at +0x290 (kind 0xc, flags 0x20016); "markerName" at +0x29c (kind 0xa);
 * "initialFunctionName" at +0x2a4 (kind 0xa); "isInitialFunctionCalled" at +0x2a8 (kind 0x0, flags
 * 0x12); "OnEnter" at +0x2ac (kind 0xa); "OnLeave" at +0x2b0 (kind 0xa); "objectNames" at +0x250
 * (kind 0xa, flags 0x10012); "isInVolumeSubType_CheckTypes" at +0x2f0 (kind 0xa, flags 0x10012);
 * "isInVolumeSubType_ResultEntities" at +0x308 (kind 0xc, flags 0x10012); "requestName" at +0x320
 * (kind 0xa, flags 0x13); "pathSpaceCheckParam" at +0x340 (kind 0xc, flags 0x20007);
 * "stopUpdateTransform" at +0x2c0 (kind 0x0, flags 0x12); "orderedPosition" at +0x2d0 (kind 0x7,
 * flags 0x12); "orderedDirection" at +0x2e0 (kind 0x7, flags 0x12);
 * "pathSpaceCheckNavMeshWidthFailure" at +0x34c (kind 0x0, flags 0x12); "shapeCastFilter" at +0x380
 * (kind 0x1, on the table D_59460d0); then the registry's entry (0x2ae079) */
// NONMATCHING: module only: 3112/3115 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134ae30.cpp, 14962 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_002aa7b0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57cb390) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &typeTable = typeNames();
        if (typeTable.size() == 0) {
            typeTable.add(Name("PhysicsVolume"), 0);
            typeTable.add(Name("JudgeVolume"), 1);
            typeTable.add(Name("PathSpaceCheck"), 2);
            typeTable.add(Name("GridVolume"), 3);
        }
        Object016c7020 &flagsTable = flagsNames();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Resident"), 0, 0, 0);
            flagsTable.set(Name("DisableRotation"), 1, 0, 0);
            flagsTable.set(Name("DisableRotationX"), 2, 0, 0);
            flagsTable.set(Name("ShapeCast"), 3, 0, 0);
            flagsTable.set(Name("DoNotSuspend"), 4, 0, 0);
            flagsTable.set(Name("GridSample"), 5, 0, 0);
            flagsTable.set(Name("ApplyZProgress"), 6, 0, 0);
        }
        Object016c7020 &internalFlagsTable = internalFlagsNames();
        if (internalFlagsTable.size() == 0) {
            internalFlagsTable.set(Name("Active"), 0, 0, 0);
            internalFlagsTable.set(Name("RequestAttach"), 1, 0, 0);
            internalFlagsTable.set(Name("RequestDetach"), 2, 0, 0);
            internalFlagsTable.set(Name("RequestAttachBySuspending"), 3, 0, 0);
            internalFlagsTable.set(Name("RequestDetachBySuspending"), 4, 0, 0);
            internalFlagsTable.set(Name("MarkerActive"), 5, 0, 0);
            internalFlagsTable.set(Name("RequestShapeCast"), 6, 0, 0);
            internalFlagsTable.set(Name("ShapeCastRequested"), 7, 0, 0);
            internalFlagsTable.set(Name("TransformOrdered"), 8, 0, 0);
            internalFlagsTable.set(Name("Resume"), 9, 0, 0);
            internalFlagsTable.set(Name("Debug"), 10, 0, 0);
            internalFlagsTable.set(Name("ViewerSelect"), 11, 0, 0);
        }
        field.set(0xa, 0x0, Name("actionName", false), noTypeName(), 0x238);
        fields.push(field);
        field.set(0xa, 0x0, Name("spaceCheckActionName", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0xa, 0x0, Name("includeStateKey", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0xa, 0x0, Name("excludeStateKey", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("offset", false), noTypeName(), 0x248);
        fields.push(field);
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x280);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x284);
        fields.push(field);
        field.setNamed(0x1, 0x12, &internalFlagsTable, Name("internalFlags", false), 0x288);
        fields.push(field);
        field.set(0x0, 0x12, Name("isRunning", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x0, 0x12, Name("isIntersect", false), noTypeName(), 0x2b8);
        fields.push(field);
        field.set(0x0, 0x12, Name("isIgnore", false), noTypeName(), 0x2bc);
        fields.push(field);
        field.set(0xa, 0x0, Name("parentBoneAssetName", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0xc, 0x20016, Name("parentBone", false), boneName(), 0x290);
        fields.push(field);
        field.set(0xa, 0x0, Name("markerName", false), noTypeName(), 0x29c);
        fields.push(field);
        field.set(0xa, 0x0, Name("initialFunctionName", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0x0, 0x12, Name("isInitialFunctionCalled", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0xa, 0x0, Name("OnEnter", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0xa, 0x0, Name("OnLeave", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0xa, 0x10012, Name("objectNames", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0xa, 0x10012, Name("isInVolumeSubType_CheckTypes", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0xc, 0x10012, Name("isInVolumeSubType_ResultEntities", false), entityName(),
                  0x308);
        fields.push(field);
        field.set(0xa, 0x13, Name("requestName", false), noTypeName(), 0x320);
        fields.push(field);
        field.set(0xc, 0x20007, Name("pathSpaceCheckParam", false), ai2PathSpaceCheckParamName(),
                  0x340);
        fields.push(field);
        field.set(0x0, 0x12, Name("stopUpdateTransform", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x7, 0x12, Name("orderedPosition", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x7, 0x12, Name("orderedDirection", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathSpaceCheckNavMeshWidthFailure", false), noTypeName(), 0x34c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("shapeCastFilter", false), 0x380);
        fields.push(field);
        fields.lock.unlock();
        D_57cb390 = FUN_00cbb0e0(D_5945a38, ai2VolumeObjectName(), entityName().index, 0x420,
                                 &fields, 0x100, FUN_002aa650, FUN_002aa7a0, &D_179f788, 0);
    }
    D_16dc090 = saved;
}
