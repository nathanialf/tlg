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
 * registry when its caller gives none (FUN_00995da0, not yet written, leaf_009965e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00995da0(void *, const Name &name);
void FUN_009965e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of GazeParam */
extern Type00503fb0 *D_5822330; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5822b28 (guard 0x5822b20), 0x5822b48 (guard 0x5822b40), 0x5822b58 (guard 0x5822b50)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &jointLimitParamName() /* derived name */
{
    static Name D_5822b28("JointLimitParam", false);
    return D_5822b28;
}

inline const Name &gazeCommonParamName() /* derived name */
{
    static Name D_5822b48("GazeCommonParam", false);
    return D_5822b48;
}

inline const Name &gazeParamName() /* derived name */
{
    static Name D_5822b58("GazeParam", false);
    return D_5822b58;
}

/* derived names: the registration of the class "GazeParam" under "Object" (0x128 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "ungazeSpeedAtInvisible" at +0x24 (kind 0x4); "ungazeSpeedAtInvisible_DF" at +0x28 (kind 0x1);
 * "gazeSpeedAtVisible" at +0x2c (kind 0x4); "gazeSpeedAtVisible_DF" at +0x30 (kind 0x1);
 * "waitTimeAtInvisible" at +0x34 (kind 0x4); "waitTimeAtInvisible_DF" at +0x38 (kind 0x1);
 * "paGazeSpeed" at +0x3c (kind 0x4); "paGazeSpeed_DF" at +0x40 (kind 0x1); "paGazeEyeSpeed" at
 * +0x44 (kind 0x4); "paGazeEyeSpeed_DF" at +0x48 (kind 0x1); "eyeLimit" at +0x58 (kind 0xc);
 * "eyeLimit_DF" at +0x60 (kind 0x1); "paramInterpTime" at +0x4c (kind 0x4); "paramInterpTime_DF" at
 * +0x50 (kind 0x1); "rootParam" at +0x68 (kind 0xc); "rootParam_DF" at +0x70 (kind 0x1);
 * "spineRootParam" at +0x78 (kind 0xc); "spineRootParam_DF" at +0x80 (kind 0x1); "spineParam" at
 * +0x88 (kind 0xc); "spineParam_DF" at +0x90 (kind 0x1); "neckParam" at +0x98 (kind 0xc);
 * "neckParam_DF" at +0xa0 (kind 0x1); "headParam" at +0xa8 (kind 0xc); "headParam_DF" at +0xb0
 * (kind 0x1); "rootWeight" at +0xb4 (kind 0x4); "rootWeight_DF" at +0xb8 (kind 0x1); "spineWeight"
 * at +0xbc (kind 0x4); "spineWeight_DF" at +0xc0 (kind 0x1); "spine1Weight" at +0xc4 (kind 0x4);
 * "spine1Weight_DF" at +0xc8 (kind 0x1); "spine2Weight" at +0xcc (kind 0x4); "spine2Weight_DF" at
 * +0xd0 (kind 0x1); "spine3Weight" at +0xd4 (kind 0x4); "spine3Weight_DF" at +0xd8 (kind 0x1);
 * "shoulderRtWeight" at +0xdc (kind 0x4); "shoulderRtWeight_DF" at +0xe0 (kind 0x1);
 * "shoulderLfWeight" at +0xe4 (kind 0x4); "shoulderLfWeight_DF" at +0xe8 (kind 0x1); "neckWeight"
 * at +0xec (kind 0x4); "neckWeight_DF" at +0xf0 (kind 0x1); "headWeight" at +0xf4 (kind 0x4);
 * "headWeight_DF" at +0xf8 (kind 0x1); "upperCutAngle" at +0xfc (kind 0x4); "upperCutAngle_DF" at
 * +0x100 (kind 0x1); "lowerCutAngle" at +0x104 (kind 0x4); "lowerCutAngle_DF" at +0x108 (kind 0x1);
 * "poleCorrectionStart" at +0x10c (kind 0x4); "poleCorrectionStart_DF" at +0x110 (kind 0x1);
 * "gazeAxisInterpSpeed" at +0x114 (kind 0x4); "gazeAxisInterpSpeed_DF" at +0x118 (kind 0x1);
 * "default" at +0x11c (kind 0xa); "enableNewSpeedFeature" at +0x120 (kind 0x0); then the registry's
 * entry (0x99b665) */
void FUN_009965f0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5822330) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("ungazeSpeedAtInvisible", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0x0, Name("ungazeSpeedAtInvisible_DF", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeSpeedAtVisible", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0x0, Name("gazeSpeedAtVisible_DF", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("waitTimeAtInvisible", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x1, 0x0, Name("waitTimeAtInvisible_DF", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("paGazeSpeed", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x1, 0x0, Name("paGazeSpeed_DF", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("paGazeEyeSpeed", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x1, 0x0, Name("paGazeEyeSpeed_DF", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("eyeLimit", false), jointLimitParamName(), 0x58);
        fields.push(field);
        field.set(0x1, 0x0, Name("eyeLimit_DF", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("paramInterpTime", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x1, 0x0, Name("paramInterpTime_DF", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x0, Name("rootParam", false), gazeCommonParamName(), 0x68);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootParam_DF", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x0, Name("spineRootParam", false), gazeCommonParamName(), 0x78);
        fields.push(field);
        field.set(0x1, 0x0, Name("spineRootParam_DF", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x0, Name("spineParam", false), gazeCommonParamName(), 0x88);
        fields.push(field);
        field.set(0x1, 0x0, Name("spineParam_DF", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x0, Name("neckParam", false), gazeCommonParamName(), 0x98);
        fields.push(field);
        field.set(0x1, 0x0, Name("neckParam_DF", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("headParam", false), gazeCommonParamName(), 0xa8);
        fields.push(field);
        field.set(0x1, 0x0, Name("headParam_DF", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootWeight", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x1, 0x0, Name("rootWeight_DF", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("spineWeight", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x1, 0x0, Name("spineWeight_DF", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("spine1Weight", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x1, 0x0, Name("spine1Weight_DF", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("spine2Weight", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x1, 0x0, Name("spine2Weight_DF", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("spine3Weight", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x1, 0x0, Name("spine3Weight_DF", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("shoulderRtWeight", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x1, 0x0, Name("shoulderRtWeight_DF", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("shoulderLfWeight", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x1, 0x0, Name("shoulderLfWeight_DF", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckWeight", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x1, 0x0, Name("neckWeight_DF", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("headWeight", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x1, 0x0, Name("headWeight_DF", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0x4, 0x0, Name("upperCutAngle", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x1, 0x0, Name("upperCutAngle_DF", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("lowerCutAngle", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x1, 0x0, Name("lowerCutAngle_DF", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("poleCorrectionStart", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x1, 0x0, Name("poleCorrectionStart_DF", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAxisInterpSpeed", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x1, 0x0, Name("gazeAxisInterpSpeed_DF", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0xa, 0x0, Name("default", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableNewSpeedFeature", false), noTypeName(), 0x120);
        fields.push(field);
        fields.lock.unlock();
        D_5822330 = FUN_00cbb0e0(D_5945a38, gazeParamName(), D_5949950[0].index, 0x128, &fields,
                                 0x100, FUN_00995da0, FUN_009965e0, 0, 0);
    }
    D_16dc090 = saved;
}
