/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_object016c1640.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: FUN_0113d440 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c7d72[13];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad3690(D_15cb5dd, false);
Name D_5ad3694(D_15cb5e6, false);
Name D_5ad3698(D_15ca420, false);

/* FUN_0141d000: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_0110cc00, FUN_0141cc20). */
template void Array05943280<Element0141d000>::resize(unsigned);

/* FUN_0141d310 */
template void Array05943280<FrameEntry0113d440>::resize(unsigned);

/* FUN_0141d410 */
FrameSet0113d440::FrameSet0113d440()
{
    frames.resize(4);
}

/* derived name: slot 0 of Object016d5ce0, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5ce0
 * (tlg_game_object0140dc00.h) */
void Object016d5ce0::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01431750: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5ce0::Object016d5ce0(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = _mm_setzero_ps();
        frames40[key].resetSecond();
    }
}

/* FUN_0141cc20: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6 (FUN_0140d390's bytes, func_010ef520.cpp,
 * with this file's part and element). Called twice by the holder's
 * constructor FUN_0110cc00 */
Object016d5d70::Object016d5d70()
    : Object016d5ce0(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    recordsc8.resize(2);
    unknown110[0] = 0.98f;
    unknown110[1] = 0.992f;
    unknown110[2] = 0.25f;
    unknown110[3] = 0.35f;
    slot6();
}

/* FUN_0141d0e0: the same over the other class, two frame entries, then
 * slot 10 (FUN_0140d6a0's bytes) */
Object016d5dc0::Object016d5dc0()
    : Object016d5ce0(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c(0), unknown110(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    entries.resize(2);
    unknown114 = 0.25f;
    unknown118 = 0.35f;
    slot10();
}

/* derived name: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W: every frame set of the poser made `count` frames long */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch (tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch).
void FUN_0141ce50(FramePoser013fccf0 *self, int count) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

const Float4 *FUN_0134b990(void *field, const Float4A *point);            /* derived name */
void FUN_00fdae80(Float4A &rotation, int axis, float sine, float cosine); /* derived name */

/* derived name: a value clamped to [low, high] */
static inline float clamp0113f6f0(float value, float low, float high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: a point turned by a rotation, through FUN_0134b990 from an
 * aligned copy of the point (tlg_game_fadeslot00ff5c30.h's lookup, over a
 * rotation) */
static inline const Float4 &turned0113f6f0(Vector4 &rotation, const Float4 &position)
{
    Float4A point(position.x, position.y, position.z, position.w);
    return *FUN_0134b990(&rotation, &point);
}

/* derived name: a direction turned about the y axis to the edge of a cone:
 * the angle (degrees) whose cosine is the negated one given, against half
 * the cone's; inside the half the direction is copied, outside it is
 * rotated by the difference (its sign by the side) through FUN_0134b990.
 * In this file for its VECTOR_W (0x5ad3520). */
void FUN_0113f6f0(Float4A *out, const Float4 *in, int side, float cone,
                  float cosine) /* derived name */
{
    const float half = cone * 0.5f;
    const float angle = acosf(clamp0113f6f0(-cosine, -1.0f, 1.0f)) * 57.295776f;
    if (angle < half) {
        *reinterpret_cast<Float4 *>(out) = *in;
        return;
    }
    const float turn = (side ? angle - half : half - angle) * 0.017453292f;
    Vector4 rotation = VECTOR_W;
    FUN_00fdae80(reinterpret_cast<Float4A &>(rotation), 1, sinf(turn), cosf(turn));
    const Float4 &turned = turned0113f6f0(rotation, *in);
    out->set(turned.x, turned.y, turned.z, turned.w);
}

/* derived names: a turn of `degrees` about `axis`: the half angle's sine as
 * the cosine a quarter turn back in x, y and z, lane by lane over this
 * file's VECTOR_HALF, and its cosine in w */
static inline void setTurn(Float4A &turn, const Float4Data &axis, float degrees) /* derived name */
{
    const Float4Data &half = reinterpret_cast<const Float4Data &>(VECTOR_HALF);
    const float ax = (degrees * half.x - 90.0f) * 0.017453292f;
    const float ay = (degrees * half.y - 90.0f) * 0.017453292f;
    const float az = (degrees * half.z - 90.0f) * 0.017453292f;
    const float aw = degrees * 0.017453292f * half.w;
    const float x = axis.x;
    const float y = axis.y;
    const float z = axis.z;
    const float cx = cosf(ax);
    const float cy = cosf(ay);
    const float cz = cosf(az);
    const float cw = cosf(aw);
    turn.x = x * cx;
    turn.y = y * cy;
    turn.z = z * cz;
    turn.w = cw;
}

/* the seven directions of a fan: the unit's VECTOR_Z in the middle, then
 * 20, 40 and 60 degrees to either side about y, each turned by the fan's
 * turn through FUN_0134b990, with their sines and cosines */
inline void Fan016c1640::setDirections(Vector4 &turn)
{
    directions[3] = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_Z));
    sines[3] = 0.0f;
    cosines[3] = 1.0f;
    for (int j = 1; j <= 3; ++j) {
        const float radians = 20.0f * j * 0.017453292f;
        const float sine = sinf(radians);
        const float cosine = cosf(radians);
        Float4A left(-sine, 0.0f, cosine, 1.0f);
        const Float4 turnedLeft = *FUN_0134b990(&turn, &left);
        Float4A right(sine, 0.0f, cosine, 1.0f);
        const Float4 turnedRight = *FUN_0134b990(&turn, &right);
        directions[3 - j].set(turnedLeft.x, turnedLeft.y, turnedLeft.z, turnedLeft.w);
        sines[3 - j] = -sine;
        cosines[3 - j] = cosine;
        directions[3 + j].set(turnedRight.x, turnedRight.y, turnedRight.z, turnedRight.w);
        sines[3 + j] = sine;
        cosines[3 + j] = cosine;
    }
}

