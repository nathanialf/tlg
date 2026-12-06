/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c2ce0.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_device_thunk.h"

/* derived name: the pair of tables of Object016c2ce0 (the first, the type its
 * creator FUN_012710a0 takes) and of the class below (the second, FUN_01274f20's) */
extern Tables00c1ac70 D_5ad7e98;

/* derived names: the class whose vtable is at 0x16c2d18
 * (config/vtables.derived.base.txt, stored by FUN_01274f20 FUN_01275420), over
 * Base016b4560 (its creator FUN_01274f20 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_01275750, slot 1, is the deleting destructor. */
class Object016c2d18 : public Base016b4560 /* derived name */
{
  public:
    Object016c2d18(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c2d18();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_01275080 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

/* derived names: slot 5, the object of Object016c2ce0's type made for the
 * context's component once under this object's name, as FUN_00fc5680 does
 * for Object016c0180 (leaf_00fc5a20.cpp): looked up in the component's
 * array, else made and entered there and given the array, this object, the
 * context's group and the component; then run with an 'XAAS' context
 * (FUN_01271940). */
void Object016c2d18::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c2ce0 *object = static_cast<Object016c2ce0 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c2ce0 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ad7e98.first)));
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->maker = this;
            object->held.set(group);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        object->FUN_01271940(context);
}

/* derived name: the complete destructor: every object of Object016c2ce0's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first (the count
 * read again after each removal, `dec dword [rbx+0xc8]`); the table is
 * read before the array is made (its load comes before the stores of the
 * array's index and lock word); then the base's destructor, inlined. */
Object016c2d18::~Object016c2d18()
{
    Registry00cb8240 *registry = D_5ad7e98.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c2ce0 *object = static_cast<Object016c2ce0 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner);
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
