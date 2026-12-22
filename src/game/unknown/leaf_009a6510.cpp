/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_009a5ec0.cpp, leaf_009a6500.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_009a5ec0(void *, const Name &name);
void FUN_009a6500(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of TouchWallParam */
extern Type00503fb0 *D_5822348; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5822be8 (guard 0x5822be0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &touchWallParamName() /* derived name */
{
    static Name D_5822be8("TouchWallParam", false);
    return D_5822be8;
}

/* derived names: the registration of the class "TouchWallParam" under "Object" (0x3b0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "default" at +0x24 (kind 0xa); "paramInterpTime" at +0x28 (kind 0x4); "paramInterpTime_DF" at
 * +0x2c (kind 0x1); "diskHeight" at +0x30 (kind 0x4); "diskHeight_DF" at +0x34 (kind 0x1);
 * "raycastStartHeight" at +0x38 (kind 0x4); "raycastStartHeight_DF" at +0x3c (kind 0x1);
 * "applySlopeStandOffset" at +0x40 (kind 0x4); "applySlopeStandOffset_DF" at +0x44 (kind 0x1);
 * "handOffset" at +0x50 (kind 0x7); "handOffset_DF" at +0x60 (kind 0x1); "basePosOffset" at +0x70
 * (kind 0x7); "basePosOffset_DF" at +0x80 (kind 0x1); "diskOffsetsVec" at +0x90 (kind 0x7);
 * "diskOffsetsVec_DF" at +0xa0 (kind 0x1); "diskSlopeAnglesVec" at +0xb0 (kind 0x7);
 * "diskSlopeAnglesVec_DF" at +0xc0 (kind 0x1); "testHeightIn" at +0xd0 (kind 0x7);
 * "testHeightIn_DF" at +0xe0 (kind 0x1); "testHeightOut" at +0xf0 (kind 0x7); "testHeightOut_DF" at
 * +0x100 (kind 0x1); "testBehindIn" at +0x104 (kind 0x4); "testBehindIn_DF" at +0x108 (kind 0x1);
 * "testBehindOut" at +0x10c (kind 0x4); "testBehindOut_DF" at +0x110 (kind 0x1);
 * "testBehindAngleIn" at +0x114 (kind 0x4); "testBehindAngleIn_DF" at +0x118 (kind 0x1);
 * "testBehindAngleOut" at +0x11c (kind 0x4); "testBehindAngleOut_DF" at +0x120 (kind 0x1);
 * "testDistanceFrontMinMax" at +0x130 (kind 0x7); "testDistanceFrontMinMax_DF" at +0x140 (kind
 * 0x1); "testDistanceSideMinMax" at +0x150 (kind 0x7); "testDistanceSideMinMax_DF" at +0x160 (kind
 * 0x1); "testDistanceBackMinMax" at +0x170 (kind 0x7); "testDistanceBackMinMax_DF" at +0x180 (kind
 * 0x1); "testMarginFrontMinMax" at +0x190 (kind 0x7); "testMarginFrontMinMax_DF" at +0x1a0 (kind
 * 0x1); "testMarginSideMinMax" at +0x1b0 (kind 0x7); "testMarginSideMinMax_DF" at +0x1c0 (kind
 * 0x1); "testMarginBackMinMax" at +0x1d0 (kind 0x7); "testMarginBackMinMax_DF" at +0x1e0 (kind
 * 0x1); "testTangentFrontMinMax" at +0x1f0 (kind 0x7); "testTangentFrontMinMax_DF" at +0x200 (kind
 * 0x1); "testTangentSideMinMax" at +0x210 (kind 0x7); "testTangentSideMinMax_DF" at +0x220 (kind
 * 0x1); "testTangentBackMinMax" at +0x230 (kind 0x7); "testTangentBackMinMax_DF" at +0x240 (kind
 * 0x1); "testAnglerVelocity" at +0x244 (kind 0x4); "testAnglerVelocity_DF" at +0x248 (kind 0x1);
 * "testOpposite" at +0x24c (kind 0x4); "testOpposite_DF" at +0x250 (kind 0x1); "maxTwistAngle" at
 * +0x254 (kind 0x4); "maxTwistAngle_DF" at +0x258 (kind 0x1); "twistStartAngle" at +0x25c (kind
 * 0x4); "twistStartAngle_DF" at +0x260 (kind 0x1); "twistEndAngle" at +0x264 (kind 0x4);
 * "twistEndAngle_DF" at +0x268 (kind 0x1); "twistWeightRoot" at +0x26c (kind 0x4);
 * "twistWeightRoot_DF" at +0x270 (kind 0x1); "twistWeightSpine" at +0x274 (kind 0x4);
 * "twistWeightSpine_DF" at +0x278 (kind 0x1); "twistWeightSpine1" at +0x27c (kind 0x4);
 * "twistWeightSpine1_DF" at +0x280 (kind 0x1); "twistWeightSpine2" at +0x284 (kind 0x4);
 * "twistWeightSpine2_DF" at +0x288 (kind 0x1); "twistWeightSpine3" at +0x28c (kind 0x4);
 * "twistWeightSpine3_DF" at +0x290 (kind 0x1); "twistForceCloseToWall" at +0x294 (kind 0x4);
 * "twistForceCloseToWall_DF" at +0x298 (kind 0x1); "rollStartAngle" at +0x29c (kind 0x4);
 * "rollStartAngle_DF" at +0x2a0 (kind 0x1); "rollMidAngle" at +0x2a4 (kind 0x4); "rollMidAngle_DF"
 * at +0x2a8 (kind 0x1); "rollEndAngle" at +0x2ac (kind 0x4); "rollEndAngle_DF" at +0x2b0 (kind
 * 0x1); "rollStartDistance" at +0x2b4 (kind 0x4); "rollStartDistance_DF" at +0x2b8 (kind 0x1);
 * "rollMidDistance" at +0x2bc (kind 0x4); "rollMidDistance_DF" at +0x2c0 (kind 0x1);
 * "rollEndDistance" at +0x2c4 (kind 0x4); "rollEndDistance_DF" at +0x2c8 (kind 0x1);
 * "rollWeightPelvis" at +0x2cc (kind 0x4); "rollWeightPelvis_DF" at +0x2d0 (kind 0x1);
 * "rollWeightRoot" at +0x2d4 (kind 0x4); "rollWeightRoot_DF" at +0x2d8 (kind 0x1);
 * "rollWeightSpine" at +0x2dc (kind 0x4); "rollWeightSpine_DF" at +0x2e0 (kind 0x1);
 * "rollWeightSpine1" at +0x2e4 (kind 0x4); "rollWeightSpine1_DF" at +0x2e8 (kind 0x1);
 * "rollWeightSpine2" at +0x2ec (kind 0x4); "rollWeightSpine2_DF" at +0x2f0 (kind 0x1);
 * "rollWeightSpine3" at +0x2f4 (kind 0x4); "rollWeightSpine3_DF" at +0x2f8 (kind 0x1);
 * "rollStartHeight" at +0x2fc (kind 0x4); "rollStartHeight_DF" at +0x300 (kind 0x1);
 * "rollMidHeight" at +0x304 (kind 0x4); "rollMidHeight_DF" at +0x308 (kind 0x1); "rollEndHeight" at
 * +0x30c (kind 0x4); "rollEndHeight_DF" at +0x310 (kind 0x1); "rollHeightRatioStart" at +0x314
 * (kind 0x4); "rollHeightRatioStart_DF" at +0x318 (kind 0x1); "rollHeightRatioMid" at +0x31c (kind
 * 0x4); "rollHeightRatioMid_DF" at +0x320 (kind 0x1); "rollHeightRatioEnd" at +0x324 (kind 0x4);
 * "rollHeightRatioEnd_DF" at +0x328 (kind 0x1); "rootSlideHorizontalStartOffset" at +0x32c (kind
 * 0x4); "rootSlideHorizontalStartOffset_DF" at +0x330 (kind 0x1); "rootSlideVerticalStartOffset" at
 * +0x334 (kind 0x4); "rootSlideVerticalStartOffset_DF" at +0x338 (kind 0x1);
 * "rootSlideHorizontalMidOffset" at +0x33c (kind 0x4); "rootSlideHorizontalMidOffset_DF" at +0x340
 * (kind 0x1); "rootSlideVerticalMidOffset" at +0x344 (kind 0x4); "rootSlideVerticalMidOffset_DF" at
 * +0x348 (kind 0x1); "rootSlideHorizontalEndOffset" at +0x34c (kind 0x4);
 * "rootSlideHorizontalEndOffset_DF" at +0x350 (kind 0x1); "rootSlideVerticalEndOffset" at +0x354
 * (kind 0x4); "rootSlideVerticalEndOffset_DF" at +0x358 (kind 0x1); "rootSlideStartDistance" at
 * +0x35c (kind 0x4); "rootSlideStartDistance_DF" at +0x360 (kind 0x1); "rootSlideMidDistance" at
 * +0x364 (kind 0x4); "rootSlideMidDistance_DF" at +0x368 (kind 0x1); "rootSlideEndDistance" at
 * +0x36c (kind 0x4); "rootSlideEndDistance_DF" at +0x370 (kind 0x1); "rollLegStartOffset" at +0x374
 * (kind 0x4); "rollLegStartOffset_DF" at +0x378 (kind 0x1); "rollLegMidOffset" at +0x37c (kind
 * 0x4); "rollLegMidOffset_DF" at +0x380 (kind 0x1); "rollLegEndOffset" at +0x384 (kind 0x4);
 * "rollLegEndOffset_DF" at +0x388 (kind 0x1); "rollLegStartDistance" at +0x38c (kind 0x4);
 * "rollLegStartDistance_DF" at +0x390 (kind 0x1); "rollLegMidDistance" at +0x394 (kind 0x4);
 * "rollLegMidDistance_DF" at +0x398 (kind 0x1); "rollLegEndDistance" at +0x39c (kind 0x4);
 * "rollLegEndDistance_DF" at +0x3a0 (kind 0x1); then the registry's entry (0x9b30b7) */
void FUN_009a6510()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5822348) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("default", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("paramInterpTime", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("paramInterpTime_DF", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("diskHeight", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x1, 0x0, Name("diskHeight_DF", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastStartHeight", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x1, 0x0, Name("raycastStartHeight_DF", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("applySlopeStandOffset", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x1, 0x0, Name("applySlopeStandOffset_DF", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x7, 0x0, Name("handOffset", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x1, 0x0, Name("handOffset_DF", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x7, 0x0, Name("basePosOffset", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x1, 0x0, Name("basePosOffset_DF", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x0, Name("diskOffsetsVec", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x1, 0x0, Name("diskOffsetsVec_DF", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x7, 0x0, Name("diskSlopeAnglesVec", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x1, 0x0, Name("diskSlopeAnglesVec_DF", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x7, 0x0, Name("testHeightIn", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x1, 0x0, Name("testHeightIn_DF", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x7, 0x0, Name("testHeightOut", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x1, 0x0, Name("testHeightOut_DF", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("testBehindIn", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x1, 0x0, Name("testBehindIn_DF", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("testBehindOut", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x1, 0x0, Name("testBehindOut_DF", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("testBehindAngleIn", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x1, 0x0, Name("testBehindAngleIn_DF", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x0, Name("testBehindAngleOut", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x1, 0x0, Name("testBehindAngleOut_DF", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x7, 0x0, Name("testDistanceFrontMinMax", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x1, 0x0, Name("testDistanceFrontMinMax_DF", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x7, 0x0, Name("testDistanceSideMinMax", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x1, 0x0, Name("testDistanceSideMinMax_DF", false), noTypeName(), 0x160);
        fields.push(field);
        field.set(0x7, 0x0, Name("testDistanceBackMinMax", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x1, 0x0, Name("testDistanceBackMinMax_DF", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x7, 0x0, Name("testMarginFrontMinMax", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x1, 0x0, Name("testMarginFrontMinMax_DF", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("testMarginSideMinMax", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x1, 0x0, Name("testMarginSideMinMax_DF", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("testMarginBackMinMax", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x1, 0x0, Name("testMarginBackMinMax_DF", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("testTangentFrontMinMax", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x1, 0x0, Name("testTangentFrontMinMax_DF", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x7, 0x0, Name("testTangentSideMinMax", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x1, 0x0, Name("testTangentSideMinMax_DF", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x7, 0x0, Name("testTangentBackMinMax", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x1, 0x0, Name("testTangentBackMinMax_DF", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x4, 0x0, Name("testAnglerVelocity", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x1, 0x0, Name("testAnglerVelocity_DF", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("testOpposite", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x1, 0x0, Name("testOpposite_DF", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxTwistAngle", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x1, 0x0, Name("maxTwistAngle_DF", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistStartAngle", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistStartAngle_DF", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistEndAngle", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistEndAngle_DF", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistWeightRoot", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistWeightRoot_DF", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistWeightSpine", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistWeightSpine_DF", false), noTypeName(), 0x278);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistWeightSpine1", false), noTypeName(), 0x27c);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistWeightSpine1_DF", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistWeightSpine2", false), noTypeName(), 0x284);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistWeightSpine2_DF", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistWeightSpine3", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistWeightSpine3_DF", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x4, 0x0, Name("twistForceCloseToWall", false), noTypeName(), 0x294);
        fields.push(field);
        field.set(0x1, 0x0, Name("twistForceCloseToWall_DF", false), noTypeName(), 0x298);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollStartAngle", false), noTypeName(), 0x29c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollStartAngle_DF", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollMidAngle", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollMidAngle_DF", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollEndAngle", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollEndAngle_DF", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollStartDistance", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollStartDistance_DF", false), noTypeName(), 0x2b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollMidDistance", false), noTypeName(), 0x2bc);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollMidDistance_DF", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollEndDistance", false), noTypeName(), 0x2c4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollEndDistance_DF", false), noTypeName(), 0x2c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollWeightPelvis", false), noTypeName(), 0x2cc);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollWeightPelvis_DF", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollWeightRoot", false), noTypeName(), 0x2d4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollWeightRoot_DF", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollWeightSpine", false), noTypeName(), 0x2dc);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollWeightSpine_DF", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollWeightSpine1", false), noTypeName(), 0x2e4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollWeightSpine1_DF", false), noTypeName(), 0x2e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollWeightSpine2", false), noTypeName(), 0x2ec);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollWeightSpine2_DF", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollWeightSpine3", false), noTypeName(), 0x2f4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollWeightSpine3_DF", false), noTypeName(), 0x2f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollStartHeight", false), noTypeName(), 0x2fc);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollStartHeight_DF", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollMidHeight", false), noTypeName(), 0x304);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollMidHeight_DF", false), noTypeName(), 0x308);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollEndHeight", false), noTypeName(), 0x30c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollEndHeight_DF", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollHeightRatioStart", false), noTypeName(), 0x314);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollHeightRatioStart_DF", false), noTypeName(), 0x318);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollHeightRatioMid", false), noTypeName(), 0x31c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollHeightRatioMid_DF", false), noTypeName(), 0x320);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollHeightRatioEnd", false), noTypeName(), 0x324);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollHeightRatioEnd_DF", false), noTypeName(), 0x328);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideHorizontalStartOffset", false), noTypeName(), 0x32c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideHorizontalStartOffset_DF", false), noTypeName(), 0x330);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideVerticalStartOffset", false), noTypeName(), 0x334);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideVerticalStartOffset_DF", false), noTypeName(), 0x338);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideHorizontalMidOffset", false), noTypeName(), 0x33c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideHorizontalMidOffset_DF", false), noTypeName(), 0x340);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideVerticalMidOffset", false), noTypeName(), 0x344);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideVerticalMidOffset_DF", false), noTypeName(), 0x348);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideHorizontalEndOffset", false), noTypeName(), 0x34c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideHorizontalEndOffset_DF", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideVerticalEndOffset", false), noTypeName(), 0x354);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideVerticalEndOffset_DF", false), noTypeName(), 0x358);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideStartDistance", false), noTypeName(), 0x35c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideStartDistance_DF", false), noTypeName(), 0x360);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideMidDistance", false), noTypeName(), 0x364);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideMidDistance_DF", false), noTypeName(), 0x368);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSlideEndDistance", false), noTypeName(), 0x36c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootSlideEndDistance_DF", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollLegStartOffset", false), noTypeName(), 0x374);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollLegStartOffset_DF", false), noTypeName(), 0x378);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollLegMidOffset", false), noTypeName(), 0x37c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollLegMidOffset_DF", false), noTypeName(), 0x380);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollLegEndOffset", false), noTypeName(), 0x384);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollLegEndOffset_DF", false), noTypeName(), 0x388);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollLegStartDistance", false), noTypeName(), 0x38c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollLegStartDistance_DF", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollLegMidDistance", false), noTypeName(), 0x394);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollLegMidDistance_DF", false), noTypeName(), 0x398);
        fields.push(field);
        field.set(0x4, 0x0, Name("rollLegEndDistance", false), noTypeName(), 0x39c);
        fields.push(field);
        field.set(0x1, 0x0, Name("rollLegEndDistance_DF", false), noTypeName(), 0x3a0);
        fields.push(field);
        fields.lock.unlock();
        D_5822348 = FUN_00cbb0e0(D_5945a38, touchWallParamName(), D_5949950[0].index, 0x3b0,
                                 &fields, 0x100, FUN_009a5ec0, FUN_009a6500, 0, 0);
    }
    D_16dc090 = saved;
}
