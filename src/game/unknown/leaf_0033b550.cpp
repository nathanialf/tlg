/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0033b3f0.cpp, leaf_0033b540.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0033b3f0(void *, const Name &name);
void FUN_0033b540(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorAreaInfo */
extern Type00503fb0 *D_57ce1c0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ce340 (guard 0x57ce338)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &condorAreaInfoName() /* derived name */
{
    static Name D_57ce340("CondorAreaInfo", false);
    return D_57ce340;
}

/* derived names: the named values of "debugDisp", "debugExec": guarded static tables (0x57ce1e8, guard 0x57ce1e0, vtable 0x16c7020; 0x57ce310, guard 0x57ce308, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugDispNames057ce1e8() /* derived name */
{
    static Object016c7020 D_57ce1e8;
    return D_57ce1e8;
}

inline Object016c72e0 &debugExecNames057ce310() /* derived name */
{
    static Object016c72e0 D_57ce310;
    return D_57ce310;
}

/* derived names: the registration of the class "CondorAreaInfo" under "Object" (0x460 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "cellSize" at +0x430 (kind 0x1); "srchRadius" at +0x434 (kind 0x4); "updateTileMax" at +0x438
 * (kind 0x1); "updateCellMax" at +0x444 (kind 0x1); "safeThr" at +0x448 (kind 0x4); "debugDisp" at
 * +0x454 (kind 0x1, on the table debugDispNames); "debugExec" at +0x450 (kind 0x0, on the table
 * debugExecNames); then the registry's entry (0x33c5ce) */
// NONMATCHING: module only: 962/965 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134a310.cpp, 4642 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_0033b550(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57ce1c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x0, Name("cellSize", false), noTypeName(), 0x430);
        fields.push(field);
        field.set(0x4, 0x0, Name("srchRadius", false), noTypeName(), 0x434);
        fields.push(field);
        field.set(0x1, 0x0, Name("updateTileMax", false), noTypeName(), 0x438);
        fields.push(field);
        field.set(0x1, 0x0, Name("updateCellMax", false), noTypeName(), 0x444);
        fields.push(field);
        field.set(0x4, 0x0, Name("safeThr", false), noTypeName(), 0x448);
        fields.push(field);
        Object016c7020 &debugDispTable = debugDispNames057ce1e8();
        if (debugDispTable.size() == 0) {
            debugDispTable.set(Name("Tile"), 0, 0, 0);
            debugDispTable.set(Name("SpaceRadius"), 1, 0, 0);
            debugDispTable.set(Name("WallInfo"), 2, 0, 0);
            debugDispTable.set(Name("ShowIndex"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugDispTable, Name("debugDisp", false), 0x454);
        fields.push(field);
        Object016c72e0 &debugExecTable = debugExecNames057ce310();
        if (debugExecTable.size() == 0) {
            debugExecTable.add(Name("None"), 0);
            debugExecTable.add(Name("Refresh"), 1);
        }
        field.setNamed(0x0, 0x0, &debugExecTable, Name("debugExec", false), 0x450);
        fields.push(field);
        fields.lock.unlock();
        D_57ce1c0 =
            FUN_00cbb0e0(D_5945a38, condorAreaInfoName(), D_5949950[0].index, 0x460, &fields, flags,
                         create ? create : FUN_0033b3f0, destroy ? destroy : FUN_0033b540, 0, 0);
    }
    D_16dc090 = saved;
}
