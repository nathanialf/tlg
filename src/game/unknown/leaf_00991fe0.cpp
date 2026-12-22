/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00991dd0.cpp, leaf_00991fd0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00991dd0(void *, const Name &name);
void FUN_00991fd0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration hands the registry as its ninth argument: D_17ac6d0,
 * an 8-byte object: its vptr 0x16b17d0 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b17c0;
extern Object016b17c0 D_17ac6d0;

/* the registered type of PaAttr */
extern Type00503fb0 *D_5822300;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5822ae8 (guard 0x5822ae0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &paAttrName() /* derived name */
{
    static Name D_5822ae8("PaAttr", false);
    return D_5822ae8;
}

/* derived names: the named values of "alignFlags", "flags", "identifier", "subID", "itemType", "aimToArmLowAxis", "ledgeNormal", "buildQuaternionMethod", "weight": guarded static tables (0x5822610, guard 0x5822608, vtable 0x16c7020; 0x5822738, guard 0x5822730, vtable 0x16c7020; 0x5822860, guard 0x5822858, vtable 0x16c72e0; 0x5822890, guard 0x5822888, vtable 0x16c72e0; 0x58228c0, guard 0x58228b8, vtable 0x16c7498; 0x5822928, guard 0x5822920, vtable 0x16c7020; 0x5822a50, guard 0x5822a48, vtable 0x16c72e0; 0x5822a80, guard 0x5822a78, vtable 0x16c72e0; 0x5822ab0, guard 0x5822aa8, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &alignFlagsNames05822610() /* derived name */
{
    static Object016c7020 D_5822610;
    return D_5822610;
}

inline Object016c7020 &flagsNames05822738() /* derived name */
{
    static Object016c7020 D_5822738;
    return D_5822738;
}

inline Object016c72e0 &identifierNames05822860() /* derived name */
{
    static Object016c72e0 D_5822860;
    return D_5822860;
}

inline Object016c72e0 &subIDNames05822890() /* derived name */
{
    static Object016c72e0 D_5822890;
    return D_5822890;
}

inline Object016c7498 &itemTypeNames058228c0() /* derived name */
{
    static Object016c7498 D_58228c0;
    return D_58228c0;
}

inline Object016c7020 &aimToArmLowAxisNames05822928() /* derived name */
{
    static Object016c7020 D_5822928;
    return D_5822928;
}

inline Object016c72e0 &ledgeNormalNames05822a50() /* derived name */
{
    static Object016c72e0 D_5822a50;
    return D_5822a50;
}

inline Object016c72e0 &buildQuaternionMethodNames05822a80() /* derived name */
{
    static Object016c72e0 D_5822a80;
    return D_5822a80;
}

inline Object016c73f0 &weightNames05822ab0() /* derived name */
{
    static Object016c73f0 D_5822ab0;
    return D_5822ab0;
}

/* derived names: the registration of the class "PaAttr" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "alignFlags" at +0x24 (kind 0x1, flags 0x0, on the table alignFlagsNames); "flags" at +0x28 (kind 0x1, flags 0x0, on the table flagsNames); "identifier" at +0x58 (kind 0x0, flags 0x0, on the table identifierNames); "subID" at +0x5c (kind 0x0, flags 0x0, on the table subIDNames); "itemType" at +0x2c (kind 0x0, flags 0x1, on the table itemTypeNames); "itemTypeStr" at +0x30 (kind 0xa, flags 0x0); "aimToArmLowAxis" at +0x50 (kind 0x1, flags 0x0, on the table aimToArmLowAxisNames); "aimInfluence" at +0x54 (kind 0x4, flags 0x0); "ledgeNormal" at +0x34 (kind 0x0, flags 0x0, on the table ledgeNormalNames); "buildQuaternionMethod" at +0x38 (kind 0x0, flags 0x0, on the table buildQuaternionMethodNames); "buildQuaternionXAxis" at +0x40 (kind 0x7, flags 0x0); "controlItem" at +0x60 (kind 0x0, flags 0x0); "attachJointName" at +0x64 (kind 0xa, flags 0x0); "weight" at +0x68 (kind 0x0, flags 0x0, on the table weightNames); "additionalHandSpace" at +0x6c (kind 0x4, flags 0x0); then the registry's entry (0x99530d) */
void FUN_00991fe0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5822300) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &alignFlagsTable = alignFlagsNames05822610();
        if (alignFlagsTable.size() == 0) {
            alignFlagsTable.set(Name("X:+X"), 0, 0, 0);
            alignFlagsTable.set(Name("X:-X"), 1, 0, 0);
            alignFlagsTable.set(Name("X:-Y"), 2, 0, 0);
            alignFlagsTable.set(Name("X:+Y"), 3, 0, 0);
            alignFlagsTable.set(Name("X:+Z"), 4, 0, 0);
            alignFlagsTable.set(Name("X:-Z"), 5, 0, 0);
            alignFlagsTable.set(Name("Y:+X"), 6, 0, 0);
            alignFlagsTable.set(Name("Y:-X"), 7, 0, 0);
            alignFlagsTable.set(Name("Y:-Y"), 8, 0, 0);
            alignFlagsTable.set(Name("Y:+Y"), 9, 0, 0);
            alignFlagsTable.set(Name("Y:+Z"), 10, 0, 0);
            alignFlagsTable.set(Name("Y:-Z"), 11, 0, 0);
            alignFlagsTable.set(Name("Z:+X"), 12, 0, 0);
            alignFlagsTable.set(Name("Z:-X"), 13, 0, 0);
            alignFlagsTable.set(Name("Z:-Y"), 14, 0, 0);
            alignFlagsTable.set(Name("Z:+Y"), 15, 0, 0);
            alignFlagsTable.set(Name("Z:+Z"), 16, 0, 0);
            alignFlagsTable.set(Name("Z:-Z"), 17, 0, 0);
            alignFlagsTable.set(Name("Zero"), 18, 0, 0);
        }
        field.setNamed(0x1, 0x0, &alignFlagsTable, Name("alignFlags", false), 0x24);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05822738();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("UpdateHandRotation"), 0, 0, 0);
            flagsTable.set(Name("GrabSameAsOtherHandLedge"), 1, 0, 0);
            flagsTable.set(Name("GrabDifferentFromOtherHandLedge"), 2, 0, 0);
            flagsTable.set(Name("HandsParallelToBody"), 3, 0, 0);
            flagsTable.set(Name("AllowOverlapHand"), 4, 0, 0);
            flagsTable.set(Name("AllowHandCrossingByLedgeUnit"), 5, 0, 0);
            flagsTable.set(Name("CheckHandCrossingByWorldSpace"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x28);
        fields.push(field);
        Object016c72e0 &identifierTable = identifierNames05822860();
        if (identifierTable.size() == 0) {
            identifierTable.add(Name("Player"), 0);
            identifierTable.add(Name("Soldier"), 1);
        }
        field.setNamed(0x0, 0x0, &identifierTable, Name("identifier", false), 0x58);
        fields.push(field);
        Object016c72e0 &subIDTable = subIDNames05822890();
        if (subIDTable.size() == 0) {
            subIDTable.add(Name("Default"), 0);
            subIDTable.add(Name("PullSpear"), 1);
        }
        field.setNamed(0x0, 0x0, &subIDTable, Name("subID", false), 0x5c);
        fields.push(field);
        Object016c7498 &itemTypeTable = itemTypeNames058228c0();
        if (itemTypeTable.size() == 0) {
            itemTypeTable.add(Name("Default"), 0);
            itemTypeTable.add(Name("DoorBolt"), 1);
            itemTypeTable.add(Name("Barrel"), 2);
            itemTypeTable.add(Name("CarryChain"), 3);
            itemTypeTable.add(Name("Chain"), 4);
            itemTypeTable.add(Name("Tail"), 5);
            itemTypeTable.add(Name("PullSpear"), 6);
            itemTypeTable.add(Name("MirrorCart"), 7);
            itemTypeTable.add(Name("TriTrigger"), 8);
        }
        field.setNamed(0x0, 0x1, &itemTypeTable, Name("itemType", false), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("itemTypeStr", false), noTypeName(), 0x30);
        fields.push(field);
        Object016c7020 &aimToArmLowAxisTable = aimToArmLowAxisNames05822928();
        if (aimToArmLowAxisTable.size() == 0) {
            aimToArmLowAxisTable.set(Name("Y"), 1, 0, 0);
            aimToArmLowAxisTable.set(Name("Z"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &aimToArmLowAxisTable, Name("aimToArmLowAxis", false), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("aimInfluence", false), noTypeName(), 0x54);
        fields.push(field);
        Object016c72e0 &ledgeNormalTable = ledgeNormalNames05822a50();
        if (ledgeNormalTable.size() == 0) {
            ledgeNormalTable.add(Name("BackHand"), 0);
            ledgeNormalTable.add(Name("Ignore"), 1);
        }
        field.setNamed(0x0, 0x0, &ledgeNormalTable, Name("ledgeNormal", false), 0x34);
        fields.push(field);
        Object016c72e0 &buildQuaternionMethodTable = buildQuaternionMethodNames05822a80();
        if (buildQuaternionMethodTable.size() == 0) {
            buildQuaternionMethodTable.add(Name("Auto"), 0);
            buildQuaternionMethodTable.add(Name("Manual"), 1);
        }
        field.setNamed(0x0, 0x0, &buildQuaternionMethodTable, Name("buildQuaternionMethod", false),
                       0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("buildQuaternionXAxis", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x0, Name("controlItem", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("attachJointName", false), noTypeName(), 0x64);
        fields.push(field);
        Object016c73f0 &weightTable = weightNames05822ab0();
        if (weightTable.size() == 0) {
            weightTable.add(Name("Light"), 0);
            weightTable.add(Name("Medium"), 1);
            weightTable.add(Name("Heavy"), 2);
        }
        field.setNamed(0x0, 0x0, &weightTable, Name("weight", false), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("additionalHandSpace", false), noTypeName(), 0x6c);
        fields.push(field);
        fields.lock.unlock();
        D_5822300 = FUN_00cbb0e0(D_5945a38, paAttrName(), D_5949950[0].index, 0x70, &fields, 0x100,
                                 FUN_00991dd0, FUN_00991fd0, &D_17ac6d0, 0);
    }
    D_16dc090 = saved;
}
