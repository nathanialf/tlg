/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0080ad50.cpp, leaf_0080aea0.cpp, func_0080fa00.cpp, leaf_0080ad40.cpp, leaf_0080aeb0.cpp, leaf_0080b000.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0080ad50(void *, const Name &name);
void FUN_0080aea0(Object00cb65f0 *object);
Object016b9108 *FUN_0080ab20(void *, const Name &name);
void FUN_0080ad40(Object00cb65f0 *object);
Object016b9108 *FUN_0080aeb0(void *, const Name &name);
void FUN_0080b000(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of AreaFxPlane hands the registry as its ninth argument: D_17ac638,
 * an 8-byte object: its vptr 0x16ae338 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ae328;
extern Object016ae328 D_17ac638;

/* derived names: the object the registration of AreaFx hands the registry as its ninth argument: D_17ac640,
 * an 8-byte object: its vptr 0x16ae3e0 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ae3d0;
extern Object016ae3d0 D_17ac640;

/* the registered types of AreaFxSensor, AreaFxPlane, AreaFx */
extern Type00503fb0 *D_581abf0; /* derived name */
extern Type00503fb0 *D_581abe8; /* derived name */
extern Type00503fb0 *D_581abf8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581aec0 (guard 0x581aeb8), 0x57ca868 (guard 0x57ca860), 0x581ad40 (guard 0x581ad38), 0x581aeb0 (guard 0x581aea8), 0x581af08 (guard 0x581af00)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &areaFxSensorName() /* derived name */
{
    static Name D_581aec0("AreaFxSensor", false);
    return D_581aec0;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &effectProcedureName() /* derived name */
{
    static Name D_581ad40("EffectProcedure", false);
    return D_581ad40;
}

inline const Name &areaFxPlaneName() /* derived name */
{
    static Name D_581aeb0("AreaFxPlane", false);
    return D_581aeb0;
}

inline const Name &areaFxName() /* derived name */
{
    static Name D_581af08("AreaFx", false);
    return D_581af08;
}

/* derived names: the named values of "flags", "collisionYType", "lightingOption", "command": guarded static tables (0x581ac18, guard 0x581ac10, vtable 0x16c7020; 0x581ad50, guard 0x581ad48, vtable 0x16c73f0; 0x581ad88, guard 0x581ad80, vtable 0x16c7020; 0x581aed0, guard 0x581aec8, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0581ac18() /* derived name */
{
    static Object016c7020 D_581ac18;
    return D_581ac18;
}

inline Object016c73f0 &collisionYTypeNames0581ad50() /* derived name */
{
    static Object016c73f0 D_581ad50;
    return D_581ad50;
}

inline Object016c7020 &lightingOptionNames0581ad88() /* derived name */
{
    static Object016c7020 D_581ad88;
    return D_581ad88;
}

inline Object016c73f0 &commandNames0581aed0() /* derived name */
{
    static Object016c73f0 D_581aed0;
    return D_581aed0;
}

/* derived names: the registration of the class "AreaFxSensor" under "Entity" (0x240 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "multiplier" at +0x238 (kind 0x4, flags 0x0); then the registry's entry (0x80bb79) */
inline void registerAreaFxSensor()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581abf0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("multiplier", false), noTypeName(), 0x238);
        fields.push(field);
        fields.lock.unlock();
        D_581abf0 = FUN_00cbb0e0(D_5945a38, areaFxSensorName(), entityName().index, 0x240, &fields,
                                 0x100, FUN_0080ad50, FUN_0080aea0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AreaFxPlane" under "Entity" (0x340 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x264 (kind 0x1, flags 0x0, on the table flagsNames); "fx" at +0x268 (kind 0xc, flags 0x4); "fireMin" at +0x270 (kind 0x7, flags 0x0); "fireMax" at +0x280 (kind 0x7, flags 0x0); "startMin" at +0x290 (kind 0x7, flags 0x0); "startMax" at +0x2a0 (kind 0x7, flags 0x0); "delayMin" at +0x2b0 (kind 0x7, flags 0x0); "delayMax" at +0x2c0 (kind 0x7, flags 0x0); "customDirection" at +0x2d0 (kind 0x7, flags 0x0); "curveX" at +0x2e0 (kind 0x7, flags 0x0); "curveZ" at +0x2f0 (kind 0x7, flags 0x0); "curveArea" at +0x300 (kind 0x7, flags 0x0); "maxNum" at +0x310 (kind 0x1, flags 0x0); "maxWait" at +0x314 (kind 0x4, flags 0x0); "probability" at +0x318 (kind 0x4, flags 0x0); "volumeTag" at +0x31c (kind 0xa, flags 0x0); "collisionYType" at +0x320 (kind 0x0, flags 0x0, on the table collisionYTypeNames); "collisionY" at +0x324 (kind 0x4, flags 0x0); "collisionYAngle" at +0x328 (kind 0x4, flags 0x0); "lightingOption" at +0x32c (kind 0x1, flags 0x0, on the table lightingOptionNames); "drawSafeLength" at +0x330 (kind 0x4, flags 0x0); "autoFire" at +0x254 (kind 0x4, flags 0x0); "autoFireReduce" at +0x258 (kind 0x4, flags 0x0); "waitCounter" at +0x240 (kind 0x4, flags 0x3); "fireRest" at +0x244 (kind 0x1, flags 0x3); "fireCounter" at +0x248 (kind 0x4, flags 0x3); "fireLv" at +0x24c (kind 0x1, flags 0x3); "lastAlpha" at +0x250 (kind 0x4, flags 0x3); "autoFireCurrent" at +0x25c (kind 0x4, flags 0x3); "autoFireCounter" at +0x260 (kind 0x4, flags 0x3); then the registry's entry (0x80f14f) */
inline void registerAreaFxPlane()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581abe8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581ac18();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("DebugDisp"), 0, 0, 0);
            flagsTable.set(Name("Disable"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x264);
        fields.push(field);
        field.set(0xc, 0x4, Name("fx", false), effectProcedureName(), 0x268);
        fields.push(field);
        field.set(0x7, 0x0, Name("fireMin", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x7, 0x0, Name("fireMax", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("startMin", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x7, 0x0, Name("startMax", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("delayMin", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("delayMax", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("customDirection", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("curveX", false), noTypeName(), 0x2e0, 16);
        fields.push(field);
        field.set(0x7, 0x0, Name("curveZ", false), noTypeName(), 0x2f0, 16);
        fields.push(field);
        field.set(0x7, 0x0, Name("curveArea", false), noTypeName(), 0x300, 16);
        fields.push(field);
        field.set(0x1, 0x0, Name("maxNum", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxWait", false), noTypeName(), 0x314);
        fields.push(field);
        field.set(0x4, 0x0, Name("probability", false), noTypeName(), 0x318);
        fields.push(field);
        field.set(0xa, 0x0, Name("volumeTag", false), noTypeName(), 0x31c);
        fields.push(field);
        Object016c73f0 &collisionYTypeTable = collisionYTypeNames0581ad50();
        if (collisionYTypeTable.size() == 0) {
            collisionYTypeTable.add(Name("Off"), 0);
            collisionYTypeTable.add(Name("On"), 1);
            collisionYTypeTable.add(Name("Fall"), 2);
        }
        field.setNamed(0x0, 0x0, &collisionYTypeTable, Name("collisionYType", false), 0x320);
        fields.push(field);
        field.set(0x4, 0x0, Name("collisionY", false), noTypeName(), 0x324);
        fields.push(field);
        field.set(0x4, 0x0, Name("collisionYAngle", false), noTypeName(), 0x328);
        fields.push(field);
        Object016c7020 &lightingOptionTable = lightingOptionNames0581ad88();
        if (lightingOptionTable.size() == 0) {
            lightingOptionTable.set(Name("SimpleSunShadow"), 0, 0, 0);
            lightingOptionTable.set(Name("SimpleLighting"), 1, 0, 0);
            lightingOptionTable.set(Name("SimpleLightingPlusSH"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &lightingOptionTable, Name("lightingOption", false), 0x32c);
        fields.push(field);
        field.set(0x4, 0x0, Name("drawSafeLength", false), noTypeName(), 0x330);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoFire", false), noTypeName(), 0x254, 32);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoFireReduce", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x3, Name("waitCounter", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x1, 0x3, Name("fireRest", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x3, Name("fireCounter", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x1, 0x3, Name("fireLv", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x4, 0x3, Name("lastAlpha", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x3, Name("autoFireCurrent", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x4, 0x3, Name("autoFireCounter", false), noTypeName(), 0x260);
        fields.push(field);
        fields.lock.unlock();
        D_581abe8 = FUN_00cbb0e0(D_5945a38, areaFxPlaneName(), entityName().index, 0x340, &fields,
                                 0x100, FUN_0080ab20, FUN_0080ad40, &D_17ac638, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AreaFx" under "Entity" (0x250 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "command" at +0x238 (kind 0x0, flags 0x0, on the table commandNames); then the registry's entry (0x80f851) */
inline void registerAreaFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581abf8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &commandTable = commandNames0581aed0();
        if (commandTable.size() == 0) {
            commandTable.add(Name("None"), 0);
            commandTable.add(Name("AddPlane"), 1);
            commandTable.add(Name("AddSensor"), 2);
        }
        field.setNamed(0x0, 0x0, &commandTable, Name("command", false), 0x238);
        fields.push(field);
        fields.lock.unlock();
        D_581abf8 = FUN_00cbb0e0(D_5945a38, areaFxName(), entityName().index, 0x250, &fields, 0x100,
                                 FUN_0080aeb0, FUN_0080b000, &D_17ac640, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "AreaFxSensor" and "AreaFxPlane" and "AreaFx", in this order */
void FUN_0080b770()
{
    registerAreaFxSensor();
    registerAreaFxPlane();
    registerAreaFx();
}
