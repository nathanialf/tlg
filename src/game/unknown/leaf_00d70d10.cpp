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
 * registry when its caller gives none (leaf_00d70ae0.cpp, leaf_00d70d00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d70ae0(void *, const Name &name);
void FUN_00d70d00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of WindRecvExt */
extern Type00503fb0 *D_598a008; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58343c8 (guard 0x58343c0), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &windRecvExtName() /* derived name */
{
    static Name D_58343c8("WindRecvExt", false);
    return D_58343c8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "flags": guarded static tables (0x598a078, guard 0x598a070, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0598a078() /* derived name */
{
    static Object016c7020 D_598a078;
    return D_598a078;
}

/* derived names: the registration of the class "WindRecvExt" under "EntityExt" (0xf0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "Flags" at +0x34 (kind 0x1, on the table flagsNames0598a078); "Pos" at +0x40 (kind 0x7); "Radius"
 * at +0x50 (kind 0x4); "RawDirection" at +0x70 (kind 0x7, flags 0x3); "Direction" at +0x60 (kind
 * 0x7, flags 0x3); "Strength" at +0x80 (kind 0x4, flags 0x3); "IgnoreList" at +0xb8 (kind 0xa,
 * flags 0x10000); "MaxStrength" at +0x84 (kind 0x4); "SelfWind" at +0xb0 (kind 0x4);
 * "WaterDepthSrc" at +0xd0 (kind 0xc, flags 0x2); "Force" at +0x88 (kind 0x4, flags 0x3);
 * "ForceInterp" at +0x8c (kind 0x5); "ForceScale" at +0x94 (kind 0x4); "ForceMax" at +0x98 (kind
 * 0x4); then the registry's entry (0xd72d97) */
void FUN_00d70d10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a008) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0598a078();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("RadialSB"), 0, 0, 0);
            flagsTable.set(Name("DirectiveSB"), 1, 0, 0);
            flagsTable.set(Name("HideSB"), 2, 0, 0);
            flagsTable.set(Name("PushSB"), 3, 0, 0);
            flagsTable.set(Name("PaintSB"), 4, 0, 0);
            flagsTable.set(Name("BristleSB"), 5, 0, 0);
            flagsTable.set(Name("GroomSB"), 6, 0, 0);
            flagsTable.set(Name("TypeGrass"), 7, 0, 0);
            flagsTable.set(Name("TypeFur"), 8, 0, 0);
            flagsTable.set(Name("TypeCharacter"), 9, 0, 0);
            flagsTable.set(Name("TypeEffect"), 10, 0, 0);
            flagsTable.set(Name("TypeWind"), 11, 0, 0);
            flagsTable.set(Name("TypeSelfWind"), 12, 0, 0);
            flagsTable.set(Name("Disabled"), 13, 0, 0);
            flagsTable.set(Name("NoTurbulence"), 14, 0, 0);
            flagsTable.set(Name("RefreshAlways"), 15, 0, 0);
            flagsTable.set(Name("UseForceControl"), 16, 0, 0);
            flagsTable.set(Name("SendEvent"), 17, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x34);
        fields.push(field);
        field.set(0x7, 0x0, Name("Pos", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("Radius", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x3, Name("RawDirection", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x3, Name("Direction", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x3, Name("Strength", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xa, 0x10000, Name("IgnoreList", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("MaxStrength", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("SelfWind", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x2, Name("WaterDepthSrc", false), D_5949950[0], 0xd0);
        fields.push(field);
        field.set(0x4, 0x3, Name("Force", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x5, 0x0, Name("ForceInterp", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ForceScale", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("ForceMax", false), noTypeName(), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_598a008 =
            FUN_00cbb0e0(D_5945a38, windRecvExtName(), entityExtName().index, 0xf0, &fields, flags,
                         create ? create : FUN_00d70ae0, destroy ? destroy : FUN_00d70d00, 0, 0);
    }
    D_16dc090 = saved;
}
