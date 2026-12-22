/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c2098.h"
#include "tlg_game_object016c20d0.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_device_thunk.h"

/* derived name: the pair of tables of Object016c2098 (the first, the type its
 * creator FUN_012159b0 takes) and of the class below (the second, FUN_0121df20's) */
extern Tables00c1ac70 D_5ad7758;

/* derived names: slot 5, the slot 5 of FUN_00fc5680 (leaf_00fc5a20.cpp)
 * for the objects of Object016c2098's type, which also hands the object's maker
 * the record named "Param_soldierA_gaze" when this thread may use it (the
 * name's length a constant, `mov edx, 19`; the name dropped before the
 * reference is made), its maker read back from the object after the calls
 * (`mov rcx, [rdx+0x288]`). */
void Object016c20d0::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c2098 *object = static_cast<Object016c2098 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c2098 *>(D_5945a38->object(Name(), D_5ad7758.first));
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->maker = this;
            object->held.set(group);
            Object016b9108 *param = usableNamed(Name("Param_soldierA_gaze"));
            object->maker->held28 = AtomicRef0045c470<Object016b9108>(param);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        object->FUN_01216580(context);
}

/* derived name: the complete destructor: every object of Object016c2098's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first; then
 * the members and the base's destructor, inlined. */
Object016c20d0::~Object016c20d0()
{
    Type00503fb0 *registry = D_5ad7758.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c2098 *object = static_cast<Object016c2098 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}
