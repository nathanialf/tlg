/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00d15640.cpp, leaf_00d157d0.cpp, leaf_00d10e60.cpp, leaf_00d11030.cpp, leaf_00d11040.cpp, leaf_00d11220.cpp, leaf_00d11e80.cpp, leaf_00d121a0.cpp, leaf_00d1dfa0.cpp, leaf_00d1e220.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d15640(void *, const Name &name);
void FUN_00d157d0(Object00cb65f0 *object);
Object016b9108 *FUN_00d10e60(void *, const Name &name);
void FUN_00d11030(Object00cb65f0 *object);
Object016b9108 *FUN_00d11040(void *, const Name &name);
void FUN_00d11220(Object00cb65f0 *object);
Object016b9108 *FUN_00d11e80(void *, const Name &name);
void FUN_00d121a0(Object00cb65f0 *object);
Object016b9108 *FUN_00d1dfa0(void *, const Name &name);
void FUN_00d1e220(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;
extern Object016c7020 D_5946310;
/* the flags table's pointer, stored by FUN_00e10cd0 (&D_59473d8, 0xe4a392) and read
 * here (0xd1bd37) */
extern Object016c7020 *D_59473b8;

/* the registered types of RagdollExt, RdNodePropertyWriter, RagdollController, RagdollDriver, RagdollPenetrationSolver */
extern Type00503fb0 *D_5947f08; /* derived name */
extern Type00503fb0 *D_5947508; /* derived name */
extern Type00503fb0 *D_5947510; /* derived name */
extern Type00503fb0 *D_5947a50; /* derived name */
extern Type00503fb0 *D_5947f10; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5818bd0 (guard 0x5818bc8), 0x57ca3b8 (guard 0x57ca3b0), 0x5947770 (guard 0x5947768), 0x5947a48 (guard 0x5947a40), 0x5947f00 (guard 0x5947ef8), 0x5948170 (guard 0x5948168)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ragdollExtName() /* derived name */
{
    static Name D_5818bd0("RagdollExt", false);
    return D_5818bd0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &rdNodePropertyWriterName() /* derived name */
{
    static Name D_5947770("RdNodePropertyWriter", false);
    return D_5947770;
}

inline const Name &ragdollControllerName() /* derived name */
{
    static Name D_5947a48("RagdollController", false);
    return D_5947a48;
}

inline const Name &ragdollDriverName() /* derived name */
{
    static Name D_5947f00("RagdollDriver", false);
    return D_5947f00;
}

inline const Name &ragdollPenetrationSolverName() /* derived name */
{
    static Name D_5948170("RagdollPenetrationSolver", false);
    return D_5948170;
}

/* derived names: the named values of "flags", "rB_ValidPropsFlags", "debugFlags", "debugPropsFlags", "motionControlType", "motionType", "flags", "debugFlags", "debugPropsFlags", "debugPrimFlags", "debugFlags", "debugPrimFlags": guarded static tables (0x5947520, guard 0x5947518, vtable 0x16c7020; 0x5947648, guard 0x5947640, vtable 0x16c7020; 0x5947780, guard 0x5947778, vtable 0x16c7020; 0x59478a8, guard 0x59478a0, vtable 0x16c7020; 0x59479d0, guard 0x59479c8, vtable 0x16c73f0; 0x5947a08, guard 0x5947a00, vtable 0x16c73a8; 0x5947a60, guard 0x5947a58, vtable 0x16c7020; 0x5947b88, guard 0x5947b80, vtable 0x16c7020; 0x5947cb0, guard 0x5947ca8, vtable 0x16c7020; 0x5947dd8, guard 0x5947dd0, vtable 0x16c7020; 0x5947f20, guard 0x5947f18, vtable 0x16c7020; 0x5948048, guard 0x5948040, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05947520() /* derived name */
{
    static Object016c7020 D_5947520;
    return D_5947520;
}

inline Object016c7020 &rB_ValidPropsFlagsNames05947648() /* derived name */
{
    static Object016c7020 D_5947648;
    return D_5947648;
}

inline Object016c7020 &debugFlagsNames05947780() /* derived name */
{
    static Object016c7020 D_5947780;
    return D_5947780;
}

inline Object016c7020 &debugPropsFlagsNames059478a8() /* derived name */
{
    static Object016c7020 D_59478a8;
    return D_59478a8;
}

inline Object016c73f0 &motionControlTypeNames059479d0() /* derived name */
{
    static Object016c73f0 D_59479d0;
    return D_59479d0;
}

inline Object016c73a8 &motionTypeNames05947a08() /* derived name */
{
    static Object016c73a8 D_5947a08;
    return D_5947a08;
}

inline Object016c7020 &flagsNames05947a60() /* derived name */
{
    static Object016c7020 D_5947a60;
    return D_5947a60;
}

inline Object016c7020 &debugFlagsNames05947b88() /* derived name */
{
    static Object016c7020 D_5947b88;
    return D_5947b88;
}

inline Object016c7020 &debugPropsFlagsNames05947cb0() /* derived name */
{
    static Object016c7020 D_5947cb0;
    return D_5947cb0;
}

inline Object016c7020 &debugPrimFlagsNames05947dd8() /* derived name */
{
    static Object016c7020 D_5947dd8;
    return D_5947dd8;
}

inline Object016c7020 &debugFlagsNames05947f20() /* derived name */
{
    static Object016c7020 D_5947f20;
    return D_5947f20;
}

inline Object016c7020 &debugPrimFlagsNames05948048() /* derived name */
{
    static Object016c7020 D_5948048;
    return D_5948048;
}

/* derived names: the registration of the class "RagdollExt" under "EntityExt" (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "active" at +0x38 (kind 0x0, flags 0x0); "priority" at +0x40 (kind 0x1, flags 0x0); then the registry's entry (0xd15ee7) */
inline void registerRagdollExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5947f08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("active", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x1, 0x0, Name("priority", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5947f08 = FUN_00cbb0e0(D_5945a38, ragdollExtName(), entityExtName().index, 0x48, &fields,
                                 0x100, FUN_00d15640, FUN_00d157d0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RdNodePropertyWriter" under "Object", the first of the names at 0x5949950 (0xb0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "boneName" at +0x28 (kind 0xa, flags 0x3); "flags" at +0x24 (kind 0x1, flags 0x0, on the table flagsNames); "RB_ValidPropsFlags" at +0x30 (kind 0x1, flags 0x0, on the table rB_ValidPropsFlagsNames); "RBProps_SelfFilter" at +0x34 (kind 0x1, flags 0x0, on the table rBProps_SelfFilterNames); "RBProps_TargetFilter" at +0x38 (kind 0x1, flags 0x0, on the table rBProps_SelfFilterNames); "RBProps_NonContactGroup" at +0x3c (kind 0x1, flags 0x0, on the table rBProps_NonContactGroupNames); "RBProps_Mass" at +0x40 (kind 0x4, flags 0x0); "RBProps_LinearDamping" at +0x44 (kind 0x4, flags 0x0); "RBProps_AngularDamping" at +0x48 (kind 0x4, flags 0x0); "RBProps_MaxLinearVelocity" at +0x4c (kind 0x4, flags 0x0); "RBProps_MaxAngularVelocity" at +0x50 (kind 0x4, flags 0x0); "RBProps_InverseInertia" at +0x60 (kind 0x7, flags 0x0); "RBProps_InverseInertiaRatio" at +0x70 (kind 0x7, flags 0x0); "RBProps_Restitution" at +0x80 (kind 0x4, flags 0x0); "RBProps_Friction" at +0x84 (kind 0x4, flags 0x0); "RBProps_GravityFactor" at +0x88 (kind 0x4, flags 0x0); "RBProps_ShapeTranslation" at +0x90 (kind 0x7, flags 0x0); "RBProps_ShapeRotation" at +0xa0 (kind 0x7, flags 0x20); then the registry's entry (0xd184d2) */
inline void registerRdNodePropertyWriter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5947508) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x3, Name("boneName", false), noTypeName(), 0x28);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05947520();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Enable"), 0, 0, 0);
        Object016c7020 &rB_ValidPropsFlagsTable = rB_ValidPropsFlagsNames05947648();
        if (rB_ValidPropsFlagsTable.size() == 0) {
            rB_ValidPropsFlagsTable.set(Name("SelfFilter"), 0, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("TargetFilter"), 1, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("NonContactGroup"), 2, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("Mass"), 3, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("LinearDamping"), 4, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("AngularDamping"), 5, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("MaxLinearVelocity"), 6, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("MaxAngularVelocity"), 7, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("InverseInertia"), 8, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("InverseInertiaRatio"), 9, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("Restitution"), 10, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("Friction"), 11, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("GravityFactor"), 12, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("ShapeTranslation"), 13, 0, 0);
            rB_ValidPropsFlagsTable.set(Name("ShapeRotation"), 14, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        field.setNamed(0x1, 0x0, &rB_ValidPropsFlagsTable, Name("RB_ValidPropsFlags", false), 0x30);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("RBProps_SelfFilter", false), 0x34);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("RBProps_TargetFilter", false), 0x38);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5946310, Name("RBProps_NonContactGroup", false), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_Mass", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_LinearDamping", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_AngularDamping", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_MaxLinearVelocity", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_MaxAngularVelocity", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("RBProps_InverseInertia", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x7, 0x0, Name("RBProps_InverseInertiaRatio", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_Restitution", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_Friction", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("RBProps_GravityFactor", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x7, 0x0, Name("RBProps_ShapeTranslation", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x20, Name("RBProps_ShapeRotation", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_5947508 = FUN_00cbb0e0(D_5945a38, rdNodePropertyWriterName(), D_5949950[0].index, 0xb0,
                                 &fields, 0x100, FUN_00d10e60, FUN_00d11030, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RagdollController" under "RagdollExt" (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "kinematicTargetFilter" at +0x48 (kind 0x1, flags 0x2, on the table rBProps_SelfFilterNames); "motionControlType" at +0x4c (kind 0x0, flags 0x2, on the table motionControlTypeNames); "debugFlags" at +0x50 (kind 0x1, flags 0x2, on the table debugFlagsNames); "debugPropsFlags" at +0x54 (kind 0x1, flags 0x2, on the table debugPropsFlagsNames); "debugMotionControlType" at +0x58 (kind 0x0, flags 0x2, on the table motionControlTypeNames); "motionType" at +0x5c (kind 0x0, flags 0x2, on the table motionTypeNames); "rdNodePropertyWriters" at +0x60 (kind 0xc, flags 0x10002); "ragdollPropertyWriter" at +0x78 (kind 0xc, flags 0x2); "debugPropertyWriter" at +0x80 (kind 0xc, flags 0x2); then the registry's entry (0xd19c44) */
inline void registerRagdollController()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5947510) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &debugFlagsTable = debugFlagsNames05947780();
        if (debugFlagsTable.size() == 0) {
            debugFlagsTable.set(Name("EnableBodyQuality"), 0, 0, 0);
            debugFlagsTable.set(Name("EnableDebugMotionControlType"), 1, 0, 0);
        }
        Object016c7020 &debugPropsFlagsTable = debugPropsFlagsNames059478a8();
        if (debugPropsFlagsTable.size() == 0)
            debugPropsFlagsTable.set(Name("MotionType"), 0, 0, 0);
        Object016c73f0 &motionControlTypeTable = motionControlTypeNames059479d0();
        if (motionControlTypeTable.size() == 0) {
            motionControlTypeTable.add(Name("Automatic"), 0);
            motionControlTypeTable.add(Name("Kinematic"), 1);
            motionControlTypeTable.add(Name("Ragdoll"), 2);
        }
        Object016c73a8 &motionTypeTable = motionTypeNames05947a08();
        if (motionTypeTable.size() == 0) {
            motionTypeTable.add(Name("Static"), 0);
            motionTypeTable.add(Name("Dynamic"), 1);
            motionTypeTable.add(Name("Kinematic"), 2);
            motionTypeTable.add(Name("Ragdoll"), 3);
        }
        field.setNamed(0x1, 0x2, &D_59460d0, Name("kinematicTargetFilter", false), 0x48);
        fields.push(field);
        field.setNamed(0x0, 0x2, &motionControlTypeTable, Name("motionControlType", false), 0x4c);
        fields.push(field);
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x50);
        fields.push(field);
        field.setNamed(0x1, 0x2, &debugPropsFlagsTable, Name("debugPropsFlags", false), 0x54);
        fields.push(field);
        field.setNamed(0x0, 0x2, &motionControlTypeTable, Name("debugMotionControlType", false),
                       0x58);
        fields.push(field);
        field.setNamed(0x0, 0x2, &motionTypeTable, Name("motionType", false), 0x5c);
        fields.push(field);
        field.set(0xc, 0x10002, Name("rdNodePropertyWriters", false), rdNodePropertyWriterName(),
                  0x60);
        fields.push(field);
        field.set(0xc, 0x2, Name("ragdollPropertyWriter", false), rdNodePropertyWriterName(), 0x78);
        fields.push(field);
        field.set(0xc, 0x2, Name("debugPropertyWriter", false), rdNodePropertyWriterName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_5947510 = FUN_00cbb0e0(D_5945a38, ragdollControllerName(), ragdollExtName().index, 0x88,
                                 &fields, 0x100, FUN_00d11040, FUN_00d11220, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RagdollDriver" under "RagdollExt" (0x170 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x100 (kind 0x1, flags 0x2, on the table flagsNames); "debugFlags" at +0x104 (kind 0x1, flags 0x2, on the table debugFlagsNames); "debugPropsFlags" at +0x108 (kind 0x1, flags 0x2, on the table debugPropsFlagsNames); "minForce" at +0x10c (kind 0x4, flags 0x2); "maxForce" at +0x110 (kind 0x4, flags 0x2); "stiffness" at +0x114 (kind 0x4, flags 0x2); "damping" at +0x118 (kind 0x4, flags 0x2); "proportionalRecoveryVelocity" at +0x11c (kind 0x4, flags 0x2); "constantRecoveryVelocity" at +0x120 (kind 0x4, flags 0x2); "maxFrictionTorque" at +0x124 (kind 0x4, flags 0x2); "angularLimitsTauFactor" at +0x128 (kind 0x4, flags 0x2); "rdNodeFlags" at +0x12c (kind 0x1, flags 0x2, on the table rdNodeFlagsNames); "debugPrimFlags" at +0x130 (kind 0x1, flags 0x0, on the table debugPrimFlagsNames); "pivotTransitTime" at +0x150 (kind 0x4, flags 0x2); "rigidBodyResetCount" at +0x158 (kind 0x1, flags 0x10003); then the registry's entry (0xd1c6eb) */
inline void registerRagdollDriver()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5947a50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05947a60();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("SyncPivotToAnimation"), 0, 0, 0);
            flagsTable.set(Name("MotorPropertiesFrameRateScale"), 1, 0, 0);
            flagsTable.set(Name("ReallocateMotors"), 2, 0, 0);
            flagsTable.set(Name("AutomaticReallocateMotors"), 3, 0, 0);
        }
        Object016c7020 &debugFlagsTable = debugFlagsNames05947b88();
        if (debugFlagsTable.size() == 0) {
            debugFlagsTable.set(Name("DisableUpdateKeyFrameNode"), 0, 0, 0);
            debugFlagsTable.set(Name("EnforceRagdollReferencePose"), 1, 0, 0);
            debugFlagsTable.set(Name("EnableConstraintLimiter"), 2, 0, 0);
            debugFlagsTable.set(Name("EnableConstraintHingeLimit"), 3, 0, 0);
            debugFlagsTable.set(Name("EnableConstraintTwistLimit"), 4, 0, 0);
            debugFlagsTable.set(Name("EnableConstraintConeLimit"), 5, 0, 0);
            debugFlagsTable.set(Name("EnableConstraintPlaneLimit"), 6, 0, 0);
            debugFlagsTable.set(Name("EnableRagdollNodeUpdate"), 7, 0, 0);
            debugFlagsTable.set(Name("RagdollNodeVelocitiesAdditive"), 8, 0, 0);
            debugFlagsTable.set(Name("RagdollNodeVelocitiesInvalidY"), 9, 0, 0);
            debugFlagsTable.set(Name("RagdollNodeApplyImpulse"), 10, 0, 0);
            debugFlagsTable.set(Name("EnableAllConstraint"), 11, 0, 0);
            debugFlagsTable.set(Name("DisableAllConstraint"), 12, 0, 0);
        }
        Object016c7020 &debugPropsFlagsTable = debugPropsFlagsNames05947cb0();
        if (debugPropsFlagsTable.size() == 0) {
            debugPropsFlagsTable.set(Name("MinForce"), 0, 0, 0);
            debugPropsFlagsTable.set(Name("MaxForce"), 1, 0, 0);
            debugPropsFlagsTable.set(Name("Stiffness"), 2, 0, 0);
            debugPropsFlagsTable.set(Name("Damping"), 3, 0, 0);
            debugPropsFlagsTable.set(Name("ProportionalRecoveryVelocity"), 4, 0, 0);
            debugPropsFlagsTable.set(Name("ConstantRecoveryVelocity"), 5, 0, 0);
            debugPropsFlagsTable.set(Name("MaxFrictionTorque"), 6, 0, 0);
            debugPropsFlagsTable.set(Name("AngularLimitsTauFactor"), 7, 0, 0);
            debugPropsFlagsTable.set(Name("RdNodeFlags"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x2, &flagsTable, Name("flags", false), 0x100);
        fields.push(field);
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x104);
        fields.push(field);
        field.setNamed(0x1, 0x2, &debugPropsFlagsTable, Name("debugPropsFlags", false), 0x108);
        fields.push(field);
        field.set(0x4, 0x2, Name("minForce", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x2, Name("maxForce", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x2, Name("stiffness", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x4, 0x2, Name("damping", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x2, Name("proportionalRecoveryVelocity", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x2, Name("constantRecoveryVelocity", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x4, 0x2, Name("maxFrictionTorque", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x4, 0x2, Name("angularLimitsTauFactor", false), noTypeName(), 0x128);
        fields.push(field);
        field.setNamed(0x1, 0x2, D_59473b8, Name("rdNodeFlags", false), 0x12c);
        fields.push(field);
        Object016c7020 &debugPrimFlagsTable = debugPrimFlagsNames05947dd8();
        if (debugPrimFlagsTable.size() == 0) {
            debugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            debugPrimFlagsTable.set(Name("ConstraintLimitsOfDesiredPose"), 1, 0, 0);
            debugPrimFlagsTable.set(Name("ConstraintLimitsOfPose"), 2, 0, 0);
            debugPrimFlagsTable.set(Name("DesiredSkinningPose"), 3, 0, 0);
            debugPrimFlagsTable.set(Name("RagdollDesiredPose"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugPrimFlagsTable, Name("debugPrimFlags", false), 0x130);
        fields.push(field);
        field.set(0x4, 0x2, Name("pivotTransitTime", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x1, 0x10003, Name("rigidBodyResetCount", false), noTypeName(), 0x158);
        fields.push(field);
        fields.lock.unlock();
        D_5947a50 = FUN_00cbb0e0(D_5945a38, ragdollDriverName(), ragdollExtName().index, 0x170,
                                 &fields, 0x100, FUN_00d11e80, FUN_00d121a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RagdollPenetrationSolver" under "RagdollExt" (0xb8 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "solverSelfFilter" at +0x48 (kind 0x1, flags 0x2, on the table rBProps_SelfFilterNames); "ignoreFilterTarget" at +0x4c (kind 0x1, flags 0x2, on the table rBProps_SelfFilterNames); "validDoubleSidedTest" at +0xa0 (kind 0x0, flags 0x2); "ragdollMotionTypeOnly" at +0xa4 (kind 0x0, flags 0x2); "kickVelocity" at +0xa8 (kind 0x4, flags 0x2); "immediateMode" at +0xac (kind 0x0, flags 0x2); "debugFlags" at +0xb0 (kind 0x1, flags 0x0, on the table debugFlagsNames); "DebugPrimFlags" at +0xb4 (kind 0x1, flags 0x0, on the table debugPrimFlagsNames); then the registry's entry (0xd1d87a) */
inline void registerRagdollPenetrationSolver()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5947f10) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x1, 0x2, &D_59460d0, Name("solverSelfFilter", false), 0x48);
        fields.push(field);
        field.setNamed(0x1, 0x2, &D_59460d0, Name("ignoreFilterTarget", false), 0x4c);
        fields.push(field);
        field.set(0x0, 0x2, Name("validDoubleSidedTest", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x0, 0x2, Name("ragdollMotionTypeOnly", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x2, Name("kickVelocity", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x0, 0x2, Name("immediateMode", false), noTypeName(), 0xac);
        fields.push(field);
        Object016c7020 &debugFlagsTable = debugFlagsNames05947f20();
        if (debugFlagsTable.size() == 0) {
            debugFlagsTable.set(Name("UnavailableApplyImpulse"), 0, 0, 0);
            debugFlagsTable.set(Name("UnavailableMassAccumulation"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugFlagsTable, Name("debugFlags", false), 0xb0);
        fields.push(field);
        Object016c7020 &debugPrimFlagsTable = debugPrimFlagsNames05948048();
        if (debugPrimFlagsTable.size() == 0)
            debugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &debugPrimFlagsTable, Name("DebugPrimFlags", false), 0xb4);
        fields.push(field);
        fields.lock.unlock();
        D_5947f10 = FUN_00cbb0e0(D_5945a38, ragdollPenetrationSolverName(), ragdollExtName().index,
                                 0xb8, &fields, 0x100, FUN_00d1dfa0, FUN_00d1e220, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "RagdollExt" and "RdNodePropertyWriter" and "RagdollController" and "RagdollDriver" and "RagdollPenetrationSolver", in this order */
void FUN_00d15970()
{
    registerRagdollExt();
    registerRdNodePropertyWriter();
    registerRagdollController();
    registerRagdollDriver();
    registerRagdollPenetrationSolver();
}
