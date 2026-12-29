/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

#include "tlg_game_object00774560.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016aca58.h"
#include "tlg_game_object016ac990.h"
#include "tlg_game_object016acf08.h"
#include "tlg_game_object016ad098.h"
#include "tlg_game_object016ad160.h"
#include "tlg_game_object016ad868.h"
#include "tlg_game_object016ad9f8.h"
#include "tlg_game_object016adc50.h"
#include "tlg_game_object016cb5f0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: FUN_00775420 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1594c93[26];
extern const char D_1594cad[19];

Name D_5817a30(D_1594c93, false);
Name D_5817a34(D_1594cad, false);

/* FUN_00774370: the block at +0x24 and the fields from +0x78 cleared, the
 * four at +0xa0 set to this file's VECTOR_W, the two names given and the
 * floats after them set */
Object00774560::Object00774560(const Name &name) : Object016b9108(name), unknown24()
{
    ElapsedTime = 0.0f;
    unknown7c = 0.0f;
    unknown80 = 0.0f;
    unknown84 = 0.0f;
    unknown88 = 0.0f;
    IsTransitEnter = 0;
    IsTransitioning = 0;
    unknown94 = 0;
    unknowna0 = VECTOR_W;
    unknownb0 = VECTOR_W;
    unknownc0 = VECTOR_W;
    unknownd0 = VECTOR_W;
    namee0 = D_5817a30;
    namee4 = D_5817a34;
    unknowne8 = 90.0f;
    unknownec = 1.0f;
    unknownf0 = 1.0f;
    unknownf4 = 0;
    unknownf8 = 0;
}

Record00774db0::Record00774db0()
    : StartOs(alignedLanes(VECTOR_W)), ViaOs(alignedLanes(VECTOR_W)), EndOs(alignedLanes(VECTOR_W))
{
    queries[0].reset();
    queries[1].reset();
}

/* derived names: slot 6 of the vtable at 0x16acd78 (FUN_00774760) and of
 * the one at 0x16aca58 (FUN_00765630), one body, each reading this file's
 * VECTOR_W: the object made ready to start again. The block at +0x24 is
 * cleared, the object at +0x70 handed to FUN_0136b6f0, the length at +0x80
 * taken from the argument's float at +0x8 or, when that is negative, from
 * +0x7c, and the fields after it reset, the rotation at +0xa0 to VECTOR_W
 * (copied whole as plain floats, then lane by lane). The fields' meaning
 * is not traced. */
void FUN_0136b6f0(Object0136b6f0 *object); /* derived name */

/* derived name: the object at +0x70 reset: 1.0 then a zero block, -1 in
 * two places, this file's VECTOR_W copied four times (as plain floats,
 * then lane by lane), the array at +0xb0 emptied with its block released
 * and the reference at +0x100 emptied */
void FUN_0136b6f0(Object0136b6f0 *object)
{
    object->unknown0 = 1.0f;
    object->unknown4[0] = 0.0f;
    object->unknown4[1] = 0.0f;
    object->unknownc = 0;
    object->hit.reset();
    object->unknown80 = 0;
    object->unknown90 = VECTOR_W;
    object->unknowna0 = VECTOR_W;
    object->arrayb0.clear();
    object->unknownc8 = 0;
    object->unknownd0 = VECTOR_W;
    object->unknowne0 = 0;
    object->unknownf0 = VECTOR_W;
    object->ref100.clear();
}

void Object00774560::slot6(const Start00774760 *start)
{
    memset(&unknown24, 0, sizeof(unknown24));
    FUN_0136b6f0(unknown70);
    ElapsedTime = 0.0f;
    float length = start->length;
    if (length < 0.0f)
        length = unknown7c;
    unknown80 = length;
    unknown84 = 0.0f;
    unknown88 = 0.0f;
    IsTransitEnter = 1;
    IsTransitioning = 1;
    unknown94 = 0;
    unknownf4 = 1;
    unknownf8 = 0;
    const Float4A unit(VECTOR_W);
    unknowna0 = unit;
}

/* FUN_00765630: slot 6 of the vtable at 0x16aca58: the base's body and
 * nothing of its own (the same bytes at an address of its own) */
void Object016aca58::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
}

/* derived names: slot 7 of the vtable at 0x16acd78: the pose not read; the
 * body's rotation and point both set to this file's VECTOR_W, each a copy of it as plain
 * floats taken after the body is read, then stored lane by lane (the body
 * and the constant read again for the second) */
