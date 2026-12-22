/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b85c60.cpp, leaf_00b85dc0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b85c60(void *, const Name &name);
void FUN_00b85dc0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SnapshotSwitcher */
extern Type00503fb0 *D_5835f18;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5835f78 (guard 0x5835f70),
 * 0x5835f98 (guard 0x5835f90), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's
 * destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &poseSnapshotSetName() /* derived name */
{
    static Name D_5835f78("PoseSnapshotSet", false);
    return D_5835f78;
}

inline const Name &snapshotSwitcherName() /* derived name */
{
    static Name D_5835f98("SnapshotSwitcher", false);
    return D_5835f98;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "SnapshotSwitcher" under "EntityExt" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line,
 * as FUN_00d457d0): its fields, each set on one record and appended to a locked local array under
 * the array's lock: "switchTo" at +0x40 (kind 0xa, flags 0x10); "lastSs" at +0x44 (kind 0xa, flags
 * 0x13); "ssSet" at +0x38 (kind 0xc, flags 0x10); then the registry's entry (0xb86525) */
// NONMATCHING: module only: 443/496 in the wide mini: the family's post-RA residual
// (leaf_007b1760.cpp) and, as leaf_00ced910.cpp, the record's old name index read again after
// the reference raise at the first two of the three set() calls (`test rdi, rdi`), not at the
// third (round 1852F)
void FUN_00b85dd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835f18) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10, Name("switchTo", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x13, Name("lastSs", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0xc, 0x10, Name("ssSet", false), poseSnapshotSetName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5835f18 = FUN_00cbb0e0(D_5945a38, snapshotSwitcherName(), entityExtName().index, 0x48,
                                 &fields, flags, create ? create : FUN_00b85c60,
                                 destroy ? destroy : FUN_00b85dc0, 0, 0);
    }
    D_16dc090 = saved;
}
