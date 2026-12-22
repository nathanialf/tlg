/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00a54260.cpp, leaf_00a543f0.cpp, leaf_00a54400.cpp, leaf_00a54570.cpp, leaf_00a54580.cpp,
 * leaf_00a546d0.cpp, leaf_00a54070.cpp, leaf_00a54250.cpp, leaf_00a546e0.cpp, leaf_00a54860.cpp,
 * leaf_00a54870.cpp, leaf_00a549c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a54260(void *, const Name &name);
void FUN_00a543f0(Object00cb65f0 *object);
Object016b9108 *FUN_00a54400(void *, const Name &name);
void FUN_00a54570(Object00cb65f0 *object);
Object016b9108 *FUN_00a54580(void *, const Name &name);
void FUN_00a546d0(Object00cb65f0 *object);
Object016b9108 *FUN_00a54070(void *, const Name &name);
void FUN_00a54250(Object00cb65f0 *object);
Object016b9108 *FUN_00a546e0(void *, const Name &name);
void FUN_00a54860(Object00cb65f0 *object);
Object016b9108 *FUN_00a54870(void *, const Name &name);
void FUN_00a549c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of SpellBasicParameter, SpellExtendParameter, SpellDebugParameter, SpellSystemParameter, SpellSystemParameterTable, SpellSystemTask */
extern Type00503fb0 *D_5827eb8; /* derived name */
extern Type00503fb0 *D_5827ec0; /* derived name */
extern Type00503fb0 *D_5827ec8; /* derived name */
extern Type00503fb0 *D_5827eb0; /* derived name */
extern Type00503fb0 *D_5827ed0; /* derived name */
extern Type00503fb0 *D_5827ed8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5827f08 (guard 0x5827f00),
 * 0x5827f18 (guard 0x5827f10), 0x58282a0 (guard 0x5828298), 0x5827ef8 (guard 0x5827ef0), 0x58282b0
 * (guard 0x58282a8), 0x58282c0 (guard 0x58282b8), 0x57c93b0 (guard 0x57c93a8)), each registered
 * with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &spellBasicParameterName() /* derived name */
{
    static Name D_5827f08("SpellBasicParameter", false);
    return D_5827f08;
}

inline const Name &spellExtendParameterName() /* derived name */
{
    static Name D_5827f18("SpellExtendParameter", false);
    return D_5827f18;
}

inline const Name &spellDebugParameterName() /* derived name */
{
    static Name D_58282a0("SpellDebugParameter", false);
    return D_58282a0;
}

inline const Name &spellSystemParameterName() /* derived name */
{
    static Name D_5827ef8("SpellSystemParameter", false);
    return D_5827ef8;
}

inline const Name &spellSystemParameterTableName() /* derived name */
{
    static Name D_58282b0("SpellSystemParameterTable", false);
    return D_58282b0;
}