/* the fields from +0x650 (inlined in FUN_0110cc00): each fan turned 45
 * degrees past the one before about the unit's VECTOR_Z */
inline Sight016c1640::Sight016c1640()
    : unknown0(0), unknown10(_mm_setzero_ps()),
      unknown20(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X))),
      unknown30(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X))), unknown40(0),
      unknown50(_mm_setzero_ps()), unknown60(0), unknown64(1), unknown68(1), unknown6c(1),
      unknown70(_mm_setzero_ps()), unknown90(_mm_setzero_ps()), unknowna0(0), unknownb0(0),
      unknownb8(0), unknownc0(), unknowne0(VECTOR_W.v), unknownf0(0), unknownf4(0), unknownf8(0),
      unknownfc(1.0f, 1.0f, 10.0f, 2.4f), unknown110(), unknown188(1), unknown18c(1.0f),
      unknown190(6.0f, 40.0f, 30.0f, 10.0f), unknown1a0(6.0f, 6.0f, 12.0f, 20.0f),
      unknown1b0(10.0f), unknown1b4(0.5f), unknown1b8(0), unknown1bc(0), unknown1c0(0),
      unknown1c4(1.0f), unknown1c8(1.0f), unknown1d0(_mm_setzero_ps()), unknown1f0(), unknown210(0),
      unknown214(0), unknown220(0), unknown730(_mm_setzero_ps()), unknown740(VECTOR_W.v),
      unknown750(VECTOR_W.v), unknown760(0), unknown770(), unknown7b0(60.0f), unknown7b4(18.0f)
{
    float degrees = 0.0f;
    for (int i = 0; i < 5; ++i) {
        Fan016c1640 &fan = fans[i];
        fan.setAngle(60.0f);
        Vector4 turn = VECTOR_W;
        setTurn(reinterpret_cast<Float4A &>(turn), reinterpret_cast<const Float4Data &>(VECTOR_Z),
                degrees);
        fan.turn = turn;
        fan.setDirections(turn);
        degrees += 45.0f;
    }
}

/* derived name: an element's members set again (tlg_game_object0140dc00.h),
 * each axis copied lane by lane from this file's VECTOR_X and VECTOR_W */
inline void Element016d5cb0::reset()
{
    unknown140 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown150 = _mm_setzero_ps();
    unknown160 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown110 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown120 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
}

