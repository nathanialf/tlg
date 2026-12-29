/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_jsdesc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_constantbuffer.h"
#include "tlg_game_element013742e0.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_registry00cb8240.h"
#include "tlg_game_shared.h"

/* derived names: the object the pointer at 0x5835fb0 holds
 * (leaf_00df2f80.cpp): the device at +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

extern Type00503fb0 *D_581fa40; /* derived name: the water target's class (leaf_008f3510.cpp) */

/* derived name: the function that gives a point of a water target's surface (leaf_0136afd0.cpp) */
extern SurfacePoint013742e0 D_57adf60;

/* derived name: the water targets there are added to a list with their
 * surface's function, but for those whose first held object has no flag set
 * or one of the two of 0x60; the list's count */
int FUN_00900dc0(Array01343a80<Element013742e0> *list)
{
    Array01343a80<Object016b9108 *> objects;
    FUN_00cb8240(D_581fa40, &objects);
    const unsigned count = objects.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016b9108 *object = objects.at(i);
        Object016b06b0 *target =
            object->isKindOf(D_581fa40) ? static_cast<Object016b06b0 *>(object) : 0;
        const Object016b54b8 *first = target->first();
        if (first && (first->unknown5c == 0 || (first->unknown5c & 0x60)))
            continue;
        const Element013742e0 element = {Ref00503fb0<Object016b06b0>(target), &D_57adf60};
        list->push(element);
    }
    return list->size();
}

/* derived names: the class whose vtable is at 0x16b0a98
 * (config/vtables.derived.base.txt, stored by its constructor FUN_009010e0
 * and its destructor), over Object016cc398: the 16 bytes at +0x80 and the
 * buffer at +0x90 cleared by the constructor (slot 5 makes it), two lists
 * at +0xa0, one of them current */
class Object016b0a98 : public Object016cc398 /* derived name */
{
  public:
    /* inlined in the creator (0x9011e8 to 0x901295): the base's constructor out of line
     * (0xca3bd0), the vptr, the 16 bytes at +0x80 and the buffer cleared, the two lists, then
     * the current list's index */
    Object016b0a98(const Name &name) : Object016cc398(name)
    {
        current78 = 0;
    }

    virtual ~Object016b0a98();
    /* slots 5, 6 and 11 (Object016cc398's); 7 to 10 are its empty bodies */
    virtual bool slot5();  /* FUN_009016e0 */
    virtual void slot6();  /* FUN_00901750, not traced */
    virtual void slot11(); /* FUN_00903790 */

  private:
    /* +0x78: which list of the two is current, flipped by slot 11 by
     * compare-and-swap; volatile: other threads read it while it is
     * flipped (the base reads it again for the exchange after reading it
     * for the next value: `mov edx, [rbx+0x78]; ...; mov ecx, [rsi]`) */
    volatile int current78;
    u8 unknown7c[0x4];
    ConstantBuffer00901550<16> constants80; /* +0x80 */
    u8 unknown98[0x8];
    /* +0xa0: two locked arrays (each 0x18 bytes, its lock word zero from
     * the constructor: `mov dword [r15+0xb4], 0`), destroyed last to first
     * (the first's address taken before the second's destructor is called:
     * `lea r14, [rbx+0xa0]` at 0x9015ac) */
    Array01343a80<Element013742e0> listsa0[2];
};

/* derived names: the complete destructor: the shared object dropped while
 * the object at 0x5835fb0 is there, then the members in reverse (the two
 * lists, the shared object's holder again) and Object016cc398's body
 * inline. FUN_009016c0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016b0a98::~Object016b0a98()
{
    if (D_5835fb0)
        constants80.buffer.reset();
}

/* derived names: slot 5 of the vtable at 0x16b0a98: while the object at
 * 0x5835fb0 is there, its device (read first) makes the 16-byte buffer at +0x90 (the
 * description set field by field on the stack: (16, 0, 4, 0) one aligned
 * vector, then the last eight bytes zero); true */
bool Object016b0a98::slot5()
{
    if (D_5835fb0) {
        JsDevice *device = D_5835fb0->unknown2c8;
        JsBufferDesc desc;
        desc.ByteWidth = 16;
        desc.Usage = JS_USAGE_DEFAULT;
        desc.BindFlags = 4;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        FUN_012ff2f0(device, &desc, 0, &constants80.buffer);
    }
    return true;
}

/* derived names: slot 11 of the vtable at 0x16b0a98: the current list
 * emptied (the index read once for it), handed to FUN_00900dc0 (the index
 * read again), then the other list made current by compare-and-swap */
void Object016b0a98::slot11()
{
    listsa0[current78].clear();
    FUN_00900dc0(&listsa0[current78]);
    const int next = current78 ^ 1;
    int old;
    do
        old = current78;
    while (compareAndSwap(const_cast<int *>(&current78), old, next) != old);
}

/* derived name: the type of Object016b0a98 (WetModifierGroup) */
extern Type00503fb0 *D_581fc58;

/* derived name: the creator of Object016b0a98, whose type registers as "WetModifierGroup"
 * (FUN_008f61f0 at 0x8fe525: 0xd0 bytes, parent ModifierGroup), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0xd0 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0x9011e1) and the
 * object constructed in place */
Object016b9108 *FUN_009010e0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0a98));
    D_59458a4.lock();
    D_59458a8 = D_581fc58;
    return new (memory) Object016b0a98(name);
}
