/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bd558.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_registertype.h"

/* derived name: the root of the registered classes, as the registry's
 * deleters take it: the destructor 0xcb65f0 is the one in the slot 0 of the
 * vtable 0x16b9108, which the constructor chain of the creator's object ends
 * in (FUN_00cb6310); the registry's own pointer type is not traced */
class Object00cb65f0 /* derived name */
{
  public:
    virtual ~Object00cb65f0();
};

/* derived name: the creator of Object016bd558 (the creator shape: the first argument is
 * not used): its bytes allocated, the creation lock taken, the type's record
 * left, and the object constructed in place: the root's constructor
 * (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00e016b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bd558));
    D_59458a4.lock();
    D_59458a8 = D_598c810;
    return new (memory) Object016bd558(name);
}

/* derived names: the deleter: the object deleted through its virtual
 * destructor (slot 1, the deleting one), null skipped */
void FUN_00e01810(Object00cb65f0 *object) /* derived name */
{
    delete object;
}

/* derived names: guarded name statics (0x57fc330 (guard 0x57fc328)), each registered with Name's destructor 0x1331800 */
inline const Name &animationCondNodeName() /* derived name */
{
    static Name D_57fc330("AnimationCondNode", false);
    return D_57fc330;
}

/* derived names: the registration of the class "AnimationCondNode" under "Object" (0x28 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * no field (the local array locked and given back empty), then the registry's entry (0xe01a7c).
 * The creator (0xe01a23) and the deleter (0xe01a4c) are the ones handed to the registry when the
 * caller gives none; the three stand one behind the other, 0xe016b0 to 0xe01ba2, and no other
 * function names the first two */
void FUN_00e01820(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c810) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_598c810 =
            registerRootType(D_5945a38, animationCondNodeName(), 0x28, &fields, flags,
                             create ? create : FUN_00e016b0, destroy ? destroy : FUN_00e01810);
    }
    D_16dc090 = saved;
}