void Object00774560::slot7(Start00774760 *)
{
    unknown68->rotDelta.xyzw = VECTOR_W;
    unknown68->posDelta = VECTOR_W;
}

/* The overrides of slot 6 in the classes over 0x16acd78 that read this
 * file's VECTOR_W: each starts with the base's body (FUN_00774760, in
 * line), then sets its own fields */
/* FUN_007640a0: slot 6 of the vtable at 0x16ac990 */
void Object016ac990::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknown2c = 1;
    unknown68->bodyc00.get()->setTargetFilter(0);
    unknown68->sensors.recordC0.unknown1e8 = 0.0f;
    FUN_007633f0(start);
}

/* FUN_00777fb0: slot 6 of the vtable at 0x16acf08 */
void Object016acf08::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    if (unknown120)
        unknown24.unknown2c = 1;
}

/* FUN_00778f70: slot 6 of the vtable at 0x16ad098 */
void Object016ad098::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknownc = 1;
    unknown68->bodyc00.get()->setTargetFilter(0);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
}

/* FUN_007792e0: slot 6 of the vtable at 0x16ad160 */
void Object016ad160::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown0 = 1;
    unknown24.unknownc = 1;
    unknown68->bodyc00.get()->setTargetFilter(0);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
}

/* FUN_00799ae0: slot 6 of the vtable at 0x16ad868: the point at +0x110
 * the body's at +0x2120 when its int at +0x678 is 2, else the argument's at
 * +0xe0 */
void Object016ad868::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknownc = 1;
    unknown24.unknown2c = 1;
    unknown24.requested = 1;
    const int value = unknown68->unknownb08;
    unknown68->bodyc00.get()->setTargetFilter(value);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
    unknown100 = 0;
    if (unknown68->PreviousFrameDynamicsState == 2)
        unknown110 = unknown68->sensors.recordC0.point40;
    else
        unknown110 = start->pointe0;
}

/* derived names: the movers' type (leaf_007a88e0.cpp); a mover's velocity
 * at +0x130 */
extern const Type00503fb0 *D_5946a58; /* derived name */

struct Mover0079cbe0 : Object01343880 { /* derived name */
    u8 unknown34[0xfc];
    Float4A velocity; /* +0x130 */
};

/* FUN_0079cbe0: slot 6 of the vtable at 0x16ad9f8: after the body's reset
 * and flags, the scale from the fixed one at +0x160 or, below zero, the
 * argument's object's two (1 without one), none below zero; the velocity
 * the argument's at +0x100, or, in the body's modes 42 to 45 with its kind
 * 2, 3 or 24, the argument's node's mover's scaled */
void Object016ad9f8::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown144 = unknown80;
    unknown148 = 0;
    unknown14c = 0;
    unknown150 = 0;
    unknown154 = 0;
    unknown24.unknown0 = 1;
    unknown24.unknownc = 1;
    unknown24.unknown28 = 1;
    unknown24.unknown2c = 1;
    const int value = unknown68->unknownb08;
    unknown68->bodyc00.get()->setTargetFilter(value);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
    float high = 1.0f;
    float low = 1.0f;
    if (const Held00773d80 *mode = start->unknown58) {
        low = mode->unknown140;
        high = mode->unknown144;
    }
    const float fixed = unknown160;
    if (!(fixed < 0.0f)) {
        low = fixed;
        high = fixed;
    }
    low = low > 0.0f ? low : 0.0f;
    high = high > 0.0f ? high : 0.0f;
    scale100 = Float4A(low, high, low, 1.0f);
    unknown110 = start->fallStep;
    const int mode = unknown68->State;
    const int kind = unknown68->PreviousFrameDynamicsState;
    if (mode >= 42 && mode <= 45 && (kind == 2 || kind == 3 || kind == 24) && start->node30) {
        if (const Mover0079cbe0 *mover =
                static_cast<const Mover0079cbe0 *>(start->node30->component(D_5946a58))) {
            unknown110 = Float4A(scale100.x * mover->velocity.x, scale100.y * mover->velocity.y,
                                 scale100.z * mover->velocity.z, mover->velocity.w);
        }
    }
}

/* FUN_007a09d0: slot 6 of the vtable at 0x16adc50 */
void Object016adc50::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown0 = 1;
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.unknown14 = 1;
    const int value = unknown68->unknownb08;
    unknown68->bodyc00.get()->setTargetFilter(value);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
}

