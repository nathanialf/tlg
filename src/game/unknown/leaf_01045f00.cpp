/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_joint_chain.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: a position and a rotation (a quaternion), 32 bytes,
 * copied as two 16-byte vectors (`vmovaps`) */
struct Transform01045f00 /* derived name */
{
    Vector4 position;
    Vector4 rotation;
};

/* derived names: the object FUN_01045f00 is called on (its address is
 * stored at 0x16c4f68 and 0x5824fc8), as far as it writes it */
struct Object01045f00 /* derived name */
{
    u8 unknown0[0x10];
    Transform01045f00 transform; /* +0x10 */
    Float4 direction;            /* +0x30 */
};

/* derived names: the transform set from a copy of the argument, and the
 * direction its rotation turns D_57d8b80 into (FUN_013533f0) */
// NONMATCHING: 116 bytes against 134, the transform's copies equal; two residuals
// left: the base's direction is read back as two 64-bit words and stored lane
// by lane (`mov rax, [rbp-0x30]; mov [rbx+0x30], eax; shr rax, 0x20`, ...)
// where the lane assignments here merge into one `vmovups`; and the slots are
// swapped (the base's direction at -0x30 above the copy at -0x50, here the
// direction at -0x50): the direction declared first is the lead.
void FUN_01045f00(Object01045f00 *self, const Transform01045f00 &transform) /* derived name */
{
    const Transform01045f00 copy = {transform.position, transform.rotation};
    self->transform.position = copy.position;
    self->transform.rotation = copy.rotation;
    Float4 direction;
    FUN_013533f0(&direction, reinterpret_cast<const Float4A *>(&copy.rotation));
    self->direction.x = direction.x;
    self->direction.y = direction.y;
    self->direction.z = direction.z;
    self->direction.w = direction.w;
}
