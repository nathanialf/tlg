/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00b386f0.cpp, leaf_00b389b0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b386f0(void *, const Name &name);
void FUN_00b389b0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ParticleGenerateObjectInformation */
extern Type00503fb0 *D_5832ff8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581dea0 (guard 0x581de98), 0x58207a8 (guard 0x58207a0), 0x58218f8 (guard 0x58218f0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &tricoParticleParameterSetName() /* derived name */
{
    static Name D_581dea0("TricoParticleParameterSet", false);
    return D_581dea0;
}

inline const Name &particleGenerateObjectInformationName() /* derived name */
{
    static Name D_58207a8("ParticleGenerateObjectInformation", false);
    return D_58207a8;
}

inline const Name &tricoGenerateObjectFactoryName() /* derived name */
{
    static Name D_58218f8("TricoGenerateObjectFactory", false);
    return D_58218f8;
}

/* derived names: the named values of "alignPath", "childDir", "childCondition_Col", "childCondition_Interval", "childCondition_Life", "childSize", "lineAxis", "lineAlignPath", "lineEqualSpace": guarded static tables (0x5833008, guard 0x5833000, vtable 0x16c72e0; 0x5833038, guard 0x5833030, vtable 0x16c72e0; 0x5833068, guard 0x5833060, vtable 0x16c72e0; 0x5833098, guard 0x5833090, vtable 0x16c72e0; 0x58330c8, guard 0x58330c0, vtable 0x16c72e0; 0x58330f8, guard 0x58330f0, vtable 0x16c74e0; 0x5833140, guard 0x5833138, vtable 0x16c73f0; 0x5833178, guard 0x5833170, vtable 0x16c72e0; 0x58331a8, guard 0x58331a0, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &alignPathNames05833008() /* derived name */
{
    static Object016c72e0 D_5833008;
    return D_5833008;
}

inline Object016c72e0 &childDirNames05833038() /* derived name */
{
    static Object016c72e0 D_5833038;
    return D_5833038;
}

inline Object016c72e0 &childCondition_ColNames05833068() /* derived name */
{
    static Object016c72e0 D_5833068;
    return D_5833068;
}

inline Object016c72e0 &childCondition_IntervalNames05833098() /* derived name */
{
    static Object016c72e0 D_5833098;
    return D_5833098;
}

inline Object016c72e0 &childCondition_LifeNames058330c8() /* derived name */
{
    static Object016c72e0 D_58330c8;
    return D_58330c8;
}

inline Object016c74e0 &childSizeNames058330f8() /* derived name */
{
    static Object016c74e0 D_58330f8;
    return D_58330f8;
}

inline Object016c73f0 &lineAxisNames05833140() /* derived name */
{
    static Object016c73f0 D_5833140;
    return D_5833140;
}

inline Object016c72e0 &lineAlignPathNames05833178() /* derived name */
{
    static Object016c72e0 D_5833178;
    return D_5833178;
}

inline Object016c72e0 &lineEqualSpaceNames058331a8() /* derived name */
{
    static Object016c72e0 D_58331a8;
    return D_58331a8;
}

/* derived names: the registration of the class "ParticleGenerateObjectInformation" under "TricoGenerateObjectFactory" (0x118 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "rate" at +0x70 (kind 0x4, flags 0x0); "rateRange" at +0x74 (kind 0x4, flags 0x0); "probability" at +0x78 (kind 0x4, flags 0x0); "emitFadeout" at +0x80 (kind 0x4, flags 0x0); "emitFadeCoff" at +0x84 (kind 0x4, flags 0x0); "waitTime" at +0x110 (kind 0x4, flags 0x0); "duration" at +0x7c (kind 0x4, flags 0x0); "life" at +0x90 (kind 0x5, flags 0x0); "wholeScale" at +0x88 (kind 0x4, flags 0x200); "decayApply" at +0x98 (kind 0x4, flags 0x0); "alignPath" at +0x8c (kind 0x0, flags 0x0, on the table alignPathNames); "interpolateDensity" at +0x9c (kind 0x4, flags 0x0); "interpolateLengthCoeff" at +0xa0 (kind 0x4, flags 0x0); "interpolateGenerateMaxNum" at +0xa4 (kind 0x4, flags 0x0); "childDir" at +0xc0 (kind 0x0, flags 0x0, on the table childDirNames); "childCondition_Col" at +0xc4 (kind 0x0, flags 0x0, on the table childCondition_ColNames); "childCondition_Interval" at +0xc8 (kind 0x0, flags 0x0, on the table childCondition_IntervalNames); "childCondition_Life" at +0xcc (kind 0x0, flags 0x0, on the table childCondition_LifeNames); "childIntervalValue" at +0xd0 (kind 0x4, flags 0x0); "childLifeThreshold" at +0xd4 (kind 0x4, flags 0x0); "childSize" at +0xd8 (kind 0x0, flags 0x0, on the table childSizeNames); "childParticle" at +0xe0 (kind 0xc, flags 0x14); "childParticleWater" at +0xe8 (kind 0xc, flags 0x14); "lineLength" at +0xa8 (kind 0x1, flags 0x0); "lineAxis" at +0xac (kind 0x0, flags 0x200, on the table lineAxisNames); "lineAttractiveCoff" at +0xb0 (kind 0x4, flags 0x0); "lineAttractiveAdd" at +0xb4 (kind 0x4, flags 0x0); "lineAlignPath" at +0xb8 (kind 0x0, flags 0x200, on the table lineAlignPathNames); "lineEqualSpace" at +0xbc (kind 0x0, flags 0x0, on the table lineEqualSpaceNames); "rippleAttenRadius" at +0xf0 (kind 0x4, flags 0x200); "rippleAttenRadiusMin" at +0xf4 (kind 0x4, flags 0x200); "rippleAttenMultiplier" at +0xf8 (kind 0x4, flags 0x200); "rippleSpotPhi" at +0xfc (kind 0x4, flags 0x200); "rippleSpotPhiFalloff" at +0x100 (kind 0x4, flags 0x200); "rippleProjMinZ" at +0x104 (kind 0x4, flags 0x0); "rippleProjMaxZ" at +0x108 (kind 0x4, flags 0x0); "rippleOffestY" at +0x10c (kind 0x4, flags 0x0); then the registry's entry (0xb3d0ca) */
void FUN_00b389c0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832ff8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("rate", false), noTypeName(), 0x70, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rateRange", false), noTypeName(), 0x74, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("probability", false), noTypeName(), 0x78, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("emitFadeout", false), noTypeName(), 0x80, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("emitFadeCoff", false), noTypeName(), 0x84, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("waitTime", false), noTypeName(), 0x110, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("duration", false), noTypeName(), 0x7c, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("life", false), noTypeName(), 0x90, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("wholeScale", false), noTypeName(), 0x88, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("decayApply", false), noTypeName(), 0x98, 16);
        fields.push(field);
        Object016c72e0 &alignPathTable = alignPathNames05833008();
        if (alignPathTable.size() == 0) {
            alignPathTable.add(Name("Disable"), 0);
            alignPathTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &alignPathTable, Name("alignPath", false), 0x8c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpolateDensity", false), noTypeName(), 0x9c, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpolateLengthCoeff", false), noTypeName(), 0xa0, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpolateGenerateMaxNum", false), noTypeName(), 0xa4, 16);
        fields.push(field);
        Object016c72e0 &childDirTable = childDirNames05833038();
        if (childDirTable.size() == 0) {
            childDirTable.add(Name("Parent"), 0);
            childDirTable.add(Name("This"), 1);
        }
        field.setNamed(0x0, 0x0, &childDirTable, Name("childDir", false), 0xc0, 16);
        fields.push(field);
        Object016c72e0 &childCondition_ColTable = childCondition_ColNames05833068();
        if (childCondition_ColTable.size() == 0) {
            childCondition_ColTable.add(Name("Disable"), 0);
            childCondition_ColTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &childCondition_ColTable, Name("childCondition_Col", false), 0xc4,
                       16);
        fields.push(field);
        Object016c72e0 &childCondition_IntervalTable = childCondition_IntervalNames05833098();
        if (childCondition_IntervalTable.size() == 0) {
            childCondition_IntervalTable.add(Name("Disable"), 0);
            childCondition_IntervalTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &childCondition_IntervalTable,
                       Name("childCondition_Interval", false), 0xc8, 16);
        fields.push(field);
        Object016c72e0 &childCondition_LifeTable = childCondition_LifeNames058330c8();
        if (childCondition_LifeTable.size() == 0) {
            childCondition_LifeTable.add(Name("Disable"), 0);
            childCondition_LifeTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &childCondition_LifeTable, Name("childCondition_Life", false),
                       0xcc, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("childIntervalValue", false), noTypeName(), 0xd0, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("childLifeThreshold", false), noTypeName(), 0xd4, 16);
        fields.push(field);
        Object016c74e0 &childSizeTable = childSizeNames058330f8();
        if (childSizeTable.size() == 0) {
            childSizeTable.add(Name("Undef"), 0);
            childSizeTable.add(Name("S"), 1);
            childSizeTable.add(Name("L"), 2);
            childSizeTable.add(Name("LL"), 3);
            childSizeTable.add(Name("X"), 4);
        }
        field.setNamed(0x0, 0x0, &childSizeTable, Name("childSize", false), 0xd8, 16);
        fields.push(field);
        field.set(0xc, 0x14, Name("childParticle", false), tricoParticleParameterSetName(), 0xe0,
                  16);
        fields.push(field);
        field.set(0xc, 0x14, Name("childParticleWater", false), tricoParticleParameterSetName(),
                  0xe8, 16);
        fields.push(field);
        field.set(0x1, 0x0, Name("lineLength", false), noTypeName(), 0xa8, 16);
        fields.push(field);
        Object016c73f0 &lineAxisTable = lineAxisNames05833140();
        if (lineAxisTable.size() == 0) {
            lineAxisTable.add(Name("Axis_X"), 0);
            lineAxisTable.add(Name("Axis_Y"), 1);
            lineAxisTable.add(Name("Axis_Z"), 2);
        }
        field.setNamed(0x0, 0x200, &lineAxisTable, Name("lineAxis", false), 0xac, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("lineAttractiveCoff", false), noTypeName(), 0xb0, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("lineAttractiveAdd", false), noTypeName(), 0xb4, 16);
        fields.push(field);
        Object016c72e0 &lineAlignPathTable = lineAlignPathNames05833178();
        if (lineAlignPathTable.size() == 0) {
            lineAlignPathTable.add(Name("Disable"), 0);
            lineAlignPathTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x200, &lineAlignPathTable, Name("lineAlignPath", false), 0xb8, 16);
        fields.push(field);
        Object016c72e0 &lineEqualSpaceTable = lineEqualSpaceNames058331a8();
        if (lineEqualSpaceTable.size() == 0) {
            lineEqualSpaceTable.add(Name("Disable"), 0);
            lineEqualSpaceTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &lineEqualSpaceTable, Name("lineEqualSpace", false), 0xbc, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("rippleAttenRadius", false), noTypeName(), 0xf0, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("rippleAttenRadiusMin", false), noTypeName(), 0xf4, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("rippleAttenMultiplier", false), noTypeName(), 0xf8, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("rippleSpotPhi", false), noTypeName(), 0xfc, 16);
        fields.push(field);
        field.set(0x4, 0x200, Name("rippleSpotPhiFalloff", false), noTypeName(), 0x100, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rippleProjMinZ", false), noTypeName(), 0x104, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rippleProjMaxZ", false), noTypeName(), 0x108, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rippleOffestY", false), noTypeName(), 0x10c, 16);
        fields.push(field);
        fields.lock.unlock();
        D_5832ff8 = FUN_00cbb0e0(D_5945a38, particleGenerateObjectInformationName(),
                                 tricoGenerateObjectFactoryName().index, 0x118, &fields, 0x100,
                                 FUN_00b386f0, FUN_00b389b0, 0, 0);
    }
    D_16dc090 = saved;
}
