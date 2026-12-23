/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_004714c0.cpp, leaf_00471610.cpp, leaf_00471350.cpp, leaf_00471230.cpp, leaf_0042dc30.cpp, leaf_0042dd80.cpp, leaf_00462d40.cpp, leaf_00463060.cpp, leaf_004637c0.cpp, leaf_00463980.cpp, leaf_004af700.cpp, leaf_004af890.cpp, leaf_004b7c20.cpp, leaf_004b7d70.cpp, leaf_004b1580.cpp, leaf_004b16d0.cpp, leaf_004b60b0.cpp, leaf_004b6240.cpp, leaf_004b4d40.cpp, leaf_004b4e90.cpp, leaf_004b51d0.cpp, leaf_004b5380.cpp, leaf_0047e4e0.cpp, leaf_0047e680.cpp, leaf_00ad59e0.cpp, leaf_00ad59f0.cpp, leaf_00ad5c50.cpp, leaf_00ad5e10.cpp, leaf_00ad6850.cpp, leaf_00ad69f0.cpp, leaf_004adaf0.cpp, leaf_004adcd0.cpp, leaf_004ad800.cpp, leaf_004ad970.cpp, leaf_004bbfd0.cpp, leaf_004bc140.cpp, leaf_004aabc0.cpp, leaf_004aad10.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_004714c0(void *, const Name &name);
void FUN_00471610(Object00cb65f0 *object);
Object016b9108 *FUN_004710c0(void *, const Name &name);
void FUN_00471230(Object00cb65f0 *object);
Object016b9108 *FUN_0042dc30(void *, const Name &name);
void FUN_0042dd80(Object00cb65f0 *object);
Object016b9108 *FUN_00462d40(void *, const Name &name);
void FUN_00463060(Object00cb65f0 *object);
Object016b9108 *FUN_004637c0(void *, const Name &name);
void FUN_00463980(Object00cb65f0 *object);
Object016b9108 *FUN_004af700(void *, const Name &name);
void FUN_004af890(Object00cb65f0 *object);
Object016b9108 *FUN_004b7c20(void *, const Name &name);
void FUN_004b7d70(Object00cb65f0 *object);
Object016b9108 *FUN_004b1580(void *, const Name &name);
void FUN_004b16d0(Object00cb65f0 *object);
Object016b9108 *FUN_004b60b0(void *, const Name &name);
void FUN_004b6240(Object00cb65f0 *object);
Object016b9108 *FUN_004b4d40(void *, const Name &name);
void FUN_004b4e90(Object00cb65f0 *object);
Object016b9108 *FUN_004b51d0(void *, const Name &name);
void FUN_004b5380(Object00cb65f0 *object);
Object016b9108 *FUN_0047e4e0(void *, const Name &name);
void FUN_0047e680(Object00cb65f0 *object);
Object016b9108 *FUN_00ad59e0(void *, const Name &name);
void FUN_00ad59f0(Object00cb65f0 *object);
Object016b9108 *FUN_00ad5c50(void *, const Name &name);
void FUN_00ad5e10(Object00cb65f0 *object);
Object016b9108 *FUN_00ad6850(void *, const Name &name);
void FUN_00ad69f0(Object00cb65f0 *object);
Object016b9108 *FUN_004adaf0(void *, const Name &name);
void FUN_004adcd0(Object00cb65f0 *object);
Object016b9108 *FUN_004ad800(void *, const Name &name);
void FUN_004ad970(Object00cb65f0 *object);
Object016b9108 *FUN_004bbfd0(void *, const Name &name);
void FUN_004bc140(Object00cb65f0 *object);
Object016b9108 *FUN_004aabc0(void *, const Name &name);
void FUN_004aad10(Object00cb65f0 *object);

