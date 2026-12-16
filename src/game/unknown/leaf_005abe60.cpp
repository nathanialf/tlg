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
 * registry when its caller gives none (leaf_005abd00.cpp, leaf_005abe50.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_005abd00(void *, const Name &name);
void FUN_005abe50(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PlayerPaVariableExt */
extern Type00503fb0 *D_57fd498; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57fd4e8 (guard 0x57fd4e0), 0x57dbf38 (guard 0x57dbf30)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &playerPaVariableExtName() /* derived name */
{
    static Name D_57fd4e8("PlayerPaVariableExt", false);
    return D_57fd4e8;
}

inline const Name &paVariableExtName() /* derived name */
{
    static Name D_57dbf38("PaVariableExt", false);
    return D_57dbf38;
}

/* derived names: the named values of "gazeTargetType": guarded static tables (0x57fd4b0, guard 0x57fd4a8, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &gazeTargetTypeNames057fd4b0() /* derived name */
{
    static Object016c73f0 D_57fd4b0;
    return D_57fd4b0;
}

/* derived names: the registration of the class "PlayerPaVariableExt" under "PaVariableExt" (0x1ea0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "G_targetPos_W" at +0x1cc0 (kind 0x7); "gazeTargetType" at +0x1cd0 (kind 0x0, on the table
 * gazeTargetTypeNames); "gazeTargetName" at +0x1cd4 (kind 0xa); "gazeTargetPos" at +0x1ce0 (kind
 * 0x7); "gazeChange" at +0x1cf0 (kind 0x0); "gazeVisible" at +0x1cf4 (kind 0x0); "gazeAIGazeSpeed"
 * at +0x1cf8 (kind 0x4); "gazeDisableMIInfluence" at +0x1cfc (kind 0x0); "gazeForceActive" at
 * +0x1d00 (kind 0x0); "gazeAIGazeSpeedOverwrite" at +0x1d04 (kind 0x0);
 * "gazeAIGazeSpeedOverwriteValue" at +0x1d08 (kind 0x4); "gazeAIAndPAGazeSpeedOverwrite" at +0x1d0c
 * (kind 0x0); "gazeAIAndPAGazeSpeedOverwriteValue" at +0x1d10 (kind 0x4); "homingHandTargetRArm" at
 * +0x1d18 (kind 0xc); "homingHandTargetLArm" at +0x1d20 (kind 0xc); "homingHandTargetRFoot" at
 * +0x1d28 (kind 0xc); "homingHandTargetLFoot" at +0x1d30 (kind 0xc); "homingHandTargetSubRArm" at
 * +0x1d38 (kind 0xc); "homingHandTargetSubLArm" at +0x1d40 (kind 0xc); "homingHandTargetSubRFoot"
 * at +0x1d48 (kind 0xc); "homingHandTargetSubLFoot" at +0x1d50 (kind 0xc); "homingHandPosRArm" at
 * +0x1d60 (kind 0x7); "homingHandPosLArm" at +0x1d70 (kind 0x7); "homingHandPosRFoot" at +0x1d80
 * (kind 0x7); "homingHandPosLFoot" at +0x1d90 (kind 0x7); "homingHandPosRArmEnable" at +0x1da0
 * (kind 0x0); "homingHandPosLArmEnable" at +0x1da4 (kind 0x0); "homingHandPosRFootEnable" at
 * +0x1da8 (kind 0x0); "homingHandPosLFootEnable" at +0x1dac (kind 0x0); "liftPosRt" at +0x1db0
 * (kind 0x7); "liftPosLf" at +0x1dc0 (kind 0x7); "liftBasePosRt" at +0x1dd0 (kind 0x7);
 * "liftBasePosLf" at +0x1de0 (kind 0x7); "liftPosUpdated" at +0x1df0 (kind 0x0); "liftObject" at
 * +0x1df8 (kind 0xc); "liftPaAttr" at +0x1e00 (kind 0xc); "liftWeight" at +0x1e08 (kind 0xa);
 * "choiceSearchHandContactRt" at +0x1e0c (kind 0x0); "choiceContactPosRt" at +0x1e10 (kind 0x7);
 * "choiceSearchHandContactLf" at +0x1e20 (kind 0x0); "choiceContactPosLf" at +0x1e30 (kind 0x7);
 * "strokeHandAttrGroup" at +0x1e40 (kind 0x0, flags 0x10000); "strokeHandCrossFilteringPairA" at
 * +0x1e58 (kind 0x0, flags 0x10000); "strokeHandCrossFilteringPairB" at +0x1e70 (kind 0x0, flags
 * 0x10000); "FootContact_velo" at +0x1e88 (kind 0x7, flags 0x10000); then the registry's entry
 * (0x5b0300) */
// NONMATCHING: module only: 3698/3701 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134b170.cpp, 17986 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_005abe60()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57fd498) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("G_targetPos_W", false), noTypeName(), 0x1cc0);
        fields.push(field);
        Object016c73f0 &gazeTargetTypeTable = gazeTargetTypeNames057fd4b0();
        if (gazeTargetTypeTable.size() == 0) {
            gazeTargetTypeTable.add(Name("None"), 0);
            gazeTargetTypeTable.add(Name("Entity"), 1);
            gazeTargetTypeTable.add(Name("Position"), 2);
        }
        field.setNamed(0x0, 0x0, &gazeTargetTypeTable, Name("gazeTargetType", false), 0x1cd0);
        fields.push(field);
        field.set(0xa, 0x0, Name("gazeTargetName", false), noTypeName(), 0x1cd4);
        fields.push(field);
        field.set(0x7, 0x0, Name("gazeTargetPos", false), noTypeName(), 0x1ce0);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeChange", false), noTypeName(), 0x1cf0);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeVisible", false), noTypeName(), 0x1cf4);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAIGazeSpeed", false), noTypeName(), 0x1cf8);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeDisableMIInfluence", false), noTypeName(), 0x1cfc);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeForceActive", false), noTypeName(), 0x1d00);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeAIGazeSpeedOverwrite", false), noTypeName(), 0x1d04);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAIGazeSpeedOverwriteValue", false), noTypeName(), 0x1d08);
        fields.push(field);
        field.set(0x0, 0x0, Name("gazeAIAndPAGazeSpeedOverwrite", false), noTypeName(), 0x1d0c);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAIAndPAGazeSpeedOverwriteValue", false), noTypeName(),
                  0x1d10);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetRArm", false), D_5949950[0], 0x1d18);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetLArm", false), D_5949950[0], 0x1d20);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetRFoot", false), D_5949950[0], 0x1d28);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetLFoot", false), D_5949950[0], 0x1d30);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubRArm", false), D_5949950[0], 0x1d38);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubLArm", false), D_5949950[0], 0x1d40);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubRFoot", false), D_5949950[0], 0x1d48);
        fields.push(field);
        field.set(0xc, 0x0, Name("homingHandTargetSubLFoot", false), D_5949950[0], 0x1d50);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosRArm", false), noTypeName(), 0x1d60);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosLArm", false), noTypeName(), 0x1d70);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosRFoot", false), noTypeName(), 0x1d80);
        fields.push(field);
        field.set(0x7, 0x0, Name("homingHandPosLFoot", false), noTypeName(), 0x1d90);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosRArmEnable", false), noTypeName(), 0x1da0);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosLArmEnable", false), noTypeName(), 0x1da4);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosRFootEnable", false), noTypeName(), 0x1da8);
        fields.push(field);
        field.set(0x0, 0x0, Name("homingHandPosLFootEnable", false), noTypeName(), 0x1dac);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftPosRt", false), noTypeName(), 0x1db0);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftPosLf", false), noTypeName(), 0x1dc0);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftBasePosRt", false), noTypeName(), 0x1dd0);
        fields.push(field);
        field.set(0x7, 0x0, Name("liftBasePosLf", false), noTypeName(), 0x1de0);
        fields.push(field);
        field.set(0x0, 0x0, Name("liftPosUpdated", false), noTypeName(), 0x1df0);
        fields.push(field);
        field.set(0xc, 0x0, Name("liftObject", false), D_5949950[0], 0x1df8);
        fields.push(field);
        field.set(0xc, 0x0, Name("liftPaAttr", false), D_5949950[0], 0x1e00);
        fields.push(field);
        field.set(0xa, 0x0, Name("liftWeight", false), noTypeName(), 0x1e08);
        fields.push(field);
        field.set(0x0, 0x0, Name("choiceSearchHandContactRt", false), noTypeName(), 0x1e0c);
        fields.push(field);
        field.set(0x7, 0x0, Name("choiceContactPosRt", false), noTypeName(), 0x1e10);
        fields.push(field);
        field.set(0x0, 0x0, Name("choiceSearchHandContactLf", false), noTypeName(), 0x1e20);
        fields.push(field);
        field.set(0x7, 0x0, Name("choiceContactPosLf", false), noTypeName(), 0x1e30);
        fields.push(field);
        field.set(0x0, 0x10000, Name("strokeHandAttrGroup", false), noTypeName(), 0x1e40);
        fields.push(field);
        field.set(0x0, 0x10000, Name("strokeHandCrossFilteringPairA", false), noTypeName(), 0x1e58);
        fields.push(field);
        field.set(0x0, 0x10000, Name("strokeHandCrossFilteringPairB", false), noTypeName(), 0x1e70);
        fields.push(field);
        field.set(0x7, 0x10000, Name("FootContact_velo", false), noTypeName(), 0x1e88);
        fields.push(field);
        fields.lock.unlock();
        D_57fd498 = FUN_00cbb0e0(D_5945a38, playerPaVariableExtName(), paVariableExtName().index,
                                 0x1ea0, &fields, 0x100, FUN_005abd00, FUN_005abe50, 0, 0);
    }
    D_16dc090 = saved;
}