inline const Name &spellSystemTaskName() /* derived name */
{
    static Name D_58282c0("SpellSystemTask", false);
    return D_58282c0;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

/* derived names: the named values of "drawFlag", "objFlag", "forceFlag": guarded static tables
 * (0x5827f28, guard 0x5827f20, vtable 0x16c7020; 0x5828050, guard 0x5828048, vtable 0x16c7020;
 * 0x5828178, guard 0x5828170, vtable 0x16c7020; each registered with its destructor through
 * __cxa_atexit) */
inline Object016c7020 &drawFlagNames05827f28() /* derived name */
{
    static Object016c7020 D_5827f28;
    return D_5827f28;
}

inline Object016c7020 &objFlagNames05828050() /* derived name */
{
    static Object016c7020 D_5828050;
    return D_5828050;
}

inline Object016c7020 &forceFlagNames05828178() /* derived name */
{
    static Object016c7020 D_5828178;
    return D_5828178;
}

/* derived names: the registration of the class "SpellBasicParameter" under "Object" (0x88 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "NODE_MAX_ACC" at +0x24 (kind 0x4); "NODE_MAX_VEL" at +0x28 (kind 0x4);
 * "NODE_ROT_VEL_REDUCTION" at +0x2c (kind 0x4); "NODE_VEL_REDUCTION" at +0x30 (kind 0x4);
 * "NODE_MAX_INITIAL_VEL" at +0x34 (kind 0x4); "NODE_ROT_CONSTANT" at +0x38 (kind 0x4);
 * "NODE_RANDOM_FORCE_SCALE" at +0x3c (kind 0x4); "NODE_RANDOM_SIZE_SCALE_MIN" at +0x40 (kind 0x4);
 * "NODE_LIFE_TIME" at +0x44 (kind 0x4); "NODE_LIFE_TIME_MARGIN" at +0x48 (kind 0x4);
 * "ARM_CUTTING_DISTANCE" at +0x4c (kind 0x4); "ARM_CUTTING_ANGLE" at +0x50 (kind 0x4);
 * "ARM_OSCILATION_ANIMATION_SCALE" at +0x54 (kind 0x4); "ARM_OSCILATION_ANIMATION_FREQ" at +0x58
 * (kind 0x4); "ARM_OSCILATION_ANIMATION_REDUCTION" at +0x5c (kind 0x4); "ARM_RANDOM_AREA" at +0x60
 * (kind 0x4); "ARM_RANDOM_UPDATE_TPS" at +0x64 (kind 0x4); "CONNECTION_INTERACTION_CONST" at +0x68
 * (kind 0x4); "ARM_ROT_CONST" at +0x6c (kind 0x4); "OUTSIDE_REPULSIVE_MARGIN" at +0x70 (kind 0x4);
 * "OUTSIDE_REPULSIVE_SCALE" at +0x74 (kind 0x4); "OUTSIDE_ARM_MARGIN" at +0x78 (kind 0x4);
 * "WIND_FORCE_APPLIED_SCALE" at +0x7c (kind 0x4); "WIND_FORCE_MAX" at +0x80 (kind 0x4); then the
 * registry's entry (0xa570d5) */
inline void registerSpellBasicParameter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5827eb8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("NODE_MAX_ACC", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_MAX_VEL", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_ROT_VEL_REDUCTION", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_VEL_REDUCTION", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_MAX_INITIAL_VEL", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_ROT_CONSTANT", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_RANDOM_FORCE_SCALE", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_RANDOM_SIZE_SCALE_MIN", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_LIFE_TIME", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("NODE_LIFE_TIME_MARGIN", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_CUTTING_DISTANCE", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_CUTTING_ANGLE", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_OSCILATION_ANIMATION_SCALE", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_OSCILATION_ANIMATION_FREQ", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_OSCILATION_ANIMATION_REDUCTION", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_RANDOM_AREA", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_RANDOM_UPDATE_TPS", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("CONNECTION_INTERACTION_CONST", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("ARM_ROT_CONST", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("OUTSIDE_REPULSIVE_MARGIN", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("OUTSIDE_REPULSIVE_SCALE", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("OUTSIDE_ARM_MARGIN", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("WIND_FORCE_APPLIED_SCALE", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("WIND_FORCE_MAX", false), noTypeName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_5827eb8 = FUN_00cbb0e0(D_5945a38, spellBasicParameterName(), D_5949950[0].index, 0x88,
                                 &fields, 0x100, FUN_00a54260, FUN_00a543f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SpellExtendParameter" under "Object" (0x60 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "CurseLv1Rate" at +0x24 (kind 0x4); "CurseLv2Rate" at +0x28 (kind 0x4);
 * "CursedGameSpeed" at +0x2c (kind 0x4); "FeedbackLevel" at +0x30 (kind 0x4); "ExplosionForce" at
 * +0x34 (kind 0x5); "ConnectionRepulsiveForce" at +0x3c (kind 0x5); "NearAttractiveMagni" at +0x44
 * (kind 0x4); "CollisionMagni" at +0x48 (kind 0x4); "HermiteMoveMagni" at +0x4c (kind 0x4);
 * "VertexCircleWeight" at +0x50 (kind 0x4); "SpellBulletHitFx" at +0x58 (kind 0xc, flags 0x4); then
 * the registry's entry (0xa58465) */
inline void registerSpellExtendParameter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5827ec0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("CurseLv1Rate", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("CurseLv2Rate", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("CursedGameSpeed", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("FeedbackLevel", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x5, 0x0, Name("ExplosionForce", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x5, 0x0, Name("ConnectionRepulsiveForce", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearAttractiveMagni", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("CollisionMagni", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("HermiteMoveMagni", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("VertexCircleWeight", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x4, Name("SpellBulletHitFx", false), D_5949950[0], 0x58);
        fields.push(field);
        fields.lock.unlock();
        D_5827ec0 = FUN_00cbb0e0(D_5945a38, spellExtendParameterName(), D_5949950[0].index, 0x60,
                                 &fields, 0x100, FUN_00a54400, FUN_00a54570, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SpellDebugParameter" under "Object" (0x30 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "DrawFlag" at +0x24 (kind 0x1), on the table drawFlagNames05827f28; "ObjFlag" at
 * +0x28 (kind 0x1), on the table objFlagNames05828050; "ForceFlag" at +0x2c (kind 0x1), on the
 * table forceFlagNames05828178; then the registry's entry (0xa59790) */
inline void registerSpellDebugParameter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5827ec8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &drawFlagTable = drawFlagNames05827f28();
        if (drawFlagTable.size() == 0) {
            drawFlagTable.set(Name("DrawDebug"), 0, 0, 0);
            drawFlagTable.set(Name("DrawObject"), 1, 0, 0);
            drawFlagTable.set(Name("DrawForce"), 2, 0, 0);
            drawFlagTable.set(Name("DevideCollision"), 3, 0, 0);
            drawFlagTable.set(Name("InvisibleCore"), 4, 0, 0);
            drawFlagTable.set(Name("InvisibleTentacle"), 5, 0, 0);
        }
        Object016c7020 &objFlagTable = objFlagNames05828050();
        if (objFlagTable.size() == 0) {
            objFlagTable.set(Name("Joint"), 0, 0, 0);
            objFlagTable.set(Name("Search"), 1, 0, 0);
            objFlagTable.set(Name("Velocity"), 2, 0, 0);
            objFlagTable.set(Name("Force"), 3, 0, 0);
            objFlagTable.set(Name("Rotate"), 4, 0, 0);
            objFlagTable.set(Name("RotVelocity"), 5, 0, 0);
            objFlagTable.set(Name("RotForce"), 6, 0, 0);
            objFlagTable.set(Name("Attractive"), 7, 0, 0);
            objFlagTable.set(Name("CalcRadiusMax"), 8, 0, 0);
            objFlagTable.set(Name("Collision"), 9, 0, 0);
        }
        Object016c7020 &forceFlagTable = forceFlagNames05828178();
        if (forceFlagTable.size() == 0) {
            forceFlagTable.set(Name("CenterRepulsive"), 0, 0, 0);
            forceFlagTable.set(Name("Connection"), 1, 0, 0);
            forceFlagTable.set(Name("ConnectionRepulsive"), 2, 0, 0);
            forceFlagTable.set(Name("NearAttractive"), 3, 0, 0);
            forceFlagTable.set(Name("ForceField"), 5, 0, 0);
            forceFlagTable.set(Name("Explosion"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &drawFlagTable, Name("DrawFlag", false), 0x24);
        fields.push(field);
        field.setNamed(0x1, 0x0, &objFlagTable, Name("ObjFlag", false), 0x28);
        fields.push(field);
        field.setNamed(0x1, 0x0, &forceFlagTable, Name("ForceFlag", false), 0x2c);
        fields.push(field);
        fields.lock.unlock();
        D_5827ec8 = FUN_00cbb0e0(D_5945a38, spellDebugParameterName(), D_5949950[0].index, 0x30,
                                 &fields, 0x100, FUN_00a54580, FUN_00a546d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SpellSystemParameter" under "Object" (0xa0 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "spell_type" at +0x24 (kind 0x1); "tatoo_rate" at +0x28 (kind 0x4); "object_max" at
 * +0x2c (kind 0x1); "initial_num" at +0x30 (kind 0x4); "delete_num" at +0x34 (kind 0x0);
 * "create_min" at +0x38 (kind 0x4); "create_max" at +0x3c (kind 0x4); "create_time_to_max" at +0x40
 * (kind 0x4); "create_time_max" at +0x44 (kind 0x4); "create_time_to_min" at +0x48 (kind 0x4);
 * "create_time_min" at +0x4c (kind 0x4); "radius_min" at +0x50 (kind 0x0); "radius_range" at +0x54
 * (kind 0x0); "radius_max" at +0x58 (kind 0x0); "CenterForce" at +0x5c (kind 0x5);
 * "clear_check_num" at +0x64 (kind 0x0); "fade_value_max" at +0x6c (kind 0x4); "fade_value_min" at
 * +0x68 (kind 0x4); "fade_start_time" at +0x70 (kind 0x4); "fade_end_time" at +0x74 (kind 0x4);
 * "fade_out_time" at +0x78 (kind 0x4); "dizziness_bloom" at +0x7c (kind 0x4); "dizziness_exp" at
 * +0x80 (kind 0x4); "dizziness_abbr" at +0x84 (kind 0x4); "dizziness_blur_scale" at +0x88 (kind
 * 0x4); "dizziness_blur_bias" at +0x8c (kind 0x4); "invincible_time" at +0x90 (kind 0x4);
 * "enable_guide" at +0x94 (kind 0xa); "enable_guide_wait_time" at +0x98 (kind 0x4); then the
 * registry's entry (0xa5c64b) */
inline void registerSpellSystemParameter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5827eb0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x0, Name("spell_type", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("tatoo_rate", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("object_max", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("initial_num", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x0, 0x0, Name("delete_num", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("create_min", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("create_max", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("create_time_to_max", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("create_time_max", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("create_time_to_min", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("create_time_min", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x0, Name("radius_min", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x0, Name("radius_range", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x0, Name("radius_max", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x5, 0x0, Name("CenterForce", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x0, 0x0, Name("clear_check_num", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("fade_value_max", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("fade_value_min", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("fade_start_time", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("fade_end_time", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("fade_out_time", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizziness_bloom", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizziness_exp", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizziness_abbr", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizziness_blur_scale", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizziness_blur_bias", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("invincible_time", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0xa, 0x0, Name("enable_guide", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("enable_guide_wait_time", false), noTypeName(), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_5827eb0 = FUN_00cbb0e0(D_5945a38, spellSystemParameterName(), D_5949950[0].index, 0xa0,
                                 &fields, 0x100, FUN_00a54070, FUN_00a54250, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SpellSystemParameterTable" under "Object" (0x58
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "basic" at +0x28 (kind 0xc); "extend" at +0x30 (kind 0xc); "parameter" at
 * +0x38 (kind 0xc, flags 0x10000); "debug" at +0x50 (kind 0xc); then the registry's entry
 * (0xa5d02d) */
inline void registerSpellSystemParameterTable()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5827ed0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("basic", false), spellBasicParameterName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("extend", false), spellExtendParameterName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x10000, Name("parameter", false), spellSystemParameterName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("debug", false), spellDebugParameterName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5827ed0 = FUN_00cbb0e0(D_5945a38, spellSystemParameterTableName(), D_5949950[0].index,
                                 0x58, &fields, 0x100, FUN_00a546e0, FUN_00a54860, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SpellSystemTask" under "Task" (0x48eb8 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xa5d405) */
inline void registerSpellSystemTask()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5827ed8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5827ed8 = FUN_00cbb0e0(D_5945a38, spellSystemTaskName(), taskName().index, 0x48eb8,
                                 &fields, 0x100, FUN_00a54870, FUN_00a549c0, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 3952/7360 in the whole module (D116, D117): the Name-assign reload, as in
// leaf_0087afb0.cpp. From 0xa59431 the base compares the record's old name index in memory and reads
// it again after the lock inc of the new one (cmp [rbp-0xac], ebx; then mov edi, [rbp-0xac]; test
// rdi, rdi); this build loads it once before the compare (test edi, edi), and the new index takes
// r14d where the base has ebx (0xa5941d); the rest of SystemParameter's fields follow (35385 bytes
// against 35417).
/* derived name: the registrations of "SpellBasicParameter" and "SpellExtendParameter" and "SpellDebugParameter" and "SpellSystemParameter" and "SpellSystemParameterTable" and "SpellSystemTask", in this order */
void FUN_00a54ad0()
{
    registerSpellBasicParameter();
    registerSpellExtendParameter();
    registerSpellDebugParameter();
    registerSpellSystemParameter();
    registerSpellSystemParameterTable();
    registerSpellSystemTask();
}