/* derived names: registrations of other classes, called first (each calls 0xcbb0e0) */
void FUN_004b0710(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the debug flag tables, built by the file's static
 * initializer FUN_004a0450 (vtable 0x16c7020 stored at 0x4a0684 and on) */
extern Object016c7020 D_57d6668;
extern Object016c7020 D_57d6788;
extern Object016c7020 D_57d68a8;
extern Object016c7020 D_57d69c8;

/* the names of the soldier's flag fields the tables take their names from,
 * built by the file's static initializer (0x4a2bb1 to 0x4a2c4f: "debugDisp",
 * "debugDispSoldier", "debugSuspend", "debugSoldier"); not written here with
 * the initializer's other objects (FUN_004a0450's unit) */
extern const Name D_57d6fec; /* derived name */
extern const Name D_57d6ff0; /* derived name */
extern const Name D_57d6ff4; /* derived name */
extern const Name D_57d6ff8; /* derived name */

/* derived name: the names of a type's flag field set into a table, each at
 * its bit: the field's property looked up in the type and its parents, and
 * when it is a single value (bits 9 and 16 clear, `test dword [rax+0xc],
 * 0x10200`) of kind 1 with an enumeration of kind 1, each of its names set
 * at its index (0x4a01da to 0x4a026b, four times); the count is read once,
 * before the loop (`mov r13d, [r14+0x10]` at 0x4a0239, the loop's bound) */
inline void setFlagNames(Object016c7020 &table, const Type00503fb0 *type, const Name &field)
{
    const Property00e78f90 *property = findProperty(type, field);
    if (!property || property->unknown9 || property->isArray || property->kind != 1)
        return;
    if (!property->enumeration || property->enumeration->kind != 1)
        return;
    const Object016c7020 *flags = static_cast<const Object016c7020 *>(property->enumeration);
    const int count = flags->count;
    for (int i = 0; i < count; ++i)
        table.set(flags->names[i], i, 0, 0);
}

/* the registered types of SoldierAi2Ext, SoldierAi2ComPortExt, SimpleSoldierAi2Ext, SensorInfo, WalkInfo, SoldierTarget, SoldierTargetPlayer, SoldierTargetCondor, SoldierTargetItem, SoldierTargetInfo, SoldierTargetInfoManager, SoldiersEntity, SimpleAi2Sensors, SimpleAi2StaticVolSensors, SoldierVolumeEntity, SoldierSpellBulletConfig, SoldierLightControl, SoldierCaptureVolumeConfig, SoldierSpellBulletFCSExt */
extern Type00503fb0 *D_57d5980; /* derived name */
extern Type00503fb0 *D_57d5968; /* derived name */
extern Type00503fb0 *D_57d4a68; /* derived name */
extern Type00503fb0 *D_57d5610; /* derived name */
extern Type00503fb0 *D_57d5618; /* derived name */
extern Type00503fb0 *D_57d7860; /* derived name */
extern Type00503fb0 *D_57d84e0; /* derived name */
extern Type00503fb0 *D_57d7b20; /* derived name */
extern Type00503fb0 *D_57d8258; /* derived name */
extern Type00503fb0 *D_57d7ea8; /* derived name */
extern Type00503fb0 *D_57d7eb0; /* derived name */
extern Type00503fb0 *D_57d6660; /* derived name */
extern Type00503fb0 *D_582cf28; /* derived name */
extern Type00503fb0 *D_582cf40; /* derived name */
extern Type00503fb0 *D_582d0d8; /* derived name */
extern Type00503fb0 *D_57d76f8; /* derived name */
extern Type00503fb0 *D_57d76e0; /* derived name */
extern Type00503fb0 *D_57d86e8; /* derived name */
extern Type00503fb0 *D_57d74a0; /* derived name */

/* derived names: guarded name statics (0x57d5990 (guard 0x57d5988), 0x57cd060 (guard 0x57cd058), 0x57c9dc8 (guard 0x57c9dc0), 0x57d5978 (guard 0x57d5970), 0x57ca3b8 (guard 0x57ca3b0), 0x57d4a78 (guard 0x57d4a70), 0x57d4f28 (guard 0x57d4f20), 0x57d4f38 (guard 0x57d4f30), 0x57d4f48 (guard 0x57d4f40), 0x57cbaf8 (guard 0x57cbaf0), 0x57d5628 (guard 0x57d5620), 0x57d5640 (guard 0x57d5638), 0x57ca868 (guard 0x57ca860), 0x57d7888 (guard 0x57d7880), 0x57d84f0 (guard 0x57d84e8), 0x57d7b30 (guard 0x57d7b28), 0x57d8268 (guard 0x57d8260), 0x57d8110 (guard 0x57d8108), 0x57d6af0 (guard 0x57d6ae8), 0x582cf38 (guard 0x582cf30), 0x582cf50 (guard 0x582cf48), 0x582d0e8 (guard 0x582d0e0), 0x57d7708 (guard 0x57d7700), 0x57d76f0 (guard 0x57d76e8), 0x57d8728 (guard 0x57d8720), 0x57d74b0 (guard 0x57d74a8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &soldierAi2ExtName() /* derived name */
{
    static Name D_57d5990("SoldierAi2Ext", false);
    return D_57d5990;
}

inline const Name &ai2ExtName() /* derived name */
{
    static Name D_57cd060("Ai2Ext", false);
    return D_57cd060;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soldierAi2ComPortExtName() /* derived name */
{
    static Name D_57d5978("SoldierAi2ComPortExt", false);
    return D_57d5978;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &navmeshName() /* derived name */
{
    static Name D_57d4a78("Navmesh", false);
    return D_57d4a78;
}

inline const Name &soldierTargetInfoManagerName() /* derived name */
{
    static Name D_57d4f28("SoldierTargetInfoManager", false);
    return D_57d4f28;
}

inline const Name &ai2ApproachDataName() /* derived name */
{
    static Name D_57d4f38("Ai2ApproachData", false);
    return D_57d4f38;
}

inline const Name &simpleSoldierAi2ExtName() /* derived name */
{
    static Name D_57d4f48("SimpleSoldierAi2Ext", false);
    return D_57d4f48;
}

inline const Name &simpleAi2ExtName() /* derived name */
{
    static Name D_57cbaf8("SimpleAi2Ext", false);
    return D_57cbaf8;
}

inline const Name &sensorInfoName() /* derived name */
{
    static Name D_57d5628("SensorInfo", false);
    return D_57d5628;
}

inline const Name &walkInfoName() /* derived name */
{
    static Name D_57d5640("WalkInfo", false);
    return D_57d5640;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &soldierTargetName() /* derived name */
{
    static Name D_57d7888("SoldierTarget", false);
    return D_57d7888;
}

inline const Name &soldierTargetPlayerName() /* derived name */
{
    static Name D_57d84f0("SoldierTargetPlayer", false);
    return D_57d84f0;
}

inline const Name &soldierTargetCondorName() /* derived name */
{
    static Name D_57d7b30("SoldierTargetCondor", false);
    return D_57d7b30;
}

inline const Name &soldierTargetItemName() /* derived name */
{
    static Name D_57d8268("SoldierTargetItem", false);
    return D_57d8268;
}

inline const Name &soldierTargetInfoName() /* derived name */
{
    static Name D_57d8110("SoldierTargetInfo", false);
    return D_57d8110;
}

inline const Name &soldiersEntityName() /* derived name */
{
    static Name D_57d6af0("SoldiersEntity", false);
    return D_57d6af0;
}

inline const Name &simpleAi2SensorsName() /* derived name */
{
    static Name D_582cf38("SimpleAi2Sensors", false);
    return D_582cf38;
}

inline const Name &simpleAi2StaticVolSensorsName() /* derived name */
{
    static Name D_582cf50("SimpleAi2StaticVolSensors", false);
    return D_582cf50;
}

inline const Name &soldierVolumeEntityName() /* derived name */
{
    static Name D_582d0e8("SoldierVolumeEntity", false);
    return D_582d0e8;
}

inline const Name &soldierSpellBulletConfigName() /* derived name */
{
    static Name D_57d7708("SoldierSpellBulletConfig", false);
    return D_57d7708;
}

inline const Name &soldierLightControlName() /* derived name */
{
    static Name D_57d76f0("SoldierLightControl", false);
    return D_57d76f0;
}

inline const Name &soldierCaptureVolumeConfigName() /* derived name */
{
    static Name D_57d8728("SoldierCaptureVolumeConfig", false);
    return D_57d8728;
}

inline const Name &soldierSpellBulletFCSExtName() /* derived name */
{
    static Name D_57d74b0("SoldierSpellBulletFCSExt", false);
    return D_57d74b0;
}

/* derived names: the named values of "debugDisp", "debugDispSoldier", "debugSuspend", "debugSoldier", "recognitionFlags", "aiRecognitionFlags", "type": guarded static tables (0x57d4a88, guard 0x57d4a80, vtable 0x16c7020; 0x57d4bb0, guard 0x57d4ba8, vtable 0x16c7020; 0x57d4cd8, guard 0x57d4cd0, vtable 0x16c7020; 0x57d4e00, guard 0x57d4df8, vtable 0x16c7020; 0x57d7ec0, guard 0x57d7eb8, vtable 0x16c7020; 0x57d7fe8, guard 0x57d7fe0, vtable 0x16c7020; 0x57d86f8, guard 0x57d86f0, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugDispNames057d4a88() /* derived name */
{
    static Object016c7020 D_57d4a88;
    return D_57d4a88;
}

inline Object016c7020 &debugDispSoldierNames057d4bb0() /* derived name */
{
    static Object016c7020 D_57d4bb0;
    return D_57d4bb0;
}

inline Object016c7020 &debugSuspendNames057d4cd8() /* derived name */
{
    static Object016c7020 D_57d4cd8;
    return D_57d4cd8;
}

inline Object016c7020 &debugSoldierNames057d4e00() /* derived name */
{
    static Object016c7020 D_57d4e00;
    return D_57d4e00;
}

inline Object016c7020 &recognitionFlagsNames057d7ec0() /* derived name */
{
    static Object016c7020 D_57d7ec0;
    return D_57d7ec0;
}

inline Object016c7020 &aiRecognitionFlagsNames057d7fe8() /* derived name */
{
    static Object016c7020 D_57d7fe8;
    return D_57d7fe8;
}

inline Object016c72e0 &typeNames057d86f8() /* derived name */
{
    static Object016c72e0 D_57d86f8;
    return D_57d86f8;
}

/* derived names: the registration of the class "SoldierAi2Ext" under "Ai2Ext" (0x530 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x490385) */
inline void registerSoldierAi2Ext()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d5980) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d5980 = FUN_00cbb0e0(D_5945a38, soldierAi2ExtName(), ai2ExtName().index, 0x530, &fields,
                                 0x100, FUN_004714c0, FUN_00471610, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierAi2ComPortExt" under "EntityExt" (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "commandVariation" at +0x34 (kind 0xa, flags 0x0); "firstPickUpInterestType" at +0x38 (kind 0xa, flags 0x0); "moveSpeedXZ" at +0x3c (kind 0x4, flags 0x0); "IsStrafe" at +0x40 (kind 0x0, flags 0x0); "IsReservedImpactFirstVelocity" at +0x44 (kind 0x0, flags 0x0); "ImpactFirstVelocity" at +0x50 (kind 0x7, flags 0x0); "ImpactVelocity" at +0x60 (kind 0x7, flags 0x0); "ImpactAssetName" at +0x74 (kind 0xa, flags 0x0); "ImpactSenderEntityName" at +0x78 (kind 0xa, flags 0x0); "ImpactElapsedFrame" at +0x7c (kind 0x1, flags 0x0); "captureTargetHeightDiff" at +0x80 (kind 0x4, flags 0x0); "IsPitStrongType" at +0x84 (kind 0x0, flags 0x0); "Slope7Reliability" at +0x88 (kind 0x4, flags 0x0); "Slope14Reliability" at +0x8c (kind 0x4, flags 0x0); "Slope25Reliability" at +0x90 (kind 0x4, flags 0x0); "ArmorType" at +0x94 (kind 0x1, flags 0x0); "PulledHelmet" at +0x98 (kind 0x0, flags 0x0); then the registry's entry (0x492049) */
inline void registerSoldierAi2ComPortExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d5968) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("commandVariation", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("firstPickUpInterestType", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveSpeedXZ", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsStrafe", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsReservedImpactFirstVelocity", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x7, 0x0, Name("ImpactFirstVelocity", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("ImpactVelocity", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("ImpactAssetName", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0xa, 0x0, Name("ImpactSenderEntityName", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x1, 0x0, Name("ImpactElapsedFrame", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("captureTargetHeightDiff", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsPitStrongType", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("Slope7Reliability", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("Slope14Reliability", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Slope25Reliability", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x1, 0x0, Name("ArmorType", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x0, 0x0, Name("PulledHelmet", false), noTypeName(), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_57d5968 = FUN_00cbb0e0(D_5945a38, soldierAi2ComPortExtName(), entityExtName().index, 0xa0,
                                 &fields, 0x100, FUN_004710c0, FUN_00471230, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SimpleSoldierAi2Ext" under "SimpleAi2Ext" (0x1840 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "navMesh" at +0x228 (kind 0xc, flags 0x12); "virtualPadDirection" at +0x310 (kind 0x7, flags 0x101); "NeckLife" at +0x3b8 (kind 0x4, flags 0x1); "HelmetLife" at +0x3bc (kind 0x4, flags 0x1); "debugDisp" at +0x3ec (kind 0x1, flags 0x0, on the table debugDispNames); "debugDispSoldier" at +0x3f0 (kind 0x1, flags 0x0, on the table debugDispSoldierNames); "debugSuspend" at +0x3f4 (kind 0x1, flags 0x0, on the table debugSuspendNames); "debugSoldier" at +0x3f8 (kind 0x1, flags 0x0, on the table debugSoldierNames); "targetInfoManager" at +0x350 (kind 0xc, flags 0x112); "approachData" at +0x438 (kind 0xc, flags 0x100); "spotShortRange" at +0x15f0 (kind 0x5, flags 0x0); then the registry's entry (0x494977) */
inline void registerSimpleSoldierAi2Ext()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d4a68) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x12, Name("navMesh", false), navmeshName(), 0x228);
        fields.push(field);
        field.set(0x7, 0x101, Name("virtualPadDirection", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x4, 0x1, Name("NeckLife", false), noTypeName(), 0x3b8);
        fields.push(field);
        field.set(0x4, 0x1, Name("HelmetLife", false), noTypeName(), 0x3bc);
        fields.push(field);
        Object016c7020 &debugDispTable = debugDispNames057d4a88();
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
        }
        field.setNamed(0x1, 0x0, &debugDispTable, Name("debugDisp", false), 0x3ec);
        fields.push(field);
        Object016c7020 &debugDispSoldierTable = debugDispSoldierNames057d4bb0();
        if (debugDispSoldierTable.size() == 0) {
            debugDispSoldierTable.set(Name("Path"), 0, 0, 0);
            debugDispSoldierTable.set(Name("VirtualPad"), 1, 0, 0);
            debugDispSoldierTable.set(Name("YawRotTarget"), 2, 0, 0);
            debugDispSoldierTable.set(Name("ThrowTarget"), 3, 0, 0);
            debugDispSoldierTable.set(Name("Condor"), 4, 0, 0);
            debugDispSoldierTable.set(Name("Obstacle"), 5, 0, 0);
            debugDispSoldierTable.set(Name("MainAnimStates"), 6, 0, 0);
            debugDispSoldierTable.set(Name("WallSensor"), 7, 0, 0);
            debugDispSoldierTable.set(Name("CollectPath"), 8, 0, 0);
            debugDispSoldierTable.set(Name("CaptureVolume"), 9, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugDispSoldierTable, Name("debugDispSoldier", false), 0x3f0);
        fields.push(field);
        Object016c7020 &debugSuspendTable = debugSuspendNames057d4cd8();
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
        field.setNamed(0x1, 0x0, &debugSuspendTable, Name("debugSuspend", false), 0x3f4);
        fields.push(field);
        Object016c7020 &debugSoldierTable = debugSoldierNames057d4e00();
        if (debugSoldierTable.size() == 0) {
            debugSoldierTable.set(Name("ItemPickupPosition"), 0, 0, 0);
            debugSoldierTable.set(Name("ItemAutoApproach"), 1, 0, 0);
            debugSoldierTable.set(Name("ItemCanNotPickup"), 2, 0, 0);
            debugSoldierTable.set(Name("PlayerCanNotCapture"), 3, 0, 0);
            debugSoldierTable.set(Name("AddYorokeForceImpact"), 4, 0, 0);
            debugSoldierTable.set(Name("InfinityHelmetLife"), 5, 0, 0);
            debugSoldierTable.set(Name("FlatGroundYorokeCheck"), 6, 0, 0);
            debugSoldierTable.set(Name("TestBullet"), 7, 0, 0);
            debugSoldierTable.set(Name("TestGlossy"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugSoldierTable, Name("debugSoldier", false), 0x3f8);
        fields.push(field);
        field.set(0xc, 0x112, Name("targetInfoManager", false), soldierTargetInfoManagerName(),
                  0x350);
        fields.push(field);
        field.set(0xc, 0x100, Name("approachData", false), ai2ApproachDataName(), 0x438);
        fields.push(field);
        field.set(0x5, 0x0, Name("spotShortRange", false), noTypeName(), 0x15f0);
        fields.push(field);
        fields.lock.unlock();
        D_57d4a68 = FUN_00cbb0e0(D_5945a38, simpleSoldierAi2ExtName(), simpleAi2ExtName().index,
                                 0x1840, &fields, 0x100, FUN_0042dc30, FUN_0042dd80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SensorInfo" under "Object", the first of the names at 0x5949950 (0x1e0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x494cdf) */
inline void registerSensorInfo()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d5610) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d5610 = FUN_00cbb0e0(D_5945a38, sensorInfoName(), D_5949950[0].index, 0x1e0, &fields,
                                 0x100, FUN_00462d40, FUN_00463060, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "WalkInfo" under "Object", the first of the names at 0x5949950 (0xe0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "last_stop_time" at +0x24 (kind 0x4, flags 0x1); "previous_move_speed" at +0x28 (kind 0x4, flags 0x1); "lastGroundPos" at +0xc0 (kind 0x7, flags 0x1); "request_climb_time" at +0x2c (kind 0x4, flags 0x1); "request_turn_time" at +0x34 (kind 0x4, flags 0x1); "request_stop_time" at +0x38 (kind 0x4, flags 0x1); "is_foot_left" at +0x40 (kind 0x0, flags 0x1); "approach_volume_previous_in" at +0x44 (kind 0x0, flags 0x1); "approach_volume_in" at +0x48 (kind 0x0, flags 0x1); "approach_spact_volume_previous_in" at +0x4c (kind 0x0, flags 0x1); "approach_spact_volume_in" at +0x50 (kind 0x0, flags 0x1); "approach_spact_volume_ok" at +0x54 (kind 0x0, flags 0x1); "has_aim_target_position" at +0x68 (kind 0x0, flags 0x1); "aim_target_position" at +0x70 (kind 0x7, flags 0x1); then the registry's entry (0x4964b9) */
inline void registerWalkInfo()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d5618) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x1, Name("last_stop_time", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x1, Name("previous_move_speed", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x7, 0x1, Name("lastGroundPos", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x1, Name("request_climb_time", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x1, Name("request_turn_time", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x1, Name("request_stop_time", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x1, Name("is_foot_left", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x1, Name("approach_volume_previous_in", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x1, Name("approach_volume_in", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x0, 0x1, Name("approach_spact_volume_previous_in", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x1, Name("approach_spact_volume_in", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x1, Name("approach_spact_volume_ok", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x1, Name("has_aim_target_position", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x7, 0x1, Name("aim_target_position", false), noTypeName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_57d5618 = FUN_00cbb0e0(D_5945a38, walkInfoName(), D_5949950[0].index, 0xe0, &fields,
                                 0x100, FUN_004637c0, FUN_00463980, 0, 1);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierTarget" under "Object", the first of the names at 0x5949950 (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "targetEntity" at +0x28 (kind 0xc, flags 0x0); then the registry's entry (0x4969bf) */
inline void registerSoldierTarget()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d7860) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("targetEntity", false), entityName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_57d7860 = FUN_00cbb0e0(D_5945a38, soldierTargetName(), D_5949950[0].index, 0x60, &fields,
                                 0x100, FUN_004af700, FUN_004af890, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierTargetPlayer" under "SoldierTarget" (0x5f0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x496d95) */
inline void registerSoldierTargetPlayer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d84e0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d84e0 = FUN_00cbb0e0(D_5945a38, soldierTargetPlayerName(), soldierTargetName().index,
                                 0x5f0, &fields, 0x100, FUN_004b7c20, FUN_004b7d70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierTargetCondor" under "SoldierTarget" (0x700 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x4970e5) */
inline void registerSoldierTargetCondor()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d7b20) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d7b20 = FUN_00cbb0e0(D_5945a38, soldierTargetCondorName(), soldierTargetName().index,
                                 0x700, &fields, 0x100, FUN_004b1580, FUN_004b16d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierTargetItem" under "SoldierTarget" (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x497435) */
inline void registerSoldierTargetItem()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d8258) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d8258 = FUN_00cbb0e0(D_5945a38, soldierTargetItemName(), soldierTargetName().index,
                                 0x80, &fields, 0x100, FUN_004b60b0, FUN_004b6240, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierTargetInfo" under "Object", the first of the names at 0x5949950 (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "recognitionFlags" at +0x58 (kind 0x1, flags 0x0, on the table recognitionFlagsNames); "aiRecognitionFlags" at +0x5c (kind 0x1, flags 0x0, on the table aiRecognitionFlagsNames); "target" at +0x50 (kind 0xc, flags 0x0); "precedingCount" at +0x7c (kind 0x0, flags 0x0); then the registry's entry (0x49866f) */
inline void registerSoldierTargetInfo()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d7ea8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &recognitionFlagsTable = recognitionFlagsNames057d7ec0();
        if (recognitionFlagsTable.size() == 0) {
            recognitionFlagsTable.set(Name("Recognized"), 0, 0, 0);
            recognitionFlagsTable.set(Name("Viewable"), 1, 0, 0);
            recognitionFlagsTable.set(Name("Feelable"), 2, 0, 0);
            recognitionFlagsTable.set(Name("ViewVolume"), 3, 0, 0);
            recognitionFlagsTable.set(Name("FeelVolume"), 4, 0, 0);
            recognitionFlagsTable.set(Name("VisibleVolume"), 5, 0, 0);
            recognitionFlagsTable.set(Name("RayPass"), 6, 0, 0);
            recognitionFlagsTable.set(Name("Lost"), 7, 0, 0);
            recognitionFlagsTable.set(Name("Exclusion"), 8, 0, 0);
            recognitionFlagsTable.set(Name("GazeExcl"), 9, 0, 0);
            recognitionFlagsTable.set(Name("Minus"), 10, 0, 0);
            recognitionFlagsTable.set(Name("Chara"), 11, 0, 0);
        }
        field.setNamed(0x1, 0x0, &recognitionFlagsTable, Name("recognitionFlags", false), 0x58);
        fields.push(field);
        Object016c7020 &aiRecognitionFlagsTable = aiRecognitionFlagsNames057d7fe8();
        if (aiRecognitionFlagsTable.size() == 0) {
            aiRecognitionFlagsTable.set(Name("ExclusionPath"), 0, 0, 0);
            aiRecognitionFlagsTable.set(Name("ExclusionDebug"), 1, 0, 0);
            aiRecognitionFlagsTable.set(Name("MyselfRecognized"), 2, 0, 0);
            aiRecognitionFlagsTable.set(Name("IgnoreExclusion"), 3, 0, 0);
            aiRecognitionFlagsTable.set(Name("ForceUnsense"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &aiRecognitionFlagsTable, Name("aiRecognitionFlags", false), 0x5c);
        fields.push(field);
        field.set(0xc, 0x0, Name("target", false), soldierTargetName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x0, Name("precedingCount", false), noTypeName(), 0x7c);
        fields.push(field);
        fields.lock.unlock();
        D_57d7ea8 = FUN_00cbb0e0(D_5945a38, soldierTargetInfoName(), D_5949950[0].index, 0x90,
                                 &fields, 0x100, FUN_004b4d40, FUN_004b4e90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierTargetInfoManager" under "Object", the first of the names at 0x5949950 (0x98 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "list" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0x498b6f) */
inline void registerSoldierTargetInfoManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d7eb0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("list", false), soldierTargetInfoName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_57d7eb0 = FUN_00cbb0e0(D_5945a38, soldierTargetInfoManagerName(), D_5949950[0].index,
                                 0x98, &fields, 0x100, FUN_004b51d0, FUN_004b5380, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldiersEntity" under "Entity" (0x270 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "debugDisp" at +0x238 (kind 0x1, flags 0x2, on the table debugDispNames); "debugDispSoldier" at +0x23c (kind 0x1, flags 0x2, on the table debugDispSoldierNames); "debugSuspend" at +0x240 (kind 0x1, flags 0x2, on the table debugSuspendNames); "debugSoldier" at +0x244 (kind 0x1, flags 0x0, on the table debugSoldierNames); "debugControlCommand" at +0x248 (kind 0xa, flags 0x0); "debugEnableNeckHeightDiff" at +0x24c (kind 0x0, flags 0x0); "debugNeckHeightDiff" at +0x250 (kind 0x4, flags 0x0); "debugThowSpearIntervalTimeAL" at +0x254 (kind 0x4, flags 0x0); "debugThowSpearIntervalTimeCHBefore" at +0x258 (kind 0x4, flags 0x0); "debugThowSpearIntervalTimeCHAfter" at +0x25c (kind 0x4, flags 0x0); "debugUseTwoHandsCapture" at +0x260 (kind 0x0, flags 0x0); "debugNeverDying" at +0x264 (kind 0x0, flags 0x0); "debugPartsParticle" at +0x268 (kind 0x0, flags 0x0); then the registry's entry (0x49a171) */
inline void registerSoldiersEntity()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d6660) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x1, 0x2, &D_57d6668, Name("debugDisp", false), 0x238);
        fields.push(field);
        field.setNamed(0x1, 0x2, &D_57d6788, Name("debugDispSoldier", false), 0x23c);
        fields.push(field);
        field.setNamed(0x1, 0x2, &D_57d68a8, Name("debugSuspend", false), 0x240);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_57d69c8, Name("debugSoldier", false), 0x244);
        fields.push(field);
        field.set(0xa, 0x0, Name("debugControlCommand", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugEnableNeckHeightDiff", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugNeckHeightDiff", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugThowSpearIntervalTimeAL", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugThowSpearIntervalTimeCHBefore", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugThowSpearIntervalTimeCHAfter", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugUseTwoHandsCapture", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugNeverDying", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugPartsParticle", false), noTypeName(), 0x268);
        fields.push(field);
        fields.lock.unlock();
        D_57d6660 = FUN_00cbb0e0(D_5945a38, soldiersEntityName(), entityName().index, 0x270,
                                 &fields, 0x100, FUN_0047e4e0, FUN_0047e680, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SimpleAi2Sensors" under "Object", the first of the names at 0x5949950 (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "viewSensors" at +0x30 (kind 0xa, flags 0x10000); then the registry's entry (0x49a653) */
inline void registerSimpleAi2Sensors()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582cf28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10000, Name("viewSensors", false), noTypeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_582cf28 = FUN_00cbb0e0(D_5945a38, simpleAi2SensorsName(), D_5949950[0].index, 0x60,
                                 &fields, 0x100, FUN_00ad59e0, FUN_00ad59f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SimpleAi2StaticVolSensors" under "SimpleAi2Sensors" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x49aa25) */
inline void registerSimpleAi2StaticVolSensors()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582cf40) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_582cf40 =
            FUN_00cbb0e0(D_5945a38, simpleAi2StaticVolSensorsName(), simpleAi2SensorsName().index,
                         0x60, &fields, 0x100, FUN_00ad5c50, FUN_00ad5e10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierVolumeEntity" under "Entity" (0x2a0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x49ad75) */
inline void registerSoldierVolumeEntity()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582d0d8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_582d0d8 = FUN_00cbb0e0(D_5945a38, soldierVolumeEntityName(), entityName().index, 0x2a0,
                                 &fields, 0x100, FUN_00ad6850, FUN_00ad69f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierSpellBulletConfig" under "Object", the first of the names at 0x5949950 (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "speedMin" at +0x24 (kind 0x4, flags 0x0); "speedMax" at +0x28 (kind 0x4, flags 0x0); "turningPerformance" at +0x2c (kind 0x4, flags 0x0); "homingInDistance" at +0x30 (kind 0x4, flags 0x0); "homingOutDistance" at +0x34 (kind 0x4, flags 0x0); "life" at +0x38 (kind 0x4, flags 0x0); "preparationTime" at +0x3c (kind 0x4, flags 0x0); "angleErrorMin" at +0x40 (kind 0x4, flags 0x0); "angleErrorMax" at +0x44 (kind 0x4, flags 0x0); "reflectionRate" at +0x48 (kind 0x4, flags 0x0); "reflectionRadius" at +0x4c (kind 0x4, flags 0x0); "interval1Min" at +0x50 (kind 0x4, flags 0x0); "interval1Max" at +0x54 (kind 0x4, flags 0x0); "interval2Min" at +0x58 (kind 0x4, flags 0x0); "interval2Max" at +0x5c (kind 0x4, flags 0x0); "interval3Min" at +0x60 (kind 0x4, flags 0x0); "interval3Max" at +0x64 (kind 0x4, flags 0x0); "interval4Min" at +0x68 (kind 0x4, flags 0x0); "interval4Max" at +0x6c (kind 0x4, flags 0x0); "interval5Min" at +0x70 (kind 0x4, flags 0x0); "interval5Max" at +0x74 (kind 0x4, flags 0x0); "interval6Min" at +0x78 (kind 0x4, flags 0x0); "interval6Max" at +0x7c (kind 0x4, flags 0x0); "interval7Min" at +0x80 (kind 0x4, flags 0x0); "interval7Max" at +0x84 (kind 0x4, flags 0x0); "interval8Min" at +0x88 (kind 0x4, flags 0x0); "interval8Max" at +0x8c (kind 0x4, flags 0x0); then the registry's entry (0x49d8bf) */
inline void registerSoldierSpellBulletConfig()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d76f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("speedMin", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("speedMax", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("turningPerformance", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("homingInDistance", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("homingOutDistance", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("life", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("preparationTime", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("angleErrorMin", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("angleErrorMax", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("reflectionRate", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("reflectionRadius", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval1Min", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval1Max", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval2Min", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval2Max", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval3Min", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval3Max", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval4Min", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval4Max", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval5Min", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval5Max", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval6Min", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval6Max", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval7Min", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval7Max", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval8Min", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("interval8Max", false), noTypeName(), 0x8c);
        fields.push(field);
        fields.lock.unlock();
        D_57d76f8 = FUN_00cbb0e0(D_5945a38, soldierSpellBulletConfigName(), D_5949950[0].index,
                                 0x90, &fields, 0x100, FUN_004adaf0, FUN_004adcd0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierLightControl" under "EntityExt" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "InitialIntensity" at +0x3c (kind 0x4, flags 0x0); "InitialRadius" at +0x38 (kind 0x4, flags 0x0); "PeekTime" at +0x40 (kind 0x4, flags 0x0); "PeekIntensity" at +0x48 (kind 0x4, flags 0x0); "PeekRadius" at +0x44 (kind 0x4, flags 0x0); "LastTime" at +0x4c (kind 0x4, flags 0x0); "LastIntensity" at +0x54 (kind 0x4, flags 0x0); "LastRadius" at +0x50 (kind 0x4, flags 0x0); then the registry's entry (0x49e88b) */
inline void registerSoldierLightControl()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d76e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("InitialIntensity", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("InitialRadius", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("PeekTime", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("PeekIntensity", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("PeekRadius", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("LastTime", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("LastIntensity", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("LastRadius", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_57d76e0 = FUN_00cbb0e0(D_5945a38, soldierLightControlName(), entityExtName().index, 0x60,
                                 &fields, 0x100, FUN_004ad800, FUN_004ad970, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierCaptureVolumeConfig" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "type" at +0x24 (kind 0x0, flags 0x0, on the table typeNames); "ALength" at +0x28 (kind 0x4, flags 0x0); "ALengthFar" at +0x2c (kind 0x4, flags 0x0); "ASideLimit" at +0x30 (kind 0x4, flags 0x0); "BOffsetFromLength" at +0x34 (kind 0x4, flags 0x0); "BOffsetToLength" at +0x38 (kind 0x4, flags 0x0); "BMinimumLength" at +0x3c (kind 0x4, flags 0x0); then the registry's entry (0x49f7a8) */
inline void registerSoldierCaptureVolumeConfig()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d86e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &typeTable = typeNames057d86f8();
        if (typeTable.size() == 0) {
            typeTable.add(Name("A"), 0);
            typeTable.add(Name("B"), 1);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("ALength", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("ALengthFar", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ASideLimit", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("BOffsetFromLength", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("BOffsetToLength", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("BMinimumLength", false), noTypeName(), 0x3c);
        fields.push(field);
        fields.lock.unlock();
        D_57d86e8 = FUN_00cbb0e0(D_5945a38, soldierCaptureVolumeConfigName(), D_5949950[0].index,
                                 0x40, &fields, 0x100, FUN_004bbfd0, FUN_004bc140, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoldierSpellBulletFCSExt" under "EntityExt" (0x1f0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "config1" at +0xe8 (kind 0xc, flags 0x0); "config2" at +0xf0 (kind 0xc, flags 0x0); "config3" at +0xf8 (kind 0xc, flags 0x0); "config4" at +0x100 (kind 0xc, flags 0x0); then the registry's entry (0x4a004b) */
inline void registerSoldierSpellBulletFCSExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d74a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("config1", false), D_5949950[0], 0xe8);
        fields.push(field);
        field.set(0xc, 0x0, Name("config2", false), D_5949950[0], 0xf0);
        fields.push(field);
        field.set(0xc, 0x0, Name("config3", false), D_5949950[0], 0xf8);
        fields.push(field);
        field.set(0xc, 0x0, Name("config4", false), D_5949950[0], 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_57d74a0 = FUN_00cbb0e0(D_5945a38, soldierSpellBulletFCSExtName(), entityExtName().index,
                                 0x1f0, &fields, 0x100, FUN_004aabc0, FUN_004aad10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "SoldierAi2Ext" and "SoldierAi2ComPortExt" and "SimpleSoldierAi2Ext" and "SensorInfo" and "WalkInfo" and "SoldierTarget" and "SoldierTargetPlayer" and "SoldierTargetCondor" and "SoldierTargetItem" and "SoldierTargetInfo" and "SoldierTargetInfoManager" and "SoldiersEntity" and "SimpleAi2Sensors" and "SimpleAi2StaticVolSensors" and "SoldierVolumeEntity" and "SoldierSpellBulletConfig" and "SoldierLightControl" and "SoldierCaptureVolumeConfig" and "SoldierSpellBulletFCSExt", in this order, then the names of the soldier's four debug flag fields set into the debug tables */
void FUN_00490100()
{
    registerSoldierAi2Ext();
    registerSoldierAi2ComPortExt();
    registerSimpleSoldierAi2Ext();
    registerSensorInfo();
    registerWalkInfo();
    registerSoldierTarget();
    registerSoldierTargetPlayer();
    registerSoldierTargetCondor();
    registerSoldierTargetItem();
    FUN_004b0710(0, 0, 0x100);
    registerSoldierTargetInfo();
    registerSoldierTargetInfoManager();
    registerSoldiersEntity();
    registerSimpleAi2Sensors();
    registerSimpleAi2StaticVolSensors();
    registerSoldierVolumeEntity();
    registerSoldierSpellBulletConfig();
    registerSoldierLightControl();
    registerSoldierCaptureVolumeConfig();
    registerSoldierSpellBulletFCSExt();
    const Type00503fb0 *soldierType = D_57d4a68;
    setFlagNames(D_57d6668, soldierType, D_57d6fec);
    setFlagNames(D_57d6788, soldierType, D_57d6ff0);
    setFlagNames(D_57d68a8, soldierType, D_57d6ff4);
    setFlagNames(D_57d69c8, soldierType, D_57d6ff8);
}
