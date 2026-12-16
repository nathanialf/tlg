/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ba190.h"

/* derived names: the class whose vtable is at 0x16d2ed0
 * (config/vtables.derived.base.txt, stored by FUN_00e82bb0), over
 * Object016ba190 with nothing of its own: EmitterRenderable (regs
 * FUN_00cbf840 0xcc51e5: 0x100 bytes, parent RenderExt). Its destructors are
 * the shared empty ones (slots 0 and 1: 0x81b370, 0x81b380,
 * leaf_0081b370.cpp). */
class Object016d2ed0 : public Object016ba190 /* derived name */
{
  public:
    /* inlined in the creator (0xe82cc4..0xe82cdb): the base's constructor
     * out of line, the vptr, the root's bit 0, the layer 5 and bits 0 and 9
     * of the flags */
    Object016d2ed0(const Name &name) : Object016ba190(name)
    {
        flags16 |= 1;
        layer = 5;
        renderableFlags |= 0x201;
    }

    virtual ~Object016d2ed0();
};

/* derived name: the type of Object016d2ed0 (EmitterRenderable) */
extern Type00503fb0 *D_5a8d1e0;

/* derived name: the creator of Object016d2ed0 (EmitterRenderable), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x100 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xe82cb1)
 * and the object constructed in place: Object016ba190's constructor (0xd23490) out of line, the
 * rest inlined */
Object016b9108 *FUN_00e82bb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2ed0));
    D_59458a4.lock();
    D_59458a8 = D_5a8d1e0;
    return new (memory) Object016d2ed0(name);
}
