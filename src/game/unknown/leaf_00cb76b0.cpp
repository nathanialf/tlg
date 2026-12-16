/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cb168.h"

/* derived names: the class whose vtable is at 0x16d1800
 * (config/vtables.derived.base.txt, stored by FUN_00cb76b0): "ReferenceArray" (regs
 * FUN_00e10cd0 0xe159f8: 0x40 bytes, parent ObjectArrayBase, Object016cb168), nothing of its
 * own (its registered array at +0x28 is the base's). Its destructors are the base's bodies
 * (slots 0 and 1: 0x13ada50, 0x13adaf0). */
class Object016d1800 : public Object016cb168 /* derived name */
{
  public:
    /* inlined in the creator (0xcb77bd to 0xcb780b): the base's vptr, its array, then this
     * class's vptr */
    Object016d1800(const Name &name) : Object016cb168(name) {}

    virtual ~Object016d1800();
};

/* derived name: the type of Object016d1800 (ReferenceArray) */
extern Type00503fb0 *D_59459f0;

/* derived name: the creator of Object016d1800 (ReferenceArray), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x40 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xcb77b1)
 * and the object constructed in place: Object016b9108's constructor (0xcb6310) out of line,
 * the rest inlined */
Object016b9108 *FUN_00cb76b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d1800));
    D_59458a4.lock();
    D_59458a8 = D_59459f0;
    return new (memory) Object016d1800(name);
}