/* FUN_01435930: the element's frame moved along its own x axis by the
 * element's reach (the w kept) and turned by one of the element's two
 * turns, then given back to the element */
// NONMATCHING: 42/77 single-unit, 277 bytes of 294 (round 1677E, 4 compiles; 15/77 at 270 before, with casts
// between Vec4 and Float4A that are gone: the frame's vectors are Float4A now). The base's are: the frame
// copied in and out as two 16-byte moves with its address read once (the frame's own copy, member by
// member: tlg_game_object0140dc00.h), the copy before the identity's lanes, the axis in the header helper's
// local (tlg_game_axis01353470.h's axisX: the inlined local is the frame's first slot, -0x40, above the
// copy at -0x60), the three lanes computed before any store (set()). LEFT, one thing: the two products. The
// base makes each in a temporary of its own (-0x70 and -0x80, never shared with the axis's slot: no
// lifetime ends, so two calls and a shared store of the result); here each `product` local has a lifetime,
// stack colouring puts both in the axis's slot and the two calls merge into one behind a pick of the
// operand. That is a product handed back BY VALUE (`rotation = product(from.rotation, element.unknown120)`
// in each arm: the call's temporary has no lifetime markers); no such helper exists over FUN_013439c0
// (tlg_game_rotation.h has the in-place rotateBy only) and one is not made for this function alone.
Frame01435930::Frame01435930(const Element016d5cb0 &element, int turned)
{
    const Frame01435930 from = *element.frame;
    rotation = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    const AxisValue01353470 axis = axisX(from.rotation);
    const float reach = element.reach94;
    position.set(reach * axis.f[0] + from.position.x, reach * axis.f[1] + from.position.y,
                 reach * axis.f[2] + from.position.z, from.position.w);
    if (turned) {
        Float4A product;
        FUN_013439c0(&product, &from.rotation, &element.unknown120);
        rotation = product;
    } else {
        Float4A product;
        FUN_013439c0(&product, &from.rotation, &element.unknown70);
        rotation = product;
    }
    *element.frame = *this;
}

/* FUN_0141ea00: the axes set again from this file's VECTOR_W and VECTOR_X,
 * the value at +0x220 cleared, then each of the 7 elements reset */
void Object016d5cb0::FUN_0141ea00()
{
    unknown1e0 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown1f0 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown200 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown210 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown220 = 0;
    for (unsigned i = 0; i < 7; ++i)
        elements[i].reset();
}

/* slot 3: the frame at `frame` of each of the seven frame sets made the one
 * between its frames `from` and `to`, the fraction going from start to end in
 * six equal steps */
// NONMATCHING: 580 bytes for 556, one compile: the seven calls, the fractions (i * (1/6.0f) folded,
// start for the first and end for the last) and the vector-by-vector copies are the base's; left
// is register allocation: the base keeps the hidden pointer's address made again after each call
// (`lea rdi, [rbp-0x50]`) and the to-frame's offset in r15 throughout, this build holds the
// address in r14/r15 across the third to sixth calls, so `this` and the offset are spilled
void Object016d5cb0::FUN_01431a70(int frame, int from, int to, float start, float end)
{
    const float range = end - start;
    for (int i = 0; i < 7; ++i) {
        Array01343a80<Frame016c1128> &frames = sets28.at(i).frames;
        setFrame(frames.at(frame),
                 FUN_00f861d0(frames.at(from), frames.at(to), start + range * (i / 6.0f)));
    }
}

/* derived names: FUN_0110cc00, the holder's constructor (made by
 * FUN_01100360): the two bases, the tuning values, the members built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (Object016c1520's constructor, func_010ef520.cpp, with this
 * class's members) */