/* Slot 20: a request of a rotation, a point and an offset queued to the mover of the node at the
 * body's +0x1508 (its parent's component of D_5946a58's type): the point moved by the node's at
 * +0x120, the offset added up in the body at +0x2390; 1 when it is queued, 0 while the body's int
 * at +0x14d8 is zero and without a parent or a mover. The record starts from this file's VECTOR_W
 * (0x774a34 to 0x774a53) */
int Object00774560::slot20(const Float4A &rotation, const Float4A &point, const Float4A &offset,
                           int unknown, int flag)
{
    if (!unknown68->unknown14d0.unknown8)
        return 0;
    Object016b85e0 *parent = unknown68->unknown14d0.node38.get()->parent;
    if (!parent)
        return 0;
    Object01343880 *mover = parent->component(D_5946a58);
    if (!mover)
        return 0;
    Record0136a480 request = {
        0, Float4A(lanes(VECTOR_W)), Float4A(lanes(VECTOR_W)), Float4A(lanes(VECTOR_W)), 0, 0};
    request.unknown0 = mover;
    request.unknown10 = rotation;
    request.unknown20 = unknown68->unknown14d0.node38.get()->unknown120 + Vector0077bac0(point);
    request.unknown30 = offset;
    request.unknown40 = unknown;
    request.unknown44 = flag;
    unknown70->arrayb0.add(request);
    unknown24.requested = 1;
    Float4 &queued = unknown68->sensors.wall.point90;
    const Vector0077bac0 total(queued.x + offset.x, queued.y + offset.y, queued.z + offset.z);
    queued.x = total.x;
    queued.y = total.y;
    queued.z = total.z;
    return 1;
}

/* Slot 21: slot 20 given a copy of this file's VECTOR_W (as plain floats,
 * lane by lane) and the offset (0, lift, 0, 1), the lift the source's
 * +0x94 when below zero plus its +0x104, times the body's scale */
int Object00774560::slot21(const Pose0077bac0 *pose, const Float4A &point, int flag)
{
    const float below = 0.0f < pose->point90.y ? 0.0f : pose->point90.y;
    const Float4A offset(0.0f, (below + pose->fallStep.y) * unknown68->mass, 0.0f, 1.0f);
    return slot20(Float4A(lanes(VECTOR_W)), point, offset, 1, flag);
}

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp); the
 * rotation that turns one direction into another, written into a rotation
 * as func_00751590.cpp's and leaf_00e7fe30.cpp's (the copy taken of it is a
 * lane copy of a 16-byte aligned value: two qword loads, four dword stores
 * at 0x774d51); a rotation's axis and angle in degrees (leaf_0134bb20.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
float FUN_0134bb20(const Float4A &rotation, Float4A &axis);              /* derived name */

/* derived names: the angle of the object at +0x70 kept toward a member of
 * the animation's markers named as +0xe4: set when it is first found, from
 * the rotation between this file's VECTOR_Y and VECTOR_Y turned back by the
 * pose's rotation after the body's (the product's conjugate, w kept), then
 * lowered by the pose's step times +0xe8 to no less than zero (the product is
 * made first, 0x774c74, 0x774c79; the angle is read behind it, 0x774c82) */
void Object00774560::trackMember(const Start00774760 *pose)
{
    int found = 0;
    if (const CharacterAnimationExt *animation = pose->animation) {
        for (unsigned i = 0; i < animation->markers.size(); ++i) {
            if (animation->markers.at(i).get()->marker == namee4) {
                found = 1;
                break;
            }
        }
    }
    if (found) {
        if (unknown24.unknown0) {
            const float lowered = unknowne8 * pose->unknown4; /* derived name */
            const float angle = unknown70->unknowne0 - lowered;
            unknown70->unknowne0 = angle < 0.0f ? 0.0f : angle;
        } else {
            Quaternion product;
            FUN_013439c0(&product.xyzw, &pose->rotationd0.xyzw, &unknown68->rotDelta.xyzw);
            Float4A turned;
            FUN_01343bb0(
                &turned, Float4A(VECTOR_Y),
                Float4A(-product.xyzw.x, -product.xyzw.y, -product.xyzw.z, product.xyzw.w));
            const Float4A rotation(Object0020d4b0(VECTOR_Y.floats(), turned).rotation.xyzw);
            Float4A axis;
            unknown70->unknowne0 = FUN_0134bb20(rotation, axis);
        }
    }
    unknown24.unknown0 = found;
}

Float4A operator+(const Vector0077bac0 &v, Float4A point)
{
    return Float4A(point.x + v.x, point.y + v.y, point.z + v.z, point.w);
}
