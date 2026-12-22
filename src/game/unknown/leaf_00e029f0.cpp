/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e02850.cpp, leaf_00e029e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e02850(void *, const Name &name);
void FUN_00e029e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationCondSet */
extern Type00503fb0 *D_598c820; /* derived name */

/* derived names: guarded name statics (0x598c998 (guard 0x598c990), 0x598c988 (guard 0x598c980)), each registered with Name's destructor 0x1331800 */
inline const Name &animationCondSetName() /* derived name */
{
    static Name D_598c998("AnimationCondSet", false);
    return D_598c998;
}

inline const Name &animationCondExprName() /* derived name */
{
    static Name D_598c988("AnimationCondExpr", false);
    return D_598c988;
}

/* derived names: the registration of the class "AnimationCondSet" under "AnimationCondExpr" (0x48 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * ; then the registry's entry (0xe02cb2) */
void FUN_00e029f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c820) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        fields.lock.unlock();
        D_598c820 = FUN_00cbb0e0(D_5945a38, animationCondSetName(), animationCondExprName().index,
                                 0x48, &fields, flags, create ? create : FUN_00e02850,
                                 destroy ? destroy : FUN_00e029e0, 0, 0);
    }
    D_16dc090 = saved;
}