// NONMATCHING: every member from +0x194 to the end written in the base's
// order (round 999C): 10053 bytes for 9490 in a probe module (with
// leaf_00c1b7f0.cpp and leaf_0139e0d0.cpp), every call the base's but three.
// Residual: (a) FrameSet0113d440's constructor (FUN_0141d410) inlined at
// +0x1a00 and +0x1a60, two calls in the base (FUN_010d9730's class), and the
// array of Element016d5cb0 made 7 long in line, a call to FUN_0113e450 in
// the base (here the element has no constructor of its own; with one the
// resize is the base's out-of-line call): together the size over; (b) store
// widths: the float pairs at +0x2a8, +0x304, +0xe00 and +0x10c8 and the
// ints at +0x860 one 64-bit store here, two in the base, and the factors from
// +0x7dc one 32-byte store here, four in the base; (c) the Float4A members at
// +0x1120, +0x1130, +0x14f0 and +0x1500 built lane by lane here (their copy
// constructor), one vector copy of VECTOR_W in the base; (d) the turn's
// three products scheduled z, y, x in the base, x, y, z here; then the
// registers.
Object016c1640::Object016c1640(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(),
      tuning1e0{1.65f, -0.375f, 0.0f,  0.0f,  0.225f, 0.45f, 0.0f,  0.0f,   0.15f, 0.3f,
                0.0f,  0.0f,    0.0f,  0.33f, 0.0f,   0.0f,  0.0f,  0.225f, 0.0f,  0.0f,
                0.35f, 0.2f,    0.4f,  0.2f,  0.2f,   0.65f, 0.45f, 0.85f,  0.55f, 0.55f,
                0.85f, 0.48f,   0.85f, 0.52f, 0.52f,  2.4f,  1.25f, 1.5f,   1.25f, 1.25f},
      unknown280(0), unknown290(0.0f, 1.0f, 0.0f, 0.0f), unknown2a0(60.0f), unknown2a4(3),
      unknown2a8(0.6f), unknown2ac(1.0f), unknown2b0(1.0f), unknown2b4(), unknown2f8(),
      unknown304(7.0f), unknown308(-14.5f), unknown30c(1.0f), unknown310(), unknown324(),
      unknown330(0), unknown338(1.0f), unknown33c(),
      unknown350(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))),
      unknown360(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))), unknown370(0),
      points380{Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)),
                Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)),
                Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)),
                Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)),
                Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)),
                Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W)),
                Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))},
      unknown3f0(0.0f, 10.0f, 1.0f, 1.0f), unknown400(0), unknown404(0.5f), unknown408(1),
      unknown40c(0.2f), unknown410(2.5f), unknownf20(_mm_setzero_ps()), unknownf30(VECTOR_W.v)
{
    done418 = false;
    unknown41c = -1;
    unknown420 = -1;
    active424 = 0;
    unknown428 = 0;
    name414 = Name(D_15c7d72, false);
    registry = 0;
    unknown448 = 0;
    unknown450 = 0;
}

/* derived names: a position and a rotation, 0x20 bytes, the pose a locator
 * below hands back: the position a vector, the rotation four floats copied
 * whole (cookbook 16980: a temporary of it built from its two parts and
 * assigned keeps the rotation's half in the frame) */
struct Transform014310d0 { /* derived name */

    Transform014310d0(const Vec4 &position, const Float4Data &rotation)
        : position(position), rotation(rotation)
    {
    }

    void setIdentity() /* derived name: both lanes from this file's VECTOR_W */
    {
        reinterpret_cast<Float4A &>(position) =
            Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
        reinterpret_cast<Float4A &>(rotation) =
            Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    }

    Vec4 position;       /* +0x0 */
    Float4Data rotation; /* +0x10 */
};

/* derived names: the object whose position and rotation at +0x20 a locator
 * of kind 1 takes; the rest is not traced */
struct Held014310d0 { /* derived name */
    u8 unknown0[0x20];
    Vec4 position;       /* +0x20 */
    Float4Data rotation; /* +0x30 */
};

/* derived names: a locator (FUN_01430ae0, FUN_01430f20 ask it for its pose
 * at +0x0 of the object): kind 2 follows the link at +0xd8 or takes the
 * parent of the skeleton's bone at +0xd0, from the poses at +0xe0 when
 * given; kind 1 the held object's pose or the skeleton's joint at +0xf0;
 * kind 0 no turn at the origin. The rest is not traced. */
struct Locator014310d0 { /* derived name */
    u8 unknown0[0xc0];
    int kind; /* +0xc0 */
    u8 unknownc4[0x4];
    FadeSkeleton013ce2d0 *skeleton; /* +0xc8 */
    int bone;                       /* +0xd0 */
    u8 unknownd4[0x4];
    Locator014310d0 *link;           /* +0xd8 */
    const Transform014310d0 *poses;  /* +0xe0 */
    FadeSkeleton013ce2d0 *skeleton2; /* +0xe8 */
    int joint;                       /* +0xf0 */
    u8 unknownf4[0x4];
    const Held014310d0 *held; /* +0xf8 */
};

