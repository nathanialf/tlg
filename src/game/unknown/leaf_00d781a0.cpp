/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bab60.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (FUN_00d77fc0, not yet written, leaf_00d78190.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d77fc0(void *, const Name &name);
void FUN_00d78190(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of WindType */
extern Type00503fb0 *D_598a050; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x598a328 (guard 0x598a320)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &windTypeName() /* derived name */
{
    static Name D_598a328("WindType", false);
    return D_598a328;
}

/* derived names: the registration of the class "WindType" under "Object" (0xa0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "intervalMin" at +0x24 (kind 0x4); "intervalMax" at +0x28 (kind 0x4); "intensity" at +0x2c (kind
 * 0x4); "turbulence" at +0x30 (kind 0x4); "falloffF" at +0x34 (kind 0x4); "falloffB" at +0x38 (kind
 * 0x4); "interpolation" at +0x3c (kind 0x4); "moveVector" at +0x70 (kind 0x7); "wave1scale" at
 * +0x40 (kind 0x4); "wave1cyclescale" at +0x44 (kind 0x5); "wave1scrollSpeed" at +0x4c (kind 0x5);
 * "wave2scale" at +0x54 (kind 0x4); "wave2cyclescale" at +0x58 (kind 0x5); "wave2scrollSpeed" at
 * +0x60 (kind 0x5); "wireColor" at +0x84 (kind 0x9); "graphPartition" at +0x98 (kind 0x5);
 * "graphSize" at +0x90 (kind 0x5); then the registry's entry (0xd79d76) */
void FUN_00d781a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a050) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("intervalMin", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("intervalMax", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("intensity", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("turbulence", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("falloffF", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("falloffB", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpolation", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x7, 0x0, Name("moveVector", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("wave1scale", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x5, 0x0, Name("wave1cyclescale", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x5, 0x0, Name("wave1scrollSpeed", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("wave2scale", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x5, 0x0, Name("wave2cyclescale", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x5, 0x0, Name("wave2scrollSpeed", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x9, 0x0, Name("wireColor", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x5, 0x0, Name("graphPartition", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x5, 0x0, Name("graphSize", false), noTypeName(), 0x90);
        fields.push(field);
        fields.lock.unlock();
        D_598a050 = FUN_00cbb0e0(D_5945a38, windTypeName(), D_5949950[0].index, 0xa0, &fields,
                                 flags, create ? create : FUN_00d77fc0,
                                 destroy ? destroy : FUN_00d78190, &D_57ac898, 0);
    }
    D_16dc090 = saved;
}
