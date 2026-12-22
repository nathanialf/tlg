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
 * (leaf_00848f80.cpp, leaf_00849150.cpp, leaf_00b0e100.cpp, leaf_00b0e2b0.cpp, leaf_00b0e3c0.cpp, leaf_00b0e510.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00848f80(void *, const Name &name);
void FUN_00849150(Object00cb65f0 *object);
Object016b9108 *FUN_00b0e100(void *, const Name &name);
void FUN_00b0e2b0(Object00cb65f0 *object);
Object016b9108 *FUN_00b0e3c0(void *, const Name &name);
void FUN_00b0e510(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of EnvironmentManager, EnvParameter, EnvironmentExt */
extern Type00503fb0 *D_581d028; /* derived name */
extern Type00503fb0 *D_5831930; /* derived name */
extern Type00503fb0 *D_5831938; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cae20 (guard 0x57cae18), 0x581d038 (guard 0x581d030), 0x57c93b0 (guard 0x57c93a8), 0x5831a70 (guard 0x5831a68), 0x5831a80 (guard 0x5831a78), 0x57ca3b8 (guard 0x57ca3b0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &volumeName() /* derived name */
{
    static Name D_57cae20("Volume", false);
    return D_57cae20;
}

inline const Name &environmentManagerName() /* derived name */
{
    static Name D_581d038("EnvironmentManager", false);
    return D_581d038;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &envParameterName() /* derived name */
{
    static Name D_5831a70("EnvParameter", false);
    return D_5831a70;
}

inline const Name &environmentExtName() /* derived name */
{
    static Name D_5831a80("EnvironmentExt", false);
    return D_5831a80;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "interpolateFlag": guarded static tables (0x5831948, guard 0x5831940, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &interpolateFlagNames05831948() /* derived name */
{
    static Object016c7020 D_5831948;
    return D_5831948;
}

/* derived names: the registration of the class "EnvironmentManager" under "Task" (0x110 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "DisableInterpolate" at +0x108 (kind 0x0, flags 0x0); "AutoExposure" at +0x10c (kind 0x0, flags 0x0); "activeVolume" at +0xd8 (kind 0xc, flags 0x0); then the registry's entry (0x84d4d5) */
inline void registerEnvironmentManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d028) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("DisableInterpolate", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x0, 0x0, Name("AutoExposure", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0xc, 0x0, Name("activeVolume", false), volumeName(), 0xd8);
        fields.push(field);
        fields.lock.unlock();
        D_581d028 = FUN_00cbb0e0(D_5945a38, environmentManagerName(), taskName().index, 0x110,
                                 &fields, 0x100, FUN_00848f80, FUN_00849150, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EnvParameter" under "Object", the first of the names at 0x5949950 (0xc0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "InterpolateFlag" at +0xb4 (kind 0x1, flags 0x0, on the table interpolateFlagNames); "bloomThreshold" at +0x24 (kind 0x4, flags 0x0); "bloomAmount" at +0x28 (kind 0x4, flags 0x0); "ssao" at +0x30 (kind 0x7, flags 0x0); "blackLevel" at +0x40 (kind 0x4, flags 0x0); "whiteLevel" at +0x44 (kind 0x4, flags 0x0); "fogParam" at +0x70 (kind 0x7, flags 0x0); "fogParam2" at +0x80 (kind 0x7, flags 0x0); "fogNearColor" at +0x90 (kind 0x9, flags 0x0); "fogFarColor" at +0x98 (kind 0x9, flags 0x0); "heightFogColor" at +0xa0 (kind 0x9, flags 0x0); "heightFogTop" at +0xa8 (kind 0x4, flags 0x0); "heightFogBottom" at +0xac (kind 0x4, flags 0x0); "heightFogMax" at +0xb0 (kind 0x4, flags 0x0); "cameraBlurScale" at +0x48 (kind 0x4, flags 0x0); "waterFogParam" at +0x50 (kind 0x7, flags 0x0); "waterHeightFogMax" at +0x60 (kind 0x4, flags 0x0); then the registry's entry (0x84f9c1) */
inline void registerEnvParameter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831930) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &interpolateFlagTable = interpolateFlagNames05831948();
        if (interpolateFlagTable.size() == 0) {
            interpolateFlagTable.set(Name("bloomThreshold"), 0, 0, 0);
            interpolateFlagTable.set(Name("bloomAmount"), 1, 0, 0);
            interpolateFlagTable.set(Name("ssao"), 2, 0, 0);
            interpolateFlagTable.set(Name("blackLevel"), 3, 0, 0);
            interpolateFlagTable.set(Name("whiteLevel"), 4, 0, 0);
            interpolateFlagTable.set(Name("fogParam"), 5, 0, 0);
            interpolateFlagTable.set(Name("fogParam2"), 6, 0, 0);
            interpolateFlagTable.set(Name("fogNearColor"), 7, 0, 0);
            interpolateFlagTable.set(Name("fogFarColor"), 8, 0, 0);
            interpolateFlagTable.set(Name("heightFogColor"), 9, 0, 0);
            interpolateFlagTable.set(Name("heightFogTop"), 10, 0, 0);
            interpolateFlagTable.set(Name("heightFogBottom"), 11, 0, 0);
            interpolateFlagTable.set(Name("heightFogMax"), 12, 0, 0);
            interpolateFlagTable.set(Name("cameraBlurScale"), 13, 0, 0);
            interpolateFlagTable.set(Name("waterFogParam"), 14, 0, 0);
            interpolateFlagTable.set(Name("waterHeightFogMax"), 15, 0, 0);
        }
        field.setNamed(0x1, 0x0, &interpolateFlagTable, Name("InterpolateFlag", false), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomThreshold", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomAmount", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x7, 0x0, Name("ssao", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("blackLevel", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("whiteLevel", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x7, 0x0, Name("fogParam", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x0, Name("fogParam2", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x9, 0x0, Name("fogNearColor", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x9, 0x0, Name("fogFarColor", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x9, 0x0, Name("heightFogColor", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightFogTop", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightFogBottom", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightFogMax", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraBlurScale", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x7, 0x0, Name("waterFogParam", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterHeightFogMax", false), noTypeName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_5831930 = FUN_00cbb0e0(D_5945a38, envParameterName(), D_5949950[0].index, 0xc0, &fields,
                                 0x100, FUN_00b0e100, FUN_00b0e2b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EnvironmentExt" under "EntityExt" (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "EnvParameter" at +0x38 (kind 0xc, flags 0x0); "priority" at +0x44 (kind 0x0, flags 0x0); "Frame" at +0x40 (kind 0x4, flags 0x0); then the registry's entry (0x850215) */
inline void registerEnvironmentExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831938) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("EnvParameter", false), envParameterName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x0, Name("priority", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("Frame", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5831938 = FUN_00cbb0e0(D_5945a38, environmentExtName(), entityExtName().index, 0x48,
                                 &fields, 0x100, FUN_00b0e3c0, FUN_00b0e510, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "EnvironmentManager" and "EnvParameter" and "EnvironmentExt", in this order */
// NONMATCHING: 2851/2921 in a mini with its creators (round 2082C, 13778 bytes for 13810): EnvParameter's registration equal;
// EnvironmentManager's and EnvironmentExt's (three fields each) differ in which name loads are kept and which reloaded
// (0x84cfb5: the base compares the name in memory, `cmp dword [rbp-0xac], ebx`), the class of FUN_00cfc5d0's note.
void FUN_0084cdc0()
{
    registerEnvironmentManager();
    registerEnvParameter();
    registerEnvironmentExt();
}
