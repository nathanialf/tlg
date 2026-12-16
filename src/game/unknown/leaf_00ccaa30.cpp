/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016ba190.h"

/* derived names: the class whose vtable is at 0x16d18b0
 * (config/vtables.derived.base.txt, stored by FUN_00ccaa30), over
 * Object016ba190: ParticleRenderExt (regs FUN_00cbf840 0xcc598b: 0x120
 * bytes, parent RenderExt; "sortID" at +0xfc and "lightingOp" at +0x100
 * registered). Its members start in the base's tail at +0xf8. Its
 * destructors are the shared empty ones (slots 0 and 1: 0x81b370, 0x81b380,
 * leaf_0081b370.cpp). */
class Object016d18b0 : public Object016ba190 /* derived name */
{
  public:
    /* inlined in the creator (0xccab44..0xccab7e): the base's constructor out
     * of line, the vptr, then the members */
    Object016d18b0(const Name &name)
        : Object016ba190(name), unknownf8(-1), sortID(-1.0f), lightingOp(0), unknown104(-1),
          unknown110(0), unknown118(0)
    {
    }

    virtual ~Object016d18b0();

  private:
    int unknownf8;      /* +0xf8: -1 from the constructor; not traced */
    float sortID;       /* +0xfc */
    u32 lightingOp;     /* +0x100 */
    int unknown104;     /* +0x104: -1 from the constructor; not traced */
    u8 unknown108[0x8]; /* +0x108: not set by the constructor */
    /* +0x110, +0x118: null from the constructor, one 16-byte integer store
     * (0xccab7e); not traced */
    void *unknown110;
    void *unknown118;
};

/* derived name: the type of Object016d18b0 (ParticleRenderExt) */
extern Type00503fb0 *D_5945a80;

/* derived name: the creator of Object016d18b0 (ParticleRenderExt), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x120 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xccab31)
 * and the object constructed in place: Object016ba190's constructor (0xd23490) out of line, the
 * rest inlined */
Object016b9108 *FUN_00ccaa30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d18b0));
    D_59458a4.lock();
    D_59458a8 = D_5945a80;
    return new (memory) Object016d18b0(name);
}
