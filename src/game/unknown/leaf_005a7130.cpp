/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ab930.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_registertype.h"

/* the record of AnimationBoneLookAhead3's type (registered at 0x5a738c:
 * 0x1108 bytes), left by the creator for Object016b9108's constructor (`mov
 * rax, [0x57fcc40]; mov [0x59458a8], rax` before the constructor's call) */
extern Type00503fb0 *D_57fcc40; /* derived name */

/* derived name: the creator of Object016ab930, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x1108 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place, its
 * constructor in line: each of the five arrays reads the thread's heap again
 * for its owner's index and frees its lock word (0x5a6f90 to 0x5a70a3). */
Object016b9108 *FUN_005a6e70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ab930));
    D_59458a4.lock();
    D_59458a8 = D_57fcc40;
    return new (memory) Object016ab930(name);
}

/* derived names: a deleter. FUN_005a7130 passes its address (lea at 0x5a735c)
 * to the type registry FUN_00cbb0e0 as the 8th argument, beside the factory
 * FUN_005a6e70 (the 7th, lea at 0x5a7333, which allocates a 0x1108-byte
 * object). It deletes the object through its virtual destructor (slot 1, the
 * deleting one), null skipped. The parameter is the root of the registered
 * classes: the constructor chain of the factory's object (FUN_00cb6310) ends
 * in FUN_00cb6310, which stores the vtable 0x16b9108 (slot 0 the destructor
 * 0xcb65f0, which stores it again); the registry's own pointer type is not
 * traced. */
class Object00cb65f0 /* derived name */
{
  public:
    virtual ~Object00cb65f0();
};

void FUN_005a7120(Object00cb65f0 *object) /* derived name */
{
    delete object;
}

/* derived names: the guarded static of the class's name (0x57db1d8, its guard
 * at 0x57db1d0), registered with Name's destructor 0x1331800 */
inline const Name &animationBoneLookAhead3Name() /* derived name */
{
    static Name D_57db1d8("AnimationBoneLookAhead3", false);
    return D_57db1d8;
}

/* derived names: the registration of the class "AnimationBoneLookAhead3"
 * under "Object" (0x1108 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no
 * field (the local array locked and given back empty), then the registry's
 * entry (0x5a738c). The same function as FUN_00e01820 for
 * its own class: the creator (0x5a7333) and the deleter (0x5a735c) are the
 * ones handed over when the caller gives none, and the three stand one
 * behind the other, 0x5a6e70 to 0x5a74b2 */
void FUN_005a7130(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57fcc40) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57fcc40 =
            registerRootType(D_5945a38, animationBoneLookAhead3Name(), 0x1108, &fields, flags,
                             create ? create : FUN_005a6e70, destroy ? destroy : FUN_005a7120);
    }
    D_16dc090 = saved;
}
