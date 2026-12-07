/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_base016b4560.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_rig00ca30a0.h"

extern Type00503fb0 *D_59453d8;

/* derived names: the component of the type D_57db090 points to that the
 * classes over Object013cd320 find on their node (FUN_010e9860, +0xc0): a
 * point at +0x160 and a rotation at +0x170 (FUN_013cd810) */
struct Part013cd810 : public Component00503fb0 { /* derived name */
    u8 unknown34[0x120];
    Float4A point;    /* +0x160 */
    Float4A rotation; /* +0x170 */
};

inline void Records013cd810::read(Ref00503fb0<Target0059d4e0> target)
{
    limits = 0;
    second = 0;
    if (target.get()) {
        limits = target.get()->firstLimits();
        second = target.get()->firstSecond();
    }
}

/* derived name: the node when it is of the type D_59453d8 points to (or
 * derives from it), else null */
inline Object016b9108 *asModelNode(Object016b9108 *node) /* derived name */
{
    return node && node->isKindOf(D_59453d8) ? node : 0;
}

/* derived names: what the object keeps of the context it holds (read once):
 * its body and +0x18, the model and rig of its node when the node is of the
 * type D_59453d8 points to, the position of the transform at the top of the
 * first stack and that transform's count */
static void bindContext(Object013cd320 *self) /* derived name */
{
    Context016b4560 *context = self->context18;
    self->bodyf0 = context->body;
    self->unknownf8 = context->unknown18;
    self->model0 = FUN_00ca2f80(asModelNode(context->node));
    self->rig8 = FUN_00ca30a0(asModelNode(context->node));
    self->position100 = &context->topTransform()->position;
    self->count10 = context->transforms[context->transformTop]->unknown0;
}

void FUN_013439c0(Float4A *product, const Float4A *first, const Float4A *second); /* derived name */
const Float4A *FUN_0134b990(const Float4A *rotation, const Float4A *point);       /* derived name */

/* derived names: the product of two rotations, the inverse of one, and a
 * point turned by one, each returned (temporaries of the statement: each in
 * a frame slot of its own, -0x40 to -0xc0) */
inline Float4A product(const Float4A &first, const Float4A &second) /* derived name */
{
    Float4A made;
    FUN_013439c0(&made, &first, &second);
    return made;
}

inline Float4A inverse(const Float4A &rotation) /* derived name */
{
    return Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w);
}

/* derived name: a rotation or point as the object's vectors hold it (one
 * aligned 16-byte copy) */
inline Vec4 toVec4(const Float4A &value) /* derived name */
{
    return _mm_load_ps(&value.x);
}

inline const Float4A &turned(const Float4A &rotation, const Float4A &point) /* derived name */
{
    return *FUN_0134b990(&rotation, &point);
}

/* derived names: the object set up for a pass of the context: the context,
 * its body and the owner kept; the first records of the body's target; the
 * body and the context's +0x18 again; the node's model and rig (the node
 * when it is of the type D_59453d8 points to); the transform at the top of
 * the first stack (its position, its count); the name; then, on the pass
 * the flag marks, the point at the top of the vector stack turned by the
 * node's rotation and the rotation at the top of its stack seen from the
 * node (the node's rotation, that rotation, the node's inverse), else the
 * point and rotation of the component at +0xc0 the same way */
// NONMATCHING: 160/253 in a probe with func_00503fb0 + func_00c14bc0 (equal through the node's
// rotation, copied by assignment: Float4A's implicit copy assignment is one aligned vector move, its
// copy constructor four dwords; round 1405S): the base then loads the w axis (a constant-pool vector)
// before the stack's top test and selects the top's vector (one unaligned move) over it, the flag's
// arm laid out first; here the select is of four dwords and the else arm comes first. The top's
// copy into the select as a whole object (an assignment over the w axis) is the lead.
void Object013cd320::FUN_013cd810(Context016b4560 *context, Owner00f707b0 *owner, const Name &name,
                                  int flag)
{
    context18 = context;
    body20 = context->body;
    owner28 = owner;
    recordse0.read(context->body->target380);
    bindContext(this);
    name30 = name;

    Float4A rotation;
    rotation = context18->node->rotation;
    if (flag) {
        unknown40 = toVec4(turned(rotation, context18->vectorTop >= 0
                                                ? context18->vectors[context18->vectorTop]
                                                : Float4A(0.0f, 0.0f, 0.0f, 1.0f)));
        unknown50 = toVec4(product(product(rotation, context18->topRotation()), inverse(rotation)));
    } else {
        const Part013cd810 *part = static_cast<const Part013cd810 *>(componentc0);
        unknown40 = toVec4(part->point);
        unknown50 = toVec4(product(product(rotation, part->rotation), inverse(rotation)));
    }
}
