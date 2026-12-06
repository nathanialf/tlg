/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c1740.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_device_thunk.h"

/* derived name: the pair of tables of Object016c1740 (the first, the type its
 * creator FUN_0114d9d0 takes) and of the class below (the second, FUN_01161690's) */
extern Tables00c1ac70 D_5ad40d8;

/* derived names: the class whose vtable is at 0x16c1778
 * (config/vtables.derived.base.txt, stored by FUN_01161690 FUN_01161b90), over
 * Base016b4560 (its creator FUN_01161690 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_01161ec0, slot 1, is the deleting destructor. */
class Object016c1778 : public Base016b4560 /* derived name */
{
  public:
    Object016c1778(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c1778();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_011617f0 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

/* derived names: slot 5, the object of Object016c1740's type made for the
 * context's component once under this object's name, as FUN_00fc5680 does
 * for Object016c0180 (leaf_00fc5a20.cpp): looked up in the component's
 * array, else made and entered there and given the array, this object, the
 * context's group and the component; then run with an 'XAAS' context
 * (FUN_0114f910). */
void Object016c1778::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c1740 *object = static_cast<Object016c1740 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c1740 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ad40d8.first)));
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
        object->FUN_0114f910(context);
}

/* derived name: the complete destructor: every object of Object016c1740's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first (the count
 * read again after each removal, `dec dword [rbx+0xc8]`); the table is
 * read before the array is made (its load comes before the stores of the
 * array's index and lock word); then the base's destructor, inlined. */
Object016c1778::~Object016c1778()
{
    Registry00cb8240 *registry = D_5ad40d8.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c1740 *object = static_cast<Object016c1740 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner);
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
