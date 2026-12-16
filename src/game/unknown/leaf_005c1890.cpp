/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_005c1730.cpp, leaf_005c1880.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_005c1730(void *, const Name &name);
void FUN_005c1880(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SoldierPaVariableExt */
extern Type00503fb0 *D_5809458; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58094a8 (guard 0x58094a0), 0x57dbf38 (guard 0x57dbf30)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &soldierPaVariableExtName() /* derived name */
{
    static Name D_58094a8("SoldierPaVariableExt", false);
    return D_58094a8;
}

inline const Name &paVariableExtName() /* derived name */
{
    static Name D_57dbf38("PaVariableExt", false);
    return D_57dbf38;
}

/* derived names: the named values of "gazeTargetType": guarded static tables (0x5809470, guard 0x5809468, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &gazeTargetTypeNames05809470() /* derived name */
{
    static Object016c73f0 D_5809470;
    return D_5809470;
}

/* derived names: the registration of the class "SoldierPaVariableExt" under "PaVariableExt" (0x1910 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "throwVec" at +0x1720 (kind 0x7); "spearAim" at +0x1730 (kind 0x7); "gazeTargetType" at +0x1740
 * (kind 0x0, on the table gazeTargetTypeNames); "gazeTargetName" at +0x1744 (kind 0xa);
 * "gazeTargetPos" at +0x1750 (kind 0x7); "gazeChange" at +0x1760 (kind 0x0); "gazeVisible" at
 * +0x1764 (kind 0x0); "gazeAIGazeSpeed" at +0x1768 (kind 0x4); "gazeDisableMIInfluence" at +0x176c
 * (kind 0x0); "gazeForceActive" at +0x1770 (kind 0x0); "gazeAIGazeSpeedOverwrite" at +0x1774 (kind
 * 0x0); "gazeAIGazeSpeedOverwriteValue" at +0x1778 (kind 0x4); "gazeAIAndPAGazeSpeedOverwrite" at
 * +0x177c (kind 0x0); "gazeAIAndPAGazeSpeedOverwriteValue" at +0x1780 (kind 0x4);
 * "homingHandTargetRArm" at +0x1788 (kind 0xc); "homingHandTargetLArm" at +0x1790 (kind 0xc);
 * "homingHandTargetRFoot" at +0x1798 (kind 0xc); "homingHandTargetLFoot" at +0x17a0 (kind 0xc);
 * "homingHandTargetSubRArm" at +0x17a8 (kind 0xc); "homingHandTargetSubLArm" at +0x17b0 (kind 0xc);
 * "homingHandTargetSubRFoot" at +0x17b8 (kind 0xc); "homingHandTargetSubLFoot" at +0x17c0 (kind
 * 0xc); "homingHandPosRArm" at +0x17d0 (kind 0x7); "homingHandPosLArm" at +0x17e0 (kind 0x7);
 * "homingHandPosRFoot" at +0x17f0 (kind 0x7); "homingHandPosLFoot" at +0x1800 (kind 0x7);
 * "homingHandPosRArmEnable" at +0x1810 (kind 0x0); "homingHandPosLArmEnable" at +0x1814 (kind 0x0);
 * "homingHandPosRFootEnable" at +0x1818 (kind 0x0); "homingHandPosLFootEnable" at +0x181c (kind
 * 0x0); "liftPosRt" at +0x1820 (kind 0x7); "liftPosLf" at +0x1830 (kind 0x7); "liftBasePosRt" at
 * +0x1840 (kind 0x7); "liftBasePosLf" at +0x1850 (kind 0x7); "liftPosUpdated" at +0x1860 (kind
 * 0x0); "liftObject" at +0x1868 (kind 0xc); "liftPaAttr" at +0x1870 (kind 0xc); "liftWeight" at
 * +0x1878 (kind 0xa); "choiceSearchHandContactRt" at +0x187c (kind 0x0); "choiceContactPosRt" at
 * +0x1880 (kind 0x7); "choiceSearchHandContactLf" at +0x1890 (kind 0x0); "choiceContactPosLf" at
 * +0x18a0 (kind 0x7); "strokeHandAttrGroup" at +0x18b0 (kind 0x0, flags 0x10000);
 * "strokeHandCrossFilteringPairA" at +0x18c8 (kind 0x0, flags 0x10000);
 * "strokeHandCrossFilteringPairB" at +0x18e0 (kind 0x0, flags 0x10000); "FootContact_velo" at
 * +0x18f8 (kind 0x7, flags 0x10000); then the registry's entry (0x5c5eae) */
// NONMATCHING: module only: 3776/3779 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134b170.cpp, 18370 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_005c1890()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5809458) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("throwVec", false), noTypeName(), 0x1720);
        fields.push(field);
        field.set(0x7, 0x0, Name("spearAim", false), noTypeName(), 0x1730);
        fields.push(field);
        Object016c73f0 &gazeTargetTypeTable = gazeTargetTypeNames05809470();
        if (gazeTargetTypeTable.size() == 0) {
            gazeTargetTypeTable.add(Name("None"), 0);
            gazeTargetTypeTable.add(Name("Entity"), 1);
            gazeTargetTypeTable.add(Name("Position"), 2);
        }
        field.setNamed(0x0, 0x0, &gazeTargetTypeTable, Name("gazeTargetType", false), 0x1740);
        fields.push(field);
        field.set(0xa, 0x0, Name("gazeTargetName", false), noTypeName(), 0x1744);
        fields.push(field);
        field.set(0x7, 0x0, Name("gazeTargetPos", false), noTypeName(), 0x1750);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeChange", false), noTypeName(), 0x1760);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeVisible", false), noTypeName(), 0x1764);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAIGazeSpeed", false), noTypeName(), 0x1768);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeDisableMIInfluence", false), noTypeName(), 0x176c);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeForceActive", false), noTypeName(), 0x1770);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeAIGazeSpeedOverwrite", false), noTypeName(), 0x1774);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAIGazeSpeedOverwriteValue", false), noTypeName(), 0x1778);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeAIAndPAGazeSpeedOverwrite", false), noTypeName(), 0x177c);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAIAndPAGazeSpeedOverwriteValue", false), noTypeName(),
                  0x1780);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetRArm", false), D_5949950[0], 0x1788);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetLArm", false), D_5949950[0], 0x1790);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetRFoot", false), D_5949950[0], 0x1798);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetLFoot", false), D_5949950[0], 0x17a0);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubRArm", false), D_5949950[0], 0x17a8);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubLArm", false), D_5949950[0], 0x17b0);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubRFoot", false), D_5949950[0], 0x17b8);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubLFoot", false), D_5949950[0], 0x17c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosRArm", false), noTypeName(), 0x17d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosLArm", false), noTypeName(), 0x17e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosRFoot", false), noTypeName(), 0x17f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosLFoot", false), noTypeName(), 0x1800);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosRArmEnable", false), noTypeName(), 0x1810);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosLArmEnable", false), noTypeName(), 0x1814);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosRFootEnable", false), noTypeName(), 0x1818);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosLFootEnable", false), noTypeName(), 0x181c);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftPosRt", false), noTypeName(), 0x1820);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftPosLf", false), noTypeName(), 0x1830);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftBasePosRt", false), noTypeName(), 0x1840);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftBasePosLf", false), noTypeName(), 0x1850);
        fields.push(field);
        field.set(0x0, 0x0, Name("liftPosUpdated", false), noTypeName(), 0x1860);
        fields.push(field);
        field.set(0xc, 0x0, Name("liftObject", false), D_5949950[0], 0x1868);
        fields.push(field);
        field.set(0xc, 0x0, Name("liftPaAttr", false), D_5949950[0], 0x1870);
        fields.push(field);
        field.set(0xa, 0x0, Name("liftWeight", false), noTypeName(), 0x1878);
        fields.push(field);
        field.set(0x0, 0x0, Name("choiceSearchHandContactRt", false), noTypeName(), 0x187c);
        fields.push(field);
        field.set(0x7, 0x0, Name("choiceContactPosRt", false), noTypeName(), 0x1880);
        fields.push(field);
        field.set(0x0, 0x0, Name("choiceSearchHandContactLf", false), noTypeName(), 0x1890);
        fields.push(field);
        field.set(0x7, 0x0, Name("choiceContactPosLf", false), noTypeName(), 0x18a0);
        fields.push(field);
        field.set(0x0, 0x10000, Name("strokeHandAttrGroup", false), noTypeName(), 0x18b0);
        fields.push(field);
        field.set(0x0, 0x10000, Name("strokeHandCrossFilteringPairA", false), noTypeName(), 0x18c8);
        fields.push(field);
        field.set(0x0, 0x10000, Name("strokeHandCrossFilteringPairB", false), noTypeName(), 0x18e0);
        fields.push(field);
        field.set(0x7, 0x10000, Name("FootContact_velo", false), noTypeName(), 0x18f8);
        fields.push(field);
        fields.lock.unlock();
        D_5809458 = FUN_00cbb0e0(D_5945a38, soldierPaVariableExtName(), paVariableExtName().index,
                                 0x1910, &fields, 0x100, FUN_005c1730, FUN_005c1880, 0, 0);
    }
    D_16dc090 = saved;
}
