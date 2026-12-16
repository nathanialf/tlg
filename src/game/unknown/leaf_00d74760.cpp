/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d745a0.cpp, leaf_00d74750.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d745a0(void *, const Name &name);
void FUN_00d74750(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of WindSendExt */
extern Type00503fb0 *D_598a010; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca8a8 (guard 0x57ca8a0), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &windSendExtName() /* derived name */
{
    static Name D_57ca8a8("WindSendExt", false);
    return D_57ca8a8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "Flags": guarded static slot tables (0x598a1c8, guard 0x598a1c0; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagsNames0598a1c8() /* derived name */
{
    static Object016c7020 D_598a1c8;
    return D_598a1c8;
}

/* derived names: the registration of the class "WindSendExt" under "EntityExt" (0xc0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "Flags" at +0x40 (kind 0x1, on the table flagsNames); "Pos" at +0x50 (kind 0x7); "Vel" at +0x60
 * (kind 0x7, flags 0x3); "Radius" at +0x70 (kind 0x4); "Radius2" at +0x74 (kind 0x4); "Force" at
 * +0x78 (kind 0x4); "Turbulence" at +0x7c (kind 0x4); "Blood" at +0x80 (kind 0x4); "BloodTime" at
 * +0x8c (kind 0x4); "Dirty" at +0x84 (kind 0x4); "DirtyTime" at +0x90 (kind 0x4); "Water" at +0x88
 * (kind 0x4); then the registry's entry (0xd7634d) */
// NONMATCHING: module only: 1594/1597 in the wide mini with leaf_00d0c810.cpp, 7570 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00d74760(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_598a010) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0598a1c8();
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
            flagsTable.set(Name("Disabled"), 11, 0, 0);
            flagsTable.set(Name("SetAndClear"), 12, 0, 0);
            flagsTable.set(Name("ShowDebug"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x40);
        fields.push(field);
        field.set(0x7, 0x0, Name("Pos", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x3, Name("Vel", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("Radius", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("Radius2", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("Force", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("Turbulence", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Blood", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("BloodTime", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dirty", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("DirtyTime", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("Water", false), noTypeName(), 0x88);
        fields.push(field);
        fields.lock.unlock();
        D_598a010 =
            FUN_00cbb0e0(D_5945a38, windSendExtName(), entityExtName().index, 0xc0, &fields, flags,
                         create ? create : FUN_00d745a0, destroy ? destroy : FUN_00d74750, 0, 0);
    }
    D_16dc090 = saved;
}
