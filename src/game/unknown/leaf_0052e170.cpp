/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object016cb0c0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0052e010.cpp, leaf_0052e160.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0052e010(void *, const Name &name);
void FUN_0052e160(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorFurControlExt */
extern Type00503fb0 *D_57db358; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0x5320eb): D_179f7c0, an 8-byte object: its vptr 0x16ab550 alone (read at 0x179f7c0). The words beside
 * it belong to other objects (0x179f7b8: an object of the vptr 0x16caf78; from 0x179f7c8 a zero
 * word and the pointer 0x57dc0c0, not read). No other reference in the text; its class is not
 * modelled here, so it is declared and its address passed */
class Object016ab540;
extern Object016ab540 D_179f7c0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cb0b8 (guard 0x57cb0b0), 0x57db570 (guard 0x57db568), 0x57db390 (guard 0x57db388), 0x57db580 (guard 0x57db578), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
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

inline const Name &meshName() /* derived name */
{
    static Name D_57db570("Mesh", false);
    return D_57db570;
}

inline const Name &condorFurParamName() /* derived name */
{
    static Name D_57db390("CondorFurParam", false);
    return D_57db390;
}

inline const Name &condorFurControlExtName() /* derived name */
{
    static Name D_57db580("CondorFurControlExt", false);
    return D_57db580;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "flag", "furShow", "furDamagedPart": guarded static tables (0x57db3a0, guard 0x57db398, vtable 0x16c7020; 0x57db4c8, guard 0x57db4c0, vtable 0x16cb078; 0x57db518, guard 0x57db510, vtable 0x16cb0c0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagNames057db3a0() /* derived name */
{
    static Object016c7020 D_57db3a0;
    return D_57db3a0;
}

inline Object016cb078 &furShowNames057db4c8() /* derived name */
{
    static Object016cb078 D_57db4c8;
    return D_57db4c8;
}

inline Object016cb0c0 &furDamagedPartNames057db518() /* derived name */
{
    static Object016cb0c0 D_57db518;
    return D_57db518;
}

/* derived names: the registration of the class "CondorFurControlExt" under "EntityExt" (0x1e0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flag" at +0x50 (kind 0x1, on the table flagNames); "furShow" at +0x58 (kind 0x0, on the table
 * furShowNames); "furAnimRanges" at +0xd0 (kind 0x4, flags 0x10000); "furBlood" at +0xe8 (kind
 * 0x9); "furBloodDry" at +0xf0 (kind 0x9); "furBloodDrySpeed" at +0xf8 (kind 0x4); "furDirty" at
 * +0xfc (kind 0x9); "furDirtyDry" at +0x104 (kind 0x9); "furDirtyDrySpeed" at +0x10c (kind 0x4);
 * "furWashSpeed" at +0x110 (kind 0x4); "furMoveScale" at +0x114 (kind 0x4); "waterMoveScale" at
 * +0x118 (kind 0x4); "furScale" at +0x11c (kind 0x4); "furWingScale" at +0x120 (kind 0x5);
 * "boneWingL" at +0x198 (kind 0xc, flags 0x2); "boneWingR" at +0x1a0 (kind 0xc, flags 0x2);
 * "furDamagedAmount1" at +0x128 (kind 0x5); "furDamagedAmount2" at +0x130 (kind 0x5);
 * "furDamagedDensity" at +0x138 (kind 0x4); "furDamagedPart" at +0x13c (kind 0x0, on the table
 * furDamagedPartNames); "furBristleAmount" at +0x140 (kind 0x4); "furBristleSpeed" at +0x144 (kind
 * 0x5); "furPaint" at +0x14c (kind 0x9); "morphRate" at +0x154 (kind 0x4); "debugDryLerp" at +0x158
 * (kind 0x4, flags 0x2); "modelHash" at +0x15c (kind 0x1, flags 0x2); "meshes" at +0x160 (kind 0xc,
 * flags 0x10012); "params" at +0x178 (kind 0xc, flags 0x10012); "restore" at +0x1b8 (kind 0xc,
 * flags 0x10012); then the registry's entry (0x532132) */
// NONMATCHING: module only: 3470/3473 in the wide mini with leaf_0052e010.cpp, leaf_0052e160.cpp,
// leaf_00d0c810.cpp, leaf_01358510.cpp and leaf_013586b0.cpp, 16738 bytes as the base: the family's
// post-RA residual only (leaf_007b1760.cpp)
void FUN_0052e170()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57db358) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagTable = flagNames057db3a0();
        if (flagTable.size() == 0) {
            flagTable.set(Name("DisableRendering"), 0, 2, 0);
            flagTable.set(Name("DisableSimuluation"), 1, 2, 0);
            flagTable.set(Name("DisablePAUpdate"), 2, 2, 0);
            flagTable.set(Name("I_am_Trico"), 3, 3, 0);
            flagTable.set(Name("I_am_Arico"), 4, 3, 0);
            flagTable.set(Name("I_am_Other"), 5, 3, 0);
            flagTable.set(Name("ZeroLimitAngluar"), 6, 2, 0);
            flagTable.set(Name("ShareSwingType"), 7, 2, 0);
            flagTable.set(Name("ResetBuffer"), 8, 2, 0);
            flagTable.set(Name("EraseBuffer"), 9, 2, 0);
            flagTable.set(Name("EraseWaterAlways"), 10, 2, 0);
            flagTable.set(Name("PauseTimeLapsing"), 11, 0, 0);
            flagTable.set(Name("SaveEffectData"), 12, 2, 0);
            flagTable.set(Name("SavePaintData"), 13, 2, 0);
            flagTable.set(Name("LoadEffectData"), 14, 2, 0);
            flagTable.set(Name("LoadPaintData"), 15, 2, 0);
            flagTable.set(Name("CheckPaintCompleted"), 16, 2, 0);
            flagTable.set(Name("ResultPaintCompleted"), 17, 2, 0);
            flagTable.set(Name("ResultPaintIncompleted"), 18, 2, 0);
        }
        field.setNamed(0x1, 0x0, &flagTable, Name("flag", false), 0x50);
        fields.push(field);
        Object016cb078 &furShowTable = furShowNames057db4c8();
        if (furShowTable.size() == 0) {
            furShowTable.add(Name("Fur_TC"), 0);
            furShowTable.add(Name("Fur_FL1"), 1);
            furShowTable.add(Name("Fur_FB2"), 2);
            furShowTable.add(Name("Fur_FL2"), 3);
            furShowTable.add(Name("Fur_CH"), 4);
            furShowTable.add(Name("Fur_ST"), 5);
        }
        field.setNamed(0x0, 0x0, &furShowTable, Name("furShow", false), 0x58);
        fields.push(field);
        field.set(0x4, 0x10000, Name("furAnimRanges", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x9, 0x0, Name("furBlood", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x9, 0x0, Name("furBloodDry", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("furBloodDrySpeed", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0x9, 0x0, Name("furDirty", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x9, 0x0, Name("furDirtyDry", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x4, 0x0, Name("furDirtyDrySpeed", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x0, Name("furWashSpeed", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("furMoveScale", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterMoveScale", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x0, Name("furScale", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x5, 0x0, Name("furWingScale", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0xc, 0x2, Name("boneWingL", false), boneName(), 0x198);
        fields.push(field);
        field.set(0xc, 0x2, Name("boneWingR", false), boneName(), 0x1a0);
        fields.push(field);
        field.set(0x5, 0x0, Name("furDamagedAmount1", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x5, 0x0, Name("furDamagedAmount2", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("furDamagedDensity", false), noTypeName(), 0x138);
        fields.push(field);
        Object016cb0c0 &furDamagedPartTable = furDamagedPartNames057db518();
        if (furDamagedPartTable.size() == 0) {
            furDamagedPartTable.add(Name("FurDamage_None"), 0);
            furDamagedPartTable.add(Name("FurDamage_TC"), 1);
            furDamagedPartTable.add(Name("FurDamage_FB2"), 2);
            furDamagedPartTable.add(Name("FurDamage_FF"), 3);
            furDamagedPartTable.add(Name("FurDamage_CH"), 4);
            furDamagedPartTable.add(Name("FurDamage_ST"), 5);
            furDamagedPartTable.add(Name("FurDamage_AT"), 6);
        }
        field.setNamed(0x0, 0x0, &furDamagedPartTable, Name("furDamagedPart", false), 0x13c);
        fields.push(field);
        field.set(0x4, 0x0, Name("furBristleAmount", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x5, 0x0, Name("furBristleSpeed", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x9, 0x0, Name("furPaint", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0x4, 0x0, Name("morphRate", false), noTypeName(), 0x154);
        fields.push(field);
        field.set(0x4, 0x2, Name("debugDryLerp", false), noTypeName(), 0x158);
        fields.push(field);
        field.set(0x1, 0x2, Name("modelHash", false), noTypeName(), 0x15c);
        fields.push(field);
        field.set(0xc, 0x10012, Name("meshes", false), meshName(), 0x160);
        fields.push(field);
        field.set(0xc, 0x10012, Name("params", false), condorFurParamName(), 0x178);
        fields.push(field);
        field.set(0xc, 0x10012, Name("restore", false), condorFurParamName(), 0x1b8);
        fields.push(field);
        fields.lock.unlock();
        D_57db358 = FUN_00cbb0e0(D_5945a38, condorFurControlExtName(), entityExtName().index, 0x1e0,
                                 &fields, 0x100, FUN_0052e010, FUN_0052e160, &D_179f7c0, 0);
    }
    D_16dc090 = saved;
}
