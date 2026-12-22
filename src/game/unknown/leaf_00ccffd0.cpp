/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ccfe60.cpp, leaf_00ccffc0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ccfe60(void *, const Name &name);
void FUN_00ccffc0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintFixed */
extern Type00503fb0 *D_5945d10; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5945d20 (guard 0x5945d18), 0x5945c78 (guard 0x5945c70)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintFixedName() /* derived name */
{
    static Name D_5945d20("ConstraintFixed", false);
    return D_5945d20;
}

inline const Name &constraintPivotName() /* derived name */
{
    static Name D_5945c78("ConstraintPivot", false);
    return D_5945c78;
}

/* derived names: the registration of the class "ConstraintFixed" under "ConstraintPivot" (0xa0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "m_rotation0" at +0x80 (kind 0x7, flags 0x20, third word 1); "m_rotation1" at +0x90 (kind 0x7,
 * flags 0x20, third word 1); then the registry's entry (0xcd0587) */
void FUN_00ccffd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945d10) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x20, Name("m_rotation0", false), noTypeName(), 0x80, 1);
        fields.push(field);
        field.set(0x7, 0x20, Name("m_rotation1", false), noTypeName(), 0x90, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945d10 = FUN_00cbb0e0(D_5945a38, constraintFixedName(), constraintPivotName().index,
                                 0xa0, &fields, flags, create ? create : FUN_00ccfe60,
                                 destroy ? destroy : FUN_00ccffc0, 0, 0);
    }
    D_16dc090 = saved;
}
