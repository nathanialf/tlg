/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c23e0.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_device_thunk.h"

/* derived name: the pair of tables of Object016c23e0 (the first, the type its
 * creator FUN_012275e0 takes) and of the class below (the second, FUN_01231f80's) */
extern Tables00c1ac70 D_5ad7918;

/* derived names: the class whose vtable is at 0x16c2418
 * (config/vtables.derived.base.txt, stored by FUN_01231f80 FUN_01232670), over
 * Base016b4560 (its creator FUN_01231f80 clears the int at +0x24 before the
 * vptr store), with a counted reference at +0x28, released after the loop (cleared, then the count dropped). 0x30 bytes (`mov edi, 0x30` before operator
 * new in the creator). FUN_01232a20, slot 1, is the deleting destructor. The
 * destructor of FUN_00f707b0 (leaf_00f707b0.cpp) with these members. */
class Object016c2418 : public Base016b4560 /* derived name */
{
  public:
    Object016c2418(const Name &name) : Base016b4560(name) {}

    virtual ~Object016c2418();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_012320e0 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */

  private:
    /* +0x28: the parameter record its slot 5 names, null from the
     * constructor; released after the loop */
    AtomicRef0045c470<Object016b9108> held28;
};

/* derived names: slot 5, the slot 5 of FUN_00fc5680 (leaf_00fc5a20.cpp)
 * for the objects of Object016c23e0's type, which also hands the object's maker
 * the record named "Param_soldierA_homingHand" when this thread may use it (the
 * name's length a constant, `mov edx, 25`; the name dropped before the
 * reference is made), its maker read back from the object after the calls
 * (`mov rcx, [rdx+0x258]`). */
void Object016c2418::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c23e0 *object = static_cast<Object016c23e0 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c23e0 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ad7918.first)));
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->maker = this;
            object->held.set(group);
            Object016b9108 *param = usableNamed(Name("Param_soldierA_homingHand"));
            object->maker->held28 = AtomicRef0045c470<Object016b9108>(param);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        object->FUN_01228180(context);
}

/* derived name: the complete destructor: every object of Object016c23e0's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016c2418::~Object016c2418()
{
    Registry00cb8240 *registry = D_5ad7918.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c23e0 *object = static_cast<Object016c23e0 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner);
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
