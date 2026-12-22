/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ccd940.cpp, leaf_00ccdab0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ccd940(void *, const Name &name);
void FUN_00ccdab0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintBallSocket */
extern Type00503fb0 *D_5945c58; /* derived name */

/* derived names: guarded name statics (0x5945c68 (guard 0x5945c60), 0x5945c78 (guard 0x5945c70)), each registered with Name's destructor 0x1331800 */
inline const Name &constraintBallSocketName() /* derived name */
{
    static Name D_5945c68("ConstraintBallSocket", false);
    return D_5945c68;
}

inline const Name &constraintPivotName() /* derived name */
{
    static Name D_5945c78("ConstraintPivot", false);
    return D_5945c78;
}

/* derived names: the registration of the class "ConstraintBallSocket" under "ConstraintPivot" (0x80 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * ; then the registry's entry (0xccdd82) */
void FUN_00ccdac0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945c58) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        fields.lock.unlock();
        D_5945c58 = FUN_00cbb0e0(D_5945a38, constraintBallSocketName(), constraintPivotName().index,
                                 0x80, &fields, flags, create ? create : FUN_00ccd940,
                                 destroy ? destroy : FUN_00ccdab0, 0, 0);
    }
    D_16dc090 = saved;
}
