/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac108.h"
#include "tlg_game_object016ac218.h"
#include "tlg_game_object016cb520.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

static const float DEGREES = 180.0f / 3.14159265f; /* derived name: degrees in a radian */

/* derived name: the rotation that turns the z axis to a direction of unit
 * length: about x by its y, the sine kept to [-1, 1], and about y by its
 * heading */
static inline Float4A rotationAlong(const Float4A &direction)
{
    const float sine = -direction.y;
    const float pitch = asinf(sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f));
    const float heading = atan2f(direction.x, direction.z);
    Quaternion rotation;
    FUN_0020c3b0(&rotation.xyzw, pitch * DEGREES, heading * DEGREES, 0.0f);
    return rotation.xyzw;
}

/* derived name: a "GameCameraVolume" under a "GcPathEdge" laid along the
 * edge: one of the shape 2 (its slot 18, 0x670a4e) at the first node, scaled
 * by the distance of the two, any other at the edge's own place; both turned
 * from the first node to the second. A function of its own, called once and
 * held in line by the link: the children's count is read again behind it
 * (0x670e00), the way of a parent of another type included (0x670a3c), where
 * a child of another type goes past the read (0x670a26). The rotation is a
 * temporary at both calls: its two slots are kept apart (rbp-0x60, 0x670c7c;
 * rbp-0x70, 0x670ddb), as FUN_00b48a80's are */
inline void layAlongEdge(Object016ac218 *volume)
{
    if (volume->parent->type != D_5812c78)
        return;
    const Object016ac108 *edge = static_cast<const Object016ac108 *>(volume->parent);
    if (*volume->slot18() == 2) {
        /* read whole, with a float's alignment (`vmovups` at 0x670a61) */
        const Vector4 position(edge->first()->unknown120.unaligned());
        Float4A direction;
        direction = edge->direction();
        FUN_00c57c10(volume, &position.floats());
        const Float4A &rotation = rotationAlong(direction);
        FUN_00c57f00(volume, &rotation);
        const Float4A &from = edge->first()->unknown120;
        const Float4A &to = edge->second()->unknown120;
        const Float4 way(from.x - to.x, from.y - to.y, from.z - to.z, 0.0f);
        const float lengthSquared = way.x * way.x + way.y * way.y + way.z * way.z;
        const float length = sqrtf(lengthSquared);
        volume->setScale(Float4A(length, length, length, length));
    } else {
        FUN_00c57c10(volume, &edge->unknown120);
        const Float4A &rotation = rotationAlong(edge->direction());
        FUN_00c57f00(volume, &rotation);
    }
}

/* derived name: slot 12 of the vtable at 0x16ac108 (its pointer at
 * 0x16ac178): the edge's "GameCameraVolume" children laid along it */
void Object016ac108::slot12()
{
    for (unsigned i = 0; i < children.size(); ++i) {
        Object016b85e0 *child = childAt(i);
        if (child->type == D_58136c0)
            layAlongEdge(static_cast<Object016ac218 *>(child));
    }
}
