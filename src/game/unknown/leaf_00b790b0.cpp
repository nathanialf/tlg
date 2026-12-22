/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb0c0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00b78e50.cpp, leaf_00b790a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b78e50(void *, const Name &name);
void FUN_00b790a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of FloatBodyExt */
extern Type00503fb0 *D_5835a20;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5835c20 (guard 0x5835c18), 0x581cfc0 (guard 0x581cfb8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &floatBodyExtName() /* derived name */
{
    static Name D_5835c20("FloatBodyExt", false);
    return D_5835c20;
}

inline const Name &waterSamplerName() /* derived name */
{
    static Name D_581cfc0("WaterSampler", false);
    return D_581cfc0;
}

/* derived names: the named values of "floatBodyFlag", "stabilizeMode", "stabilizeTwistAxis", "alignMode": guarded static tables (0x5835a30, guard 0x5835a28, vtable 0x16c7020; 0x5835b58, guard 0x5835b50, vtable 0x16cb0c0; 0x5835bb0, guard 0x5835ba8, vtable 0x16c73f0; 0x5835be8, guard 0x5835be0, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &floatBodyFlagNames05835a30() /* derived name */
{
    static Object016c7020 D_5835a30;
    return D_5835a30;
}

inline Object016cb0c0 &stabilizeModeNames05835b58() /* derived name */
{
    static Object016cb0c0 D_5835b58;
    return D_5835b58;
}

inline Object016c73f0 &stabilizeTwistAxisNames05835bb0() /* derived name */
{
    static Object016c73f0 D_5835bb0;
    return D_5835bb0;
}

inline Object016c73f0 &alignModeNames05835be8() /* derived name */
{
    static Object016c73f0 D_5835be8;
    return D_5835be8;
}

/* derived names: the registration of the class "FloatBodyExt" under "WaterSampler" (0x220 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "floatBodyFlag" at +0x120 (kind 0x1, flags 0x0, on the table floatBodyFlagNames); "size" at +0x124 (kind 0x4, flags 0x0); "terminalVelocityY" at +0x128 (kind 0x4, flags 0x0); "terminalTimeY" at +0x12c (kind 0x4, flags 0x0); "terminalTimeXZ" at +0x130 (kind 0x4, flags 0x0); "waterLineYOffset" at +0x134 (kind 0x4, flags 0x0); "wetAngularDampingFactor" at +0x138 (kind 0x4, flags 0x0); "xzVelocityDragThreshold" at +0x13c (kind 0x4, flags 0x0); "submergeRatio" at +0x140 (kind 0x4, flags 0x3); "wetAngularDamping" at +0x144 (kind 0x4, flags 0x3); "wetGravityFactor" at +0x148 (kind 0x4, flags 0x3); "stabilizeMode" at +0x14c (kind 0x0, flags 0x0, on the table stabilizeModeNames); "stabilizeAxisLocal" at +0x150 (kind 0x7, flags 0x0); "stabilizeAxisLocalNormalized" at +0x160 (kind 0x7, flags 0x3); "stabilizeTwistAxis" at +0x170 (kind 0x0, flags 0x0, on the table stabilizeTwistAxisNames); "stabilizeAxisOffsetRange" at +0x174 (kind 0x5, flags 0x0); "stabilizeAngleRange" at +0x17c (kind 0x5, flags 0x0); "stabilizeForceRange" at +0x184 (kind 0x5, flags 0x0); "alignMode" at +0x18c (kind 0x0, flags 0x0, on the table alignModeNames); "alignAxisLocal" at +0x190 (kind 0x7, flags 0x0); "alignAngleRange" at +0x1b0 (kind 0x5, flags 0x0); "alignForceRange" at +0x1b8 (kind 0x5, flags 0x0); "waveFactor" at +0x1c0 (kind 0x4, flags 0x0); "waveRippleEffectFactor" at +0x1c4 (kind 0x4, flags 0x0); "particleThreshold" at +0x1c8 (kind 0x6, flags 0x0); "particle0" at +0x1d4 (kind 0xa, flags 0x0); "particle1" at +0x1d8 (kind 0xa, flags 0x0); "surfaceForceFactorXZ" at +0x1dc (kind 0x4, flags 0x0); then the registry's entry (0xb7c8fa) */
void FUN_00b790b0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835a20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &floatBodyFlagTable = floatBodyFlagNames05835a30();
        if (floatBodyFlagTable.size() == 0) {
            floatBodyFlagTable.set(Name("Disable"), 0, 0, 0);
            floatBodyFlagTable.set(Name("NoVelocityControl"), 1, 0, 0);
            floatBodyFlagTable.set(Name("NoWave"), 2, 0, 0);
            floatBodyFlagTable.set(Name("DampingControl"), 3, 0, 0);
            floatBodyFlagTable.set(Name("SurfaceForce"), 4, 0, 0);
            floatBodyFlagTable.set(Name("SplashEffect"), 5, 0, 0);
            floatBodyFlagTable.set(Name("SplashParticle"), 6, 0, 0);
            floatBodyFlagTable.set(Name("DontRestoreIfDry"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &floatBodyFlagTable, Name("floatBodyFlag", false), 0x120);
        fields.push(field);
        field.set(0x4, 0x0, Name("size", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x4, 0x0, Name("terminalVelocityY", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x4, 0x0, Name("terminalTimeY", false), noTypeName(), 0x12c);
        fields.push(field);
        field.set(0x4, 0x0, Name("terminalTimeXZ", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterLineYOffset", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x4, 0x0, Name("wetAngularDampingFactor", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x4, 0x0, Name("xzVelocityDragThreshold", false), noTypeName(), 0x13c);
        fields.push(field);
        field.set(0x4, 0x3, Name("submergeRatio", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x4, 0x3, Name("wetAngularDamping", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x4, 0x3, Name("wetGravityFactor", false), noTypeName(), 0x148);
        fields.push(field);
        Object016cb0c0 &stabilizeModeTable = stabilizeModeNames05835b58();
        if (stabilizeModeTable.size() == 0) {
            stabilizeModeTable.add(Name("Disable"), 0);
            stabilizeModeTable.add(Name("SingleCone"), 1);
            stabilizeModeTable.add(Name("DoubleCone"), 2);
            stabilizeModeTable.add(Name("MirrorConeX"), 3);
            stabilizeModeTable.add(Name("MirrorConeY"), 4);
            stabilizeModeTable.add(Name("MirrorConeZ"), 5);
            stabilizeModeTable.add(Name("Planar"), 6);
        }
        field.setNamed(0x0, 0x0, &stabilizeModeTable, Name("stabilizeMode", false), 0x14c);
        fields.push(field);
        field.set(0x7, 0x0, Name("stabilizeAxisLocal", false), noTypeName(), 0x150, 1);
        fields.push(field);
        field.set(0x7, 0x3, Name("stabilizeAxisLocalNormalized", false), noTypeName(), 0x160);
        fields.push(field);
        Object016c73f0 &stabilizeTwistAxisTable = stabilizeTwistAxisNames05835bb0();
        if (stabilizeTwistAxisTable.size() == 0) {
            stabilizeTwistAxisTable.add(Name("X"), 0);
            stabilizeTwistAxisTable.add(Name("Y"), 1);
            stabilizeTwistAxisTable.add(Name("Z"), 2);
        }
        field.setNamed(0x0, 0x0, &stabilizeTwistAxisTable, Name("stabilizeTwistAxis", false), 0x170,
                       1);
        fields.push(field);
        field.set(0x5, 0x0, Name("stabilizeAxisOffsetRange", false), noTypeName(), 0x174, 1);
        fields.push(field);
        field.set(0x5, 0x0, Name("stabilizeAngleRange", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x5, 0x0, Name("stabilizeForceRange", false), noTypeName(), 0x184);
        fields.push(field);
        Object016c73f0 &alignModeTable = alignModeNames05835be8();
        if (alignModeTable.size() == 0) {
            alignModeTable.add(Name("Free"), 0);
            alignModeTable.add(Name("OneWay"), 1);
            alignModeTable.add(Name("TwoWay"), 2);
        }
        field.setNamed(0x0, 0x0, &alignModeTable, Name("alignMode", false), 0x18c);
        fields.push(field);
        field.set(0x7, 0x0, Name("alignAxisLocal", false), noTypeName(), 0x190, 1);
        fields.push(field);
        field.set(0x5, 0x0, Name("alignAngleRange", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x5, 0x0, Name("alignForceRange", false), noTypeName(), 0x1b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("waveFactor", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("waveRippleEffectFactor", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x6, 0x0, Name("particleThreshold", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0xa, 0x0, Name("particle0", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0xa, 0x0, Name("particle1", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("surfaceForceFactorXZ", false), noTypeName(), 0x1dc);
        fields.push(field);
        fields.lock.unlock();
        D_5835a20 = FUN_00cbb0e0(D_5945a38, floatBodyExtName(), waterSamplerName().index, 0x220,
                                 &fields, 0x100, FUN_00b78e50, FUN_00b790a0, 0, 0);
    }
    D_16dc090 = saved;
}
