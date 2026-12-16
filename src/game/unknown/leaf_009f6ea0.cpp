/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_009f6ce0.cpp, leaf_009f6e90.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_009f6ce0(void *, const Name &name);
void FUN_009f6e90(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AttachingProjectileExt */
extern Type00503fb0 *D_5823930; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca858 (guard 0x57ca850), 0x5823ae0 (guard 0x5823ad8), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &sceneRootName() /* derived name */
{
    static Name D_57ca858("SceneRoot", false);
    return D_57ca858;
}

inline const Name &attachingProjectileExtName() /* derived name */
{
    static Name D_5823ae0("AttachingProjectileExt", false);
    return D_5823ae0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "flag": guarded static slot tables (0x58239b8, guard 0x58239b0; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagNames058239b8() /* derived name */
{
    static Object016c7020 D_58239b8;
    return D_58239b8;
}

/* derived names: the registration of the class "AttachingProjectileExt" under "EntityExt" (0x90 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flag" at +0x34 (kind 0x1, its table filled first when it is empty: "Disable" bit 0, "NoAutoExit"
 * bit 1, "NoAutoDelete" bit 2, "Scripted" bit 3, "Unused" bit 4, "Busy_LookAt" bit 5, "Busy_Hold"
 * bit 6, "Busy_Pull" bit 7, "DebugDisplay" bit 8); "attachingSpeedThreshold" at +0x38 (kind 0x4);
 * "raycastOffset" at +0x3c (kind 0x4); "raycastScale_Physics" at +0x40 (kind 0x4);
 * "raycastScale_SkinMesh" at +0x44 (kind 0x4); "attachDef" at +0x48 (kind 0xc, flags 0x14);
 * "attachOffset" at +0x50 (kind 0x7); "dragLocalOffset" at +0x60 (kind 0x7); "dragScale" at +0x70
 * (kind 0x4); "dragLinear" at +0x74 (kind 0x4); "dragSquare" at +0x78 (kind 0x4); then the
 * registry's entry (0x9f86db) */
// NONMATCHING: module only: 1384/1387 in the wide mini with leaf_00d0c810.cpp, 6626 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_009f6ea0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5823930) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &names = flagNames058239b8();
        if (names.size() == 0) {
            names.set(Name("Disable"), 0, 0, 0);
            names.set(Name("NoAutoExit"), 1, 0, 0);
            names.set(Name("NoAutoDelete"), 2, 0, 0);
            names.set(Name("Scripted"), 3, 1, 2);
            names.set(Name("Unused"), 4, 1, 0);
            names.set(Name("Busy_LookAt"), 5, 1, 0);
            names.set(Name("Busy_Hold"), 6, 1, 0);
            names.set(Name("Busy_Pull"), 7, 1, 0);
            names.set(Name("DebugDisplay"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x0, &names, Name("flag", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("attachingSpeedThreshold", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastOffset", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastScale_Physics", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastScale_SkinMesh", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0xc, 0x14, Name("attachDef", false), sceneRootName(), 0x48);
        fields.push(field);
        field.set(0x7, 0x0, Name("attachOffset", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("dragLocalOffset", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("dragScale", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("dragLinear", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("dragSquare", false), noTypeName(), 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_5823930 = FUN_00cbb0e0(D_5945a38, attachingProjectileExtName(), entityExtName().index,
                                 0x90, &fields, flags, create ? create : FUN_009f6ce0,
                                 destroy ? destroy : FUN_009f6e90, 0, 0);
    }
    D_16dc090 = saved;
}
