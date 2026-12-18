/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_0091b770.cpp, leaf_0091bb50.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0091b770(void *, const Name &name);
void FUN_0091bb50(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of TricoParticleGeneratorNormal hands the registry as its ninth argument: D_17ac6b0,
 * an 8-byte object: its vptr 0x16cc720 alone; its class is not modelled here, so it is declared and its address passed */
class Object016cc710;
extern Object016cc710 D_17ac6b0;

/* the registered type of TricoParticleGeneratorNormal */
extern Type00503fb0 *D_5820440;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5820798 (guard 0x5820790), 0x58207a8 (guard 0x58207a0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &tricoParticleGeneratorNormalName() /* derived name */
{
    static Name D_5820798("TricoParticleGeneratorNormal", false);
    return D_5820798;
}

inline const Name &particleGenerateObjectInformationName() /* derived name */
{
    static Name D_58207a8("ParticleGenerateObjectInformation", false);
    return D_58207a8;
}

/* derived names: the named values of "renderFlag", "emitFlags", "generateOffsetType", "_alignPath", "aspectFix", "isMultiplyEmitterScale", "flip", "textureFilter", "waterHitCheck", "waterDepthTest", "depthTes", "instanceAspectFix": guarded static tables (0x5820450, guard 0x5820448, vtable 0x16c72e0; 0x5820480, guard 0x5820478, vtable 0x16c7020; 0x58205a8, guard 0x58205a0, vtable 0x16c72e0; 0x58205d8, guard 0x58205d0, vtable 0x16c72e0; 0x5820608, guard 0x5820600, vtable 0x16c72e0; 0x5820638, guard 0x5820630, vtable 0x16c72e0; 0x5820668, guard 0x5820660, vtable 0x16c73a8; 0x58206a8, guard 0x58206a0, vtable 0x16c72e0; 0x58206d8, guard 0x58206d0, vtable 0x16c72e0; 0x5820708, guard 0x5820700, vtable 0x16c72e0; 0x5820738, guard 0x5820730, vtable 0x16c72e0; 0x5820768, guard 0x5820760, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &renderFlagNames05820450() /* derived name */
{
    static Object016c72e0 D_5820450;
    return D_5820450;
}

inline Object016c7020 &emitFlagsNames05820480() /* derived name */
{
    static Object016c7020 D_5820480;
    return D_5820480;
}

inline Object016c72e0 &generateOffsetTypeNames058205a8() /* derived name */
{
    static Object016c72e0 D_58205a8;
    return D_58205a8;
}

inline Object016c72e0 &_alignPathNames058205d8() /* derived name */
{
    static Object016c72e0 D_58205d8;
    return D_58205d8;
}

inline Object016c72e0 &aspectFixNames05820608() /* derived name */
{
    static Object016c72e0 D_5820608;
    return D_5820608;
}

inline Object016c72e0 &isMultiplyEmitterScaleNames05820638() /* derived name */
{
    static Object016c72e0 D_5820638;
    return D_5820638;
}

inline Object016c73a8 &flipNames05820668() /* derived name */
{
    static Object016c73a8 D_5820668;
    return D_5820668;
}

inline Object016c72e0 &textureFilterNames058206a8() /* derived name */
{
    static Object016c72e0 D_58206a8;
    return D_58206a8;
}

inline Object016c72e0 &waterHitCheckNames058206d8() /* derived name */
{
    static Object016c72e0 D_58206d8;
    return D_58206d8;
}

inline Object016c72e0 &waterDepthTestNames05820708() /* derived name */
{
    static Object016c72e0 D_5820708;
    return D_5820708;
}

inline Object016c72e0 &depthTesNames05820738() /* derived name */
{
    static Object016c72e0 D_5820738;
    return D_5820738;
}

inline Object016c72e0 &instanceAspectFixNames05820768() /* derived name */
{
    static Object016c72e0 D_5820768;
    return D_5820768;
}

/* derived names: the registration of the class "TricoParticleGeneratorNormal" under "ParticleGenerateObjectInformation" (0x2a8 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "renderFlag" at +0x60 (kind 0x0, flags 0x2, on the table renderFlagNames); "emitFlags" at +0x64 (kind 0x1, flags 0x2, on the table emitFlagsNames); "generateOffsetType" at +0x114 (kind 0x0, flags 0x0, on the table generateOffsetTypeNames); "generateOffset" at +0x118 (kind 0x6, flags 0x0); "generateOffsetRange" at +0x124 (kind 0x6, flags 0x0); "distributionRate" at +0x130 (kind 0x4, flags 0x0); "gravity" at +0x134 (kind 0x4, flags 0x0); "gravityRange" at +0x138 (kind 0x4, flags 0x0); "axis" at +0x13c (kind 0x6, flags 0x0); "cornAngle" at +0x148 (kind 0x4, flags 0x0); "initSpeed" at +0x14c (kind 0x4, flags 0x0); "initSpeedRange" at +0x150 (kind 0x4, flags 0x0); "accelerationLowInit" at +0x154 (kind 0x4, flags 0x0); "_alignPath" at +0x184 (kind 0x0, flags 0x1, on the table _alignPathNames); "aspectFix" at +0x188 (kind 0x0, flags 0x0, on the table aspectFixNames); "scaleRange" at +0x158 (kind 0x4, flags 0x200); "scaleVelocityRange" at +0x15c (kind 0x4, flags 0x200); "scaleOffset" at +0x170 (kind 0x5, flags 0x0); "scaleRangeVec2" at +0x160 (kind 0x5, flags 0x0); "scaleVelocity" at +0x178 (kind 0x5, flags 0x0); "scaleVelocityRangeVec2" at +0x168 (kind 0x5, flags 0x0); "isMultiplyEmitterScale" at +0x180 (kind 0x0, flags 0x0, on the table isMultiplyEmitterScaleNames); "initRotateX" at +0x18c (kind 0x4, flags 0x0); "initRotateXRange" at +0x198 (kind 0x4, flags 0x0); "initRotateVelocityX" at +0x1a4 (kind 0x4, flags 0x0); "initRotateVelocityXRange" at +0x1b0 (kind 0x4, flags 0x0); "initRotateY" at +0x190 (kind 0x4, flags 0x0); "initRotateYRange" at +0x19c (kind 0x4, flags 0x0); "initRotateVelocityY" at +0x1a8 (kind 0x4, flags 0x0); "initRotateVelocityYRange" at +0x1b4 (kind 0x4, flags 0x0); "initRotateZ" at +0x194 (kind 0x4, flags 0x0); "initRotateZRange" at +0x1a0 (kind 0x4, flags 0x0); "initRotateVelocityZ" at +0x1ac (kind 0x4, flags 0x0); "initRotateVelocityZRange" at +0x1b8 (kind 0x4, flags 0x0); "normalAngle" at +0x1bc (kind 0x4, flags 0x0); "normalAngleRange" at +0x1c0 (kind 0x4, flags 0x0); "beginColor" at +0x1c4 (kind 0x6, flags 0x0); "beginColorRange" at +0x1d0 (kind 0x6, flags 0x0); "endColor" at +0x1dc (kind 0x6, flags 0x0); "endColorRange" at +0x1e8 (kind 0x6, flags 0x0); "brightRange" at +0x1f4 (kind 0x4, flags 0x0); "alphaOffset" at +0x1f8 (kind 0x4, flags 0x0); "alphaRange" at +0x1fc (kind 0x4, flags 0x0); "fadeInOffset" at +0x200 (kind 0x4, flags 0x0); "fadeInRange" at +0x204 (kind 0x4, flags 0x0); "fadeOutOffset" at +0x208 (kind 0x4, flags 0x0); "fadeOutRange" at +0x20c (kind 0x4, flags 0x0); "flip" at +0x210 (kind 0x0, flags 0x0, on the table flipNames); "textureFilter" at +0x214 (kind 0x0, flags 0x0, on the table textureFilterNames); "waterHitCheck" at +0x218 (kind 0x0, flags 0x0, on the table waterHitCheckNames); "waterDepthTest" at +0x21c (kind 0x0, flags 0x200, on the table waterDepthTestNames); "depthTes" at +0x220 (kind 0x0, flags 0x200, on the table depthTesNames); "inWaterIntensity" at +0x224 (kind 0x4, flags 0x0); "waterHitSizeCoff" at +0x228 (kind 0x4, flags 0x0); "instanceAspectFix" at +0x22c (kind 0x0, flags 0x0, on the table instanceAspectFixNames); "instanceScaleOffset" at +0x240 (kind 0x5, flags 0x0); "instanceScaleRange" at +0x230 (kind 0x5, flags 0x0); "instanceScaleVelocity" at +0x248 (kind 0x5, flags 0x0); "instanceScaleVelocityRange" at +0x238 (kind 0x5, flags 0x0); "instanceScaleCoff" at +0x250 (kind 0x5, flags 0x200); "instanceScaleOffsetResistance" at +0x258 (kind 0x5, flags 0x200); "instanceScaleRangeXYZ" at +0x260 (kind 0x6, flags 0x200); "instanceScaleVelocityRangeXYZ" at +0x26c (kind 0x6, flags 0x200); "instanceScaleOffsetXYZ" at +0x278 (kind 0x6, flags 0x200); "instanceScaleVelocityXYZ" at +0x284 (kind 0x6, flags 0x200); "instanceScaleCoffXYZ" at +0x290 (kind 0x6, flags 0x200); "instanceScaleOffsetResistanceXYZ" at +0x29c (kind 0x6, flags 0x200); then the registry's entry (0x92312b) */
// NONMATCHING: module only: 6219/6230 (30578 bytes for 30578) in a mini of this tree (round 2082C), where the
// creator FUN_0091b770 (tree s's leaf_0091b770.cpp) is not defined: the registry call's arguments are set up
// in the order of an undefined creator (0x9230de to 0x92311f); with the creator defined the base's order is expected.
void FUN_0091bb60()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5820440) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &renderFlagTable = renderFlagNames05820450();
        if (renderFlagTable.size() == 0) {
            renderFlagTable.add(Name("Render"), 0);
            renderFlagTable.add(Name("NoRender"), 1);
        }
        field.setNamed(0x0, 0x2, &renderFlagTable, Name("renderFlag", false), 0x60, 16);
        fields.push(field);
        Object016c7020 &emitFlagsTable = emitFlagsNames05820480();
        if (emitFlagsTable.size() == 0)
            emitFlagsTable.set(Name("Infinite"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &emitFlagsTable, Name("emitFlags", false), 0x64, 16);
        fields.push(field);
        Object016c72e0 &generateOffsetTypeTable = generateOffsetTypeNames058205a8();
        if (generateOffsetTypeTable.size() == 0) {
            generateOffsetTypeTable.add(Name("Pos"), 0);
            generateOffsetTypeTable.add(Name("Circle"), 1);
        }
        field.setNamed(0x0, 0x0, &generateOffsetTypeTable, Name("generateOffsetType", false), 0x114,
                       16);
        fields.push(field);
        field.set(0x6, 0x0, Name("generateOffset", false), noTypeName(), 0x118, 16);
        fields.push(field);
        field.set(0x6, 0x0, Name("generateOffsetRange", false), noTypeName(), 0x124, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("distributionRate", false), noTypeName(), 0x130, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("gravity", false), noTypeName(), 0x134, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("gravityRange", false), noTypeName(), 0x138, 16);
        fields.push(field);
        field.set(0x6, 0x0, Name("axis", false), noTypeName(), 0x13c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("cornAngle", false), noTypeName(), 0x148, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initSpeed", false), noTypeName(), 0x14c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initSpeedRange", false), noTypeName(), 0x150, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("accelerationLowInit", false), noTypeName(), 0x154, 16);
        fields.push(field);
        Object016c72e0 &_alignPathTable = _alignPathNames058205d8();
        if (_alignPathTable.size() == 0) {
            _alignPathTable.add(Name("Disable"), 0);
            _alignPathTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x1, &_alignPathTable, Name("_alignPath", false), 0x184, 16);
        fields.push(field);
        Object016c72e0 &aspectFixTable = aspectFixNames05820608();
        if (aspectFixTable.size() == 0) {
            aspectFixTable.add(Name("Disable"), 0);
            aspectFixTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &aspectFixTable, Name("aspectFix", false), 0x188, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("scaleRange", false), noTypeName(), 0x158, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("scaleVelocityRange", false), noTypeName(), 0x15c, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("scaleOffset", false), noTypeName(), 0x170, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("scaleRangeVec2", false), noTypeName(), 0x160, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("scaleVelocity", false), noTypeName(), 0x178, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("scaleVelocityRangeVec2", false), noTypeName(), 0x168, 16);
        fields.push(field);
        Object016c72e0 &isMultiplyEmitterScaleTable = isMultiplyEmitterScaleNames05820638();
        if (isMultiplyEmitterScaleTable.size() == 0) {
            isMultiplyEmitterScaleTable.add(Name("Disable"), 0);
            isMultiplyEmitterScaleTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &isMultiplyEmitterScaleTable,
                       Name("isMultiplyEmitterScale", false), 0x180, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateX", false), noTypeName(), 0x18c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateXRange", false), noTypeName(), 0x198, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateVelocityX", false), noTypeName(), 0x1a4, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateVelocityXRange", false), noTypeName(), 0x1b0, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateY", false), noTypeName(), 0x190, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateYRange", false), noTypeName(), 0x19c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateVelocityY", false), noTypeName(), 0x1a8, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateVelocityYRange", false), noTypeName(), 0x1b4, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateZ", false), noTypeName(), 0x194, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateZRange", false), noTypeName(), 0x1a0, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateVelocityZ", false), noTypeName(), 0x1ac, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("initRotateVelocityZRange", false), noTypeName(), 0x1b8, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("normalAngle", false), noTypeName(), 0x1bc, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("normalAngleRange", false), noTypeName(), 0x1c0, 48);
        fields.push(field);
        field.set(0x6, 0x0, Name("beginColor", false), noTypeName(), 0x1c4, 16);
        fields.push(field);
        field.set(0x6, 0x0, Name("beginColorRange", false), noTypeName(), 0x1d0, 16);
        fields.push(field);
        field.set(0x6, 0x0, Name("endColor", false), noTypeName(), 0x1dc, 16);
        fields.push(field);
        field.set(0x6, 0x0, Name("endColorRange", false), noTypeName(), 0x1e8, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("brightRange", false), noTypeName(), 0x1f4, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("alphaOffset", false), noTypeName(), 0x1f8, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("alphaRange", false), noTypeName(), 0x1fc, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeInOffset", false), noTypeName(), 0x200, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeInRange", false), noTypeName(), 0x204, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeOutOffset", false), noTypeName(), 0x208, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeOutRange", false), noTypeName(), 0x20c, 16);
        fields.push(field);
        Object016c73a8 &flipTable = flipNames05820668();
        if (flipTable.size() == 0) {
            flipTable.add(Name("Off"), 0);
            flipTable.add(Name("U"), 1);
            flipTable.add(Name("V"), 2);
            flipTable.add(Name("UV"), 3);
        }
        field.setNamed(0x0, 0x0, &flipTable, Name("flip", false), 0x210, 48);
        fields.push(field);
        Object016c72e0 &textureFilterTable = textureFilterNames058206a8();
        if (textureFilterTable.size() == 0) {
            textureFilterTable.add(Name("Linear"), 0);
            textureFilterTable.add(Name("Point"), 1);
        }
        field.setNamed(0x0, 0x0, &textureFilterTable, Name("textureFilter", false), 0x214, 48);
        fields.push(field);
        Object016c72e0 &waterHitCheckTable = waterHitCheckNames058206d8();
        if (waterHitCheckTable.size() == 0) {
            waterHitCheckTable.add(Name("Disable"), 0);
            waterHitCheckTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &waterHitCheckTable, Name("waterHitCheck", false), 0x218, 16);
        fields.push(field);
        Object016c72e0 &waterDepthTestTable = waterDepthTestNames05820708();
        if (waterDepthTestTable.size() == 0) {
            waterDepthTestTable.add(Name("Disable"), 0);
            waterDepthTestTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x200, &waterDepthTestTable, Name("waterDepthTest", false), 0x21c, 16);
        fields.push(field);
        Object016c72e0 &depthTesTable = depthTesNames05820738();
        if (depthTesTable.size() == 0) {
            depthTesTable.add(Name("Disable"), 0);
            depthTesTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x200, &depthTesTable, Name("depthTes", false), 0x220, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("inWaterIntensity", false), noTypeName(), 0x224, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterHitSizeCoff", false), noTypeName(), 0x228, 16);
        fields.push(field);
        Object016c72e0 &instanceAspectFixTable = instanceAspectFixNames05820768();
        if (instanceAspectFixTable.size() == 0) {
            instanceAspectFixTable.add(Name("Disable"), 0);
            instanceAspectFixTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &instanceAspectFixTable, Name("instanceAspectFix", false), 0x22c,
                       16);
        fields.push(field);
        field.set(0x5, 0x0, Name("instanceScaleOffset", false), noTypeName(), 0x240, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("instanceScaleRange", false), noTypeName(), 0x230, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("instanceScaleVelocity", false), noTypeName(), 0x248, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("instanceScaleVelocityRange", false), noTypeName(), 0x238, 16);
        fields.push(field);
        field.set(0x5, 0x200, Name("instanceScaleCoff", false), noTypeName(), 0x250, 16);
        fields.push(field);
        field.set(0x5, 0x200, Name("instanceScaleOffsetResistance", false), noTypeName(), 0x258,
                  16);
        fields.push(field);
        field.set(0x6, 0x200, Name("instanceScaleRangeXYZ", false), noTypeName(), 0x260, 16);
        fields.push(field);
        field.set(0x6, 0x200, Name("instanceScaleVelocityRangeXYZ", false), noTypeName(), 0x26c,
                  16);
        fields.push(field);
        field.set(0x6, 0x200, Name("instanceScaleOffsetXYZ", false), noTypeName(), 0x278, 16);
        fields.push(field);
        field.set(0x6, 0x200, Name("instanceScaleVelocityXYZ", false), noTypeName(), 0x284, 16);
        fields.push(field);
        field.set(0x6, 0x200, Name("instanceScaleCoffXYZ", false), noTypeName(), 0x290, 16);
        fields.push(field);
        field.set(0x6, 0x200, Name("instanceScaleOffsetResistanceXYZ", false), noTypeName(), 0x29c,
                  16);
        fields.push(field);
        fields.lock.unlock();
        D_5820440 = FUN_00cbb0e0(D_5945a38, tricoParticleGeneratorNormalName(),
                                 particleGenerateObjectInformationName().index, 0x2a8, &fields,
                                 0x100, FUN_0091b770, FUN_0091bb50, &D_17ac6b0, 0);
    }
    D_16dc090 = saved;
}