/* derived name: the locator's pose into out (in this file for its
 * VECTOR_W, 0x5ad3520) */
// NONMATCHING: draft, 3 compiles. With Float4Data rotations (this form) the frame is the base's (the
// stack guard, the rotation's 16-byte slot, the tail jump of kind 2); Float4A rotations lose the slot.
// Left: the source's alignment of the held rotation (`vmovups` here, `vmovaps [rax+0x30]` in the base:
// the copy's alignment must be 16 from the type), the identity read once for both halves (two loads
// here, four in the build), and the order of the tests (kind 2, 1, 0; kind 1 tests the joint first):
// the if-chain below was compiled only with Float4A rotations.
void FUN_014310d0(const Locator014310d0 *self, Transform014310d0 *out) /* derived name */
{
    if (self->kind == 2) {
        if (self->link) {
            FUN_014310d0(self->link, out);
        } else {
            FadeSkeleton013ce2d0 *skeleton = self->skeleton;
            const int parent = skeleton->bone(self->bone)->parent;
            if (self->poses) {
                *out = self->poses[parent];
            } else {
                FUN_013ce2d0(skeleton, &out->position, parent, skeleton->poses);
                FUN_013ce660(skeleton, reinterpret_cast<Vec4 *>(&out->rotation), parent,
                             skeleton->poses);
            }
        }
    } else if (self->kind == 1) {
        const int joint = self->joint;
        const Held014310d0 *held = self->held;
        if (joint >= 0 && !held) {
            FadeSkeleton013ce2d0 *skeleton = self->skeleton2;
            FUN_013ce2d0(skeleton, &out->position, joint, skeleton->poses);
            FUN_013ce660(skeleton, reinterpret_cast<Vec4 *>(&out->rotation), joint,
                         skeleton->poses);
        } else if (held) {
            *out = Transform014310d0(held->position, held->rotation);
        } else {
            out->setIdentity();
        }
    } else if (self->kind == 0) {
        out->setIdentity();
    }
}

/* derived names: a rotation as an axis and an angle: turned to the half
 * where w is not negative (against this file's VECTOR_ZERO, 0x5ad3590), the
 * angle (degrees) into w; 0 with the axis untouched for no turn, else the
 * axis made unit length (zero when it has none) and 1 (called from six
 * sites) */
// NONMATCHING: 91/100, size equal (round 1203S, three compiles): only the axis's sum of squares, y*y + (x*x + z*z) here
// by the MachineCombiner where the base keeps (y*y + x*x) + z*z. Round 1208S compiled the reciprocal root made before
// the compare (`const float inverse = 1.0f / sqrtf(length2);` then the select): the sums become the base's, but
// CodeGenPrepare's sinkSelectOperand sinks the single-use fdiv into the select's arm, so the root is a sqrt estimate
// then vdivss (442 bytes) instead of the base's vrsqrtss step; the base's select kept fdiv and sqrt in one block.
int FUN_014312a0(const Float4 &rotation, Float4 &axisAngle) /* derived name */
{
    Vec4 q;
    lane(q, 0) = rotation.x;
    lane(q, 1) = rotation.y;
    lane(q, 2) = rotation.z;
    lane(q, 3) = rotation.w;
    makeWPositive(q);
    const float w = lane(q, 3);
    axisAngle.w = acosf(clamp0113f6f0(w, -1.0f, 1.0f)) * (2.0f * 180.0f / 3.14159265f);
    if (w >= 1.0f)
        return 0;
    const float x = lane(q, 0);
    const float y = lane(q, 1);
    const float z = lane(q, 2);
    const float length2 = x * x + y * y + z * z;
    const float scale = length2 < 1e-30f ? 0.0f : 1.0f / sqrtf(length2);
    axisAngle.x = x * scale;
    axisAngle.y = y * scale;
    axisAngle.z = z * scale;
    return 1;
}
