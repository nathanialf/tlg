/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c0180.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_device_thunk.h"

/* derived name: the pair of tables of Object016c0180 (the first, the type its
 * creator FUN_00fbdd30 takes) and of the class below (the second, FUN_00fc5520's) */
extern Tables00c1ac70 D_5acf128;

/* derived names: the class whose vtable is at 0x16c01b8
 * (config/vtables.derived.base.txt, stored by FUN_00fc5520 FUN_00fc5a20), over
 * Base016b4560 (its creator FUN_00fc5520 clears the int at +0x24 before the
 * vptr store). 0x28 bytes (`mov edi, 0x28` before operator new in the
 * creator). FUN_00fc5d50, slot 1, is the deleting destructor. */
class Object016c01b8 : public Base016b4560 /* derived name */
{
  public:
    Object016c01b8(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c01b8();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00fc5680, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

/* derived names: slot 5, the object of Object016c0180's type made for the
 * context's component once under this object's name: looked up in the
 * component's array of them, else made (the first type of the pair at
 * 0x5acf128, an empty name), entered in that array under the name (the
 * array's push FUN_00f516f0, the entry's name assigned onto the empty one,
 * `test rax, rax; je` around the raise at 0xfc574b) and given the array,
 * this object, the context's group and the component, the component by a
 * counted reference made for the assignment (raised at 0xfc5857 before the
 * exchange, dropped at 0xfc5927 after it). The object found or made, null
 * included, is then run with the context when the context walks 'XAAS'
 * with a transform on top of its first stack in mode 2 or 3. The pair's
 * first table is the type the objects are made of, the same object
 * FUN_00cb8240 lists them from (Registry00cb8240 and Type00503fb0 are two
 * views of it here, not yet merged). */
void Object016c01b8::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c0180 *object = static_cast<Object016c0180 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c0180 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5acf128.first)));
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
        object->FUN_00fbecb0(context);
}

/* derived name: the complete destructor: every object of Object016c0180's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first (the count
 * read again after each removal, `dec dword [rbx+0xc8]`); the table is
 * read before the array is made (its load comes before the stores of the
 * array's index and lock word); then the base's destructor, inlined. */
Object016c01b8::~Object016c01b8()
{
    Registry00cb8240 *registry = D_5acf128.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c0180 *object = static_cast<Object016c0180 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner);
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
