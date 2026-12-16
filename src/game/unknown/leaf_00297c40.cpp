/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00297ae0.cpp, leaf_00297c30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00297ae0(void *, const Name &name);
void FUN_00297c30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2SurfaceAbstractExt */
extern Type00503fb0 *D_57caf68; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cb0a0 (guard 0x57cb098), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2SurfaceAbstractExtName() /* derived name */
{
    static Name D_57cb0a0("Ai2SurfaceAbstractExt", false);
    return D_57cb0a0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "flags": guarded static slot tables (0x57caf78, guard 0x57caf70; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagsNames057caf78() /* derived name */
{
    static Object016c7020 D_57caf78;
    return D_57caf78;
}

/* derived names: the registration of the class "Ai2SurfaceAbstractExt" under "EntityExt" (0x3b0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "assetName" at +0x34 (kind 0xa); "heightNavMeshName" at +0x38 (kind 0xa); "widthNavMeshName" at
 * +0x3c (kind 0xa); "maxDistance" at +0x40 (kind 0x4); "maxWith" at +0x44 (kind 0x4);
 * "ceilDistance" at +0x48 (kind 0x4); "ceilStartHeight" at +0x4c (kind 0x4); "heightExtent" at
 * +0x50 (kind 0x7); "widthExtent" at +0x60 (kind 0x7); "floorHeightInterval" at +0x70 (kind 0x4);
 * "ceilHeightInterval" at +0x74 (kind 0x4); "widthInterval" at +0x78 (kind 0x4); "gearStride" at
 * +0x7c (kind 0x4); "flags" at +0x80 (kind 0x1, on the table flagsNames); "widthGearThresholds" at
 * +0x88 (kind 0x4, flags 0x10000); "ceilHeightGearThresholds" at +0xa0 (kind 0x4, flags 0x10000);
 * "floorMinMaxGapGearThresholds" at +0xb8 (kind 0x4, flags 0x10000);
 * "floorGradientUpGearThresholds" at +0xd0 (kind 0x4, flags 0x10000);
 * "floorGradientDownGearThresholds" at +0xe8 (kind 0x4, flags 0x10000); "frontExtension" at +0x1f4
 * (kind 0x4); "backExtension" at +0x1f8 (kind 0x4); "currentMinWidth" at +0x100 (kind 0x4, flags
 * 0x12); "currentMaxWidth" at +0x104 (kind 0x4, flags 0x12); "currentMinCeilHeight" at +0x108 (kind
 * 0x4, flags 0x12); "currentMaxCeilHeight" at +0x10c (kind 0x4, flags 0x12); "isReady" at +0x110
 * (kind 0x0, flags 0x12); "basePath" at +0x118 (kind 0x7, flags 0x10012); "floorHeights" at +0x148
 * (kind 0x4, flags 0x10012); "validFloorHeights" at +0x160 (kind 0x4, flags 0x10012); "ceilHeights"
 * at +0x178 (kind 0x4, flags 0x10012); "rightMargins" at +0x190 (kind 0x4, flags 0x10012);
 * "leftMargins" at +0x1a8 (kind 0x4, flags 0x10012); "widths" at +0x1c0 (kind 0x4, flags 0x10012);
 * "gearLimits" at +0x1d8 (kind 0x4, flags 0x10012); "distance" at +0x1f0 (kind 0x4, flags 0x12);
 * "publicData" at +0x238 (kind 0xc, flags 0x12); then the registry's entry (0x29b809) */
// NONMATCHING: module only: 3238/3241 in the wide mini with leaf_00d0c810.cpp, 15730 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00297c40()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57caf68) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("assetName", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("heightNavMeshName", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("widthNavMeshName", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxDistance", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxWith", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("ceilDistance", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("ceilStartHeight", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x7, 0x0, Name("heightExtent", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("widthExtent", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("floorHeightInterval", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("ceilHeightInterval", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("widthInterval", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("gearStride", false), noTypeName(), 0x7c);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames057caf78();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("FloorHeight"), 0, 0, 0);
            flagsTable.set(Name("CeilHeight"), 1, 0, 0);
            flagsTable.set(Name("Width"), 2, 0, 0);
            flagsTable.set(Name("GearLimit"), 3, 0, 0);
            flagsTable.set(Name("FitPathToNavMesh"), 4, 0, 0);
            flagsTable.set(Name("ManualUpdate"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x80);
        fields.push(field);
        field.set(0x4, 0x10000, Name("widthGearThresholds", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x10000, Name("ceilHeightGearThresholds", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x10000, Name("floorMinMaxGapGearThresholds", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x10000, Name("floorGradientUpGearThresholds", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x10000, Name("floorGradientDownGearThresholds", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x4, 0x0, Name("frontExtension", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("backExtension", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x4, 0x12, Name("currentMinWidth", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x12, Name("currentMaxWidth", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x4, 0x12, Name("currentMinCeilHeight", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x12, Name("currentMaxCeilHeight", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x0, 0x12, Name("isReady", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x7, 0x10012, Name("basePath", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x10012, Name("floorHeights", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x4, 0x10012, Name("validFloorHeights", false), noTypeName(), 0x160);
        fields.push(field);
        field.set(0x4, 0x10012, Name("ceilHeights", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x4, 0x10012, Name("rightMargins", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x4, 0x10012, Name("leftMargins", false), noTypeName(), 0x1a8);
        fields.push(field);
        field.set(0x4, 0x10012, Name("widths", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x10012, Name("gearLimits", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x12, Name("distance", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0xc, 0x12, Name("publicData", false), ai2SurfaceAbstractExtName(), 0x238);
        fields.push(field);
        fields.lock.unlock();
        D_57caf68 = FUN_00cbb0e0(D_5945a38, ai2SurfaceAbstractExtName(), entityExtName().index,
                                 0x3b0, &fields, 0x100, FUN_00297ae0, FUN_00297c30, 0, 0);
    }
    D_16dc090 = saved;
}
