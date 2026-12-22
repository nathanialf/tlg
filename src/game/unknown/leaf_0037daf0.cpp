/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0037d990.cpp, leaf_0037dae0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0037d990(void *, const Name &name);
void FUN_0037dae0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorEdgePathFindExt */
extern Type00503fb0 *D_57d0ac0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d0d48 (guard 0x57d0d40),
 * 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &condorEdgePathFindExtName() /* derived name */
{
    static Name D_57d0d48("CondorEdgePathFindExt", false);
    return D_57d0d48;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "dbgFlag" and "dispFlag": guarded static slot tables (0x57d0af8,
 * guard 0x57d0af0; 0x57d0c20, guard 0x57d0c18; vtable 0x16c7020, their destructor 0x1331ee0
 * registered with __cxa_atexit) */
inline Object016c7020 &dbgFlagNames057d0af8() /* derived name */
{
    static Object016c7020 D_57d0af8;
    return D_57d0af8;
}

inline Object016c7020 &dispFlagNames057d0c20() /* derived name */
{
    static Object016c7020 D_57d0c20;
    return D_57d0c20;
}

/* derived names: the registration of the class "CondorEdgePathFindExt" under "EntityExt" (0x210
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "mode" at +0x150 (kind 0); "dbgFlag" at +0x168 (kind 1, its table filled
 * first when it is empty: "Refresh" bit 0, 0x37df12); "dispFlag" at +0x16c (kind 1, its table:
 * "Path", "Find", "Pillar" bits 0 to 2, 0x37e182..0x37e276); then the registry's entry (0x37e4fb) */
// NONMATCHING: module only: 234/627 in the wide mini with leaf_00d0c810.cpp, 2946 bytes for the
// base's 2978: the three-set reload of the three-field registrations (the record's old name
// indices read again after the lock inc at the first two sets: leaf_00ced910.cpp) and the
// family's post-RA residual
void FUN_0037daf0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d0ac0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("mode", false), noTypeName(), 0x150);
        fields.push(field);
        Object016c7020 &dbgNames = dbgFlagNames057d0af8();
        if (dbgNames.size() == 0)
            dbgNames.set(Name("Refresh"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &dbgNames, Name("dbgFlag", false), 0x168);
        fields.push(field);
        Object016c7020 &dispNames = dispFlagNames057d0c20();
        if (dispNames.size() == 0) {
            dispNames.set(Name("Path"), 0, 0, 0);
            dispNames.set(Name("Find"), 1, 0, 0);
            dispNames.set(Name("Pillar"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispNames, Name("dispFlag", false), 0x16c);
        fields.push(field);
        fields.lock.unlock();
        D_57d0ac0 = FUN_00cbb0e0(D_5945a38, condorEdgePathFindExtName(), entityExtName().index,
                                 0x210, &fields, flags, create ? create : FUN_0037d990,
                                 destroy ? destroy : FUN_0037dae0, 0, 0);
    }
    D_16dc090 = saved;
}
