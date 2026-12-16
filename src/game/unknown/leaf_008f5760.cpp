/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cc398.h"

/* derived names: the class whose vtable is at 0x16b0968 (config/
 * vtables.base.txt, stored by its constructor FUN_008f55f0), over
 * Object016cc398, adding no field the destructor sees. Its type registers as "DarkDomeGroup"
 * (FUN_008f61f0 at 0x8ff8c5: 0x78 bytes, parent ModifierGroup, the class of Object016cc398) */
class Object016b0968 : public Object016cc398 /* derived name */
{
  public:
    /* inlined in the creator: the base's constructor out of line (0xca3bd0), then the vptr
     * (0x8f5721) */
    Object016b0968(const Name &name) : Object016cc398(name) {}

    virtual ~Object016b0968();
};

/* derived names: the complete destructor: the body is empty and the class
 * adds no field, so its own vptr store is dropped and the base's destructor
 * (tlg_game_object016cc398.h) is inlined, its vptr store first.
 * FUN_008f5830, slot 1, is the deleting one, holding the same body. The
 * destructor is the class's key function, so this file emits the vtable, and
 * with it the base's vtable and destructors (0xb225a0, 0xb22670). */
Object016b0968::~Object016b0968() {}

/* derived name: the type of Object016b0968 (DarkDomeGroup) */
extern Type00503fb0 *D_581fad0;

/* derived name: the creator of Object016b0968 (DarkDomeGroup), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x78 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0x8f5707) and the
 * object constructed in place */
Object016b9108 *FUN_008f55f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0968));
    D_59458a4.lock();
    D_59458a8 = D_581fad0;
    return new (memory) Object016b0968(name);
}
