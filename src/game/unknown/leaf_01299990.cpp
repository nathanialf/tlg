/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_frame.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016c2fc0.h"
#include "tlg_game_object016c2ff8.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_vector.h"
#include "tlg_device_thunk.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the pair of tables of Object016c2fc0 (the first, the type its
 * creator FUN_01295d00 takes) and of the class below (the second, FUN_01299490's) */
extern Tables00c1ac70 D_5ad8578;

/* derived names: slot 5, the object of Object016c2fc0's type made for the
 * context's component once under this object's name, as FUN_00fc5680 does
 * for Object016c0180 (leaf_00fc5a20.cpp): looked up in the component's
 * array, else made and entered there and given the array, this object, the
 * context's group and the component; then run with an 'XAAS' context
 * (FUN_012964f0). */
void Object016c2ff8::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c2fc0 *object = static_cast<Object016c2fc0 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c2fc0 *>(D_5945a38->object(Name(), D_5ad8578.first));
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
        object->FUN_012964f0(context);
}

/* derived name: the complete destructor: every object of Object016c2fc0's
 * table is taken out of its owner's array, the owner held meanwhile by a
 * counted reference, every reference to it taken out last first (the count
 * read again after each removal, `dec dword [rbx+0xc8]`); the table is
 * read before the array is made (its load comes before the stores of the
 * array's index and lock word); then the base's destructor, inlined. */
Object016c2ff8::~Object016c2ff8()
{
    Type00503fb0 *registry = D_5ad8578.first;
    Array01343a80<Object016b9108 *> objects;
    unsigned count = FUN_00cb8240(registry, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016c2fc0 *object = static_cast<Object016c2fc0 *>(objects.at(i));
        AtomicRef0045c470<Object016b9108> owner(object->owner.get());
        if (owner.get())
            static_cast<Owner00f707b0 *>(owner.get())->held.removeEvery(object);
    }
}

/* derived names: a point moved onto a plane given by its normal and a point
 * of it, along the normal made unit length; nothing is done for a normal
 * whose three components are all under 1e-10 in size. Local to this file
 * (the base holds one copy per file that uses it: FUN_0101e3a0,
 * FUN_010c37e0, FUN_0113e1a0, FUN_012cf650), the normal and the plane's
 * point by reference: the link passes their lanes in xmm0 to xmm5. Never
 * inlined (D106): its calls are calls (0x1296cd3, 0x1296d0b,
 * 0x1296d43, 0x1296d7b). */
static NOINLINE void FUN_01299ff0(Float4A *point, const Float4A &normal,
                                  const Float4A &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    const Float4A move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4A(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

// NONMATCHING: a first text of the stretches 0x1296519 to 0x1296523, 0x129665b to 0x1296669,
// 0x12967c8 to 0x1296835 (the test of +0x1ac at 0x12967f3 left out), 0x1296a70 to 0x1296adc and
// 0x1296c2b to 0x1296d80 alone; the rest of the 12192 bytes is not written: not what pass 1 looks
// up where +0x1f0 is zero (0x1296529 to 0x12967c2), nor what reads the four points.
/* derived names: the run in a context, as Object016beeb0's (leaf_00f33190.cpp):
 * without an owner, its component or, outside pass 1, the active mark nothing
 * is done; then four of the object's points are laid on the plane through one
 * joint's position, across that joint's y axis */
void Object016c2fc0::FUN_012964f0(Context016b4560 *context)
{
    const int pass = context->pass678;
    if (pass != 1 && !active1ec)
        return;
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(owner.get());
    if (!holder || !componentc0 || holder->unknownb0)
        return;
    FUN_013cd810(context, holder, name1dc, pass != 2);
    Frame016c1128 joint;
    FUN_013ce2d0(&joint.unknown0, unknown234, poses);
    FUN_013ce660(&joint.unknown10, unknown234, poses);
    const AxisValue01353470 up = axisY(joint.unknown10.xyzw);
    Vector4 points[4] = {Vector4(unknown260.unknown0), Vector4(unknown280.unknown0),
                         Vector4(unknown2d0.unknown0), Vector4(unknown2f0.unknown0)};
    for (int i = 0; i < 4; ++i)
        FUN_01299ff0(&points[i].floats(), up, joint.unknown0);
}
