/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_006e0af0.cpp, leaf_006e0b00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_006e0af0(void *, const Name &name);
void FUN_006e0b00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ControllerExt */
extern Type00503fb0 *D_5814df8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5814528 (guard 0x5814520),
 * 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &controllerExtName() /* derived name */
{
    static Name D_5814528("ControllerExt", false);
    return D_5814528;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "ControllerExt" under "EntityExt" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line,
 * as FUN_00d457d0): its fields, each set on one record and appended to a locked local array under
 * the array's lock: "controllerName" at +0x34 (kind 0xa, flags 0); "HasFocus" at +0x38 (kind 0x0,
 * flags 0x0); then the registry's entry (0x6e10c7) */
// NONMATCHING: module only: 391/410 in the wide mini, the family's post-RA residual only
// (round 1850F, leaf_007b1760.cpp)
void FUN_006e0b10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5814df8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0, Name("controllerName", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x0, 0, Name("HasFocus", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5814df8 = FUN_00cbb0e0(D_5945a38, controllerExtName(), entityExtName().index, 0x48,
                                 &fields, flags, create ? create : FUN_006e0af0,
                                 destroy ? destroy : FUN_006e0b00, 0, 0);
    }
    D_16dc090 = saved;
}
