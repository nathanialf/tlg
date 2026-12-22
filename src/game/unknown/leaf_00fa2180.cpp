/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016bfea0.h"
#include "tlg_game_object016bfed8.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_device_thunk.h"

/* derived name: the pair of tables of Object016bfea0 (the first, the type its
 * creator FUN_00f91c80 takes) and of the class below (the second, FUN_00fa1a90's) */
extern Tables00c1ac70 D_5acef48;

/* derived names: slot 5, the slot 5 of FUN_00fc5680 (leaf_00fc5a20.cpp)
 * for the objects of Object016bfea0's type, which also hands the object's maker
 * the record named "Param_boyA_homingHand" when this thread may use it (the
 * name's length a constant, `mov edx, 21`; the name dropped before the
 * reference is made), its maker read back from the object after the calls
 * (`mov rcx, [rdx+0x278]`). */
void Object016bfed8::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016bfea0 *object = static_cast<Object016bfea0 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016bfea0 *>(D_5945a38->object(Name(), D_5acef48.first));
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->maker = this;
            object->held.set(group);
            Object016b9108 *param = usableNamed(Name("Param_boyA_homingHand"));
            object->maker->held28 = AtomicRef0045c470<Object016b9108>(param);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        object->FUN_00f96d50(context);
}

/* derived name: the complete destructor: every object of Object016bfea0's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016bfed8::~Object016bfed8()
{
    Type00503fb0 *registry = D_5acef48.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016bfea0 *object = static_cast<Object016bfea0 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
