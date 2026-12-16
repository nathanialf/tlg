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

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00840e30.cpp, leaf_00840f80.cpp, FUN_0083da00, not yet written, leaf_0083dca0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00840e30(void *, const Name &name);
void FUN_00840f80(Object00cb65f0 *object);
Object016b9108 *FUN_0083da00(void *, const Name &name);
void FUN_0083dca0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of VolumeManager, Volume */
extern Type00503fb0 *D_581cdf8; /* derived name */
extern Type00503fb0 *D_581cb60; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581ce68 (guard 0x581ce60),
 * 0x57c93b0 (guard 0x57c93a8), 0x57cae20 (guard 0x57cae18), 0x57ca868 (guard 0x57ca860)), each
 * registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &volumeManagerName() /* derived name */
{
    static Name D_581ce68("VolumeManager", false);
    return D_581ce68;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &volumeName() /* derived name */
{
    static Name D_57cae20("Volume", false);
    return D_57cae20;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "viewerMode", "depthTest": guarded static tables (0x581ce08,
 * guard 0x581ce00, vtable 0x16c72e0; 0x581ce38, guard 0x581ce30, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &viewerModeNames0581ce08() /* derived name */
{
    static Object016c72e0 D_581ce08;
    return D_581ce08;
}

inline Object016c72e0 &depthTestNames0581ce38() /* derived name */
{
    static Object016c72e0 D_581ce38;
    return D_581ce38;
}

/* derived names: the named values of "shape", "flags", "purpose": guarded static tables (0x581cb70,
 * guard 0x581cb68, vtable 0x16c73a8; 0x581cbb0, guard 0x581cba8, vtable 0x16c7020; 0x581ccd8, guard
 * 0x581ccd0, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c73a8 &shapeNames0581cb70() /* derived name */
{
    static Object016c73a8 D_581cb70;
    return D_581cb70;
}

inline Object016c7020 &flagsNames0581cbb0() /* derived name */
{
    static Object016c7020 D_581cbb0;
    return D_581cbb0;
}

inline Object016c7020 &purposeNames0581ccd8() /* derived name */
{
    static Object016c7020 D_581ccd8;
    return D_581ccd8;
}

/* derived names: the registration of the class "VolumeManager" under "Task" (0x120 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Display_Tag" at +0xf0 (kind 0xa); "Display_OnEnter" at +0xf4 (kind 0xa);
 * "Display_OnLeave" at +0xf8 (kind 0xa); "Display_Filter" at +0xfc (kind 0xa); "ViewerMode" at
 * +0xe8 (kind 0x0), on the table viewerModeNames0581ce08; "DepthTest" at +0xec (kind 0x0), on the
 * table depthTestNames0581ce38; then the registry's entry (0x841d81) */
inline void registerVolumeManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581cdf8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("Display_Tag", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0xa, 0x0, Name("Display_OnEnter", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0xa, 0x0, Name("Display_OnLeave", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0xa, 0x0, Name("Display_Filter", false), noTypeName(), 0xfc);
        fields.push(field);
        Object016c72e0 &viewerModeTable = viewerModeNames0581ce08();
        if (viewerModeTable.size() == 0) {
            viewerModeTable.add(Name("Off"), 0);
            viewerModeTable.add(Name("On"), 1);
        }
        field.setNamed(0x0, 0x0, &viewerModeTable, Name("ViewerMode", false), 0xe8);
        fields.push(field);
        Object016c72e0 &depthTestTable = depthTestNames0581ce38();
        if (depthTestTable.size() == 0) {
            depthTestTable.add(Name("Off"), 0);
            depthTestTable.add(Name("On"), 1);
        }
        field.setNamed(0x0, 0x0, &depthTestTable, Name("DepthTest", false), 0xec);
        fields.push(field);
        fields.lock.unlock();
        D_581cdf8 = FUN_00cbb0e0(D_5945a38, volumeManagerName(), taskName().index, 0x120, &fields,
                                 0x100, FUN_00840e30, FUN_00840f80, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Volume" under "Entity" (0x580 bytes), once, on the
 * heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Shape" at +0x4f4 (kind 0x0, third word 16), on the table shapeNames0581cb70;
 * "Flags" at +0x4f8 (kind 0x1, third word 16), on the table flagsNames0581cbb0; "Color" at +0x4fc
 * (kind 0x9); "Angle" at +0x504 (kind 0x4, third word 16); "InnerClip" at +0x508 (kind 0x4, third
 * word 16); "Transparency" at +0x50c (kind 0x4, third word 16); "FalloffScale" at +0x520 (kind 0x7,
 * third word 16); "FalloffPosition" at +0x530 (kind 0x7, third word 16); "Filter" at +0x540 (kind
 * 0xa, third word 16); "EntityAngle" at +0x510 (kind 0x4, third word 16); "OnEnter" at +0x544 (kind
 * 0xa); "OnLeave" at +0x548 (kind 0xa); "Tag" at +0x54c (kind 0xa); "Purpose" at +0x550 (kind 0x1),
 * on the table purposeNames0581ccd8; "CountDown" at +0x554 (kind 0x0); "NumHit" at +0x558 (kind
 * 0x1, flags 0x3); "volumeBias" at +0x578 (kind 0x4, flags 0x2); then the registry's entry
 * (0x844260) */
inline void registerVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581cb60) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &shapeTable = shapeNames0581cb70();
        if (shapeTable.size() == 0) {
            shapeTable.add(Name("Box"), 0);
            shapeTable.add(Name("Sphere"), 1);
            shapeTable.add(Name("Cone"), 2);
            shapeTable.add(Name("Cylinder"), 3);
        }
        Object016c7020 &flagsTable = flagsNames0581cbb0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("NoTick"), 1, 0, 0);
            flagsTable.set(Name("GenerateEvent"), 2, 0, 0);
            flagsTable.set(Name("FallOff"), 3, 0, 0);
            flagsTable.set(Name("Enter1Leave0"), 4, 0, 0);
            flagsTable.set(Name("CountDown"), 5, 0, 0);
            flagsTable.set(Name("DebugShape"), 6, 0, 0);
            flagsTable.set(Name("DebugLineToObj"), 7, 0, 0);
        }
        Object016c7020 &purposeTable = purposeNames0581ccd8();
        if (purposeTable.size() == 0)
            purposeTable.set(Name("Barrier"), 0, 0, 0);
        field.setNamed(0x0, 0x0, &shapeTable, Name("Shape", false), 0x4f4, 16);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x4f8, 16);
        fields.push(field);
        field.set(0x9, 0x0, Name("Color", false), noTypeName(), 0x4fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Angle", false), noTypeName(), 0x504, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("InnerClip", false), noTypeName(), 0x508, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("Transparency", false), noTypeName(), 0x50c, 16);
        fields.push(field);
        field.set(0x7, 0x0, Name("FalloffScale", false), noTypeName(), 0x520, 16);
        fields.push(field);
        field.set(0x7, 0x0, Name("FalloffPosition", false), noTypeName(), 0x530, 16);
        fields.push(field);
        field.set(0xa, 0x0, Name("Filter", false), noTypeName(), 0x540, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("EntityAngle", false), noTypeName(), 0x510, 16);
        fields.push(field);
        field.set(0xa, 0x0, Name("OnEnter", false), noTypeName(), 0x544);
        fields.push(field);
        field.set(0xa, 0x0, Name("OnLeave", false), noTypeName(), 0x548);
        fields.push(field);
        field.set(0xa, 0x0, Name("Tag", false), noTypeName(), 0x54c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &purposeTable, Name("Purpose", false), 0x550);
        fields.push(field);
        field.set(0x0, 0x0, Name("CountDown", false), noTypeName(), 0x554);
        fields.push(field);
        field.set(0x1, 0x3, Name("NumHit", false), noTypeName(), 0x558);
        fields.push(field);
        field.set(0x4, 0x2, Name("volumeBias", false), noTypeName(), 0x578);
        fields.push(field);
        fields.lock.unlock();
        D_581cb60 = FUN_00cbb0e0(D_5945a38, volumeName(), entityName().index, 0x580, &fields, 0x100,
                                 FUN_0083da00, FUN_0083dca0, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 2758/2771 in the wide mini (r80/run80.sh, before and after D115): the guarded Object016c72e0
// statics' four leas (destructor, dso handle, vtable, object) come destructor first here, last in
// the base (0x841719 to 0x84172e); FUN_009f5f50 has the same static and the base's order.
/* derived name: the registrations of "VolumeManager" and "Volume", in this order */
void FUN_00840f90()
{
    registerVolumeManager();
    registerVolume();
}
