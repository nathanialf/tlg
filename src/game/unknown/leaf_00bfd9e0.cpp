/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bfd7c0.cpp, leaf_00bfd9d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bfd7c0(void *, const Name &name);
void FUN_00bfd9d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CurveDataColor */
extern Type00503fb0 *D_58b6ff0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b70f0 (guard 0x58b70e8), 0x58b70a0 (guard 0x58b7098)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &curveDataColorName() /* derived name */
{
    static Name D_58b70f0("CurveDataColor", false);
    return D_58b70f0;
}

inline const Name &curveDataName() /* derived name */
{
    static Name D_58b70a0("CurveData", false);
    return D_58b70a0;
}

/* derived names: the registration of the class "CurveDataColor" under "CurveData" (0x80 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "values" at +0x50 (kind 0x9, flags 0x10001); "tangents" at +0x68 (kind 0x9, flags 0x10001); then
 * the registry's entry (0xbfdf97) */
void FUN_00bfd9e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6ff0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x9, 0x10001, Name("values", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x9, 0x10001, Name("tangents", false), noTypeName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_58b6ff0 = FUN_00cbb0e0(D_5945a38, curveDataColorName(), curveDataName().index, 0x80,
                                 &fields, flags, create ? create : FUN_00bfd7c0,
                                 destroy ? destroy : FUN_00bfd9d0, 0, 0);
    }
    D_16dc090 = saved;
}
