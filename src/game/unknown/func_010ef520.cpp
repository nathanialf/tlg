/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_object016c1520.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_holder01384780.h"
#include "tlg_game_mutex.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_device_thunk.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_clamp.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_reach013ff4e0.h"
#include "tlg_game_limb01459630.h"

/* derived names: FUN_010ef520 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c8d6b[18];

Name D_5ad2850(D_15cb5dd, false);
Name D_5ad2854(D_15cb5e6, false);

/* FUN_0140d5c0: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_010d9730, FUN_0140d390). */
template void Array05943280<Element0140d5c0>::resize(unsigned);

/* FUN_0140d8d0 */
template void Array05943280<FrameEntry010ef520>::resize(unsigned);

/* FUN_0140d2b0. Kept out of line (docs/DECISIONS.md D106), as this
 * constructor's copy in func_00fda5c0.cpp is (FUN_013e72e0): the base calls
 * it at both of its uses (0x10da440 and 0x10da480, in Object016c1520's
 * constructor) and the eight files' copies at all of their 24, and no caller
 * holds the body in line; without the mark this build puts it into both.
 * Not excluded: the body costs 220 of the 225 the unit's inliner allows, so
 * an original dearer by one instruction that the link removes would be
 * called at every site as well */
NOINLINE FrameSet010ef520::FrameSet010ef520()
{
    frames.resize(4);
}

/* derived name: FUN_010ef6e0 makes every frame set of a poser (tlg_game_frames013fb310.h)
 * 3 frames long, the array's resize in line with this file's VECTOR_W (its
 * callers FUN_010d9730 and FUN_010dbbd0 are not written) */
void FUN_010ef6e0(FramePoser013fccf0 *self) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(3);
}

/* derived name: slot 0 of Object016d5a48, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5a48
 * (tlg_game_object0140dc00.h) */
void Object016d5a48::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* derived name: slot 3 of Object016d5a70, its key function: the base holds
 * one body for it and 18 other slots (FUN_014328e0, leaf_014328e0.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Track016d5a70 */
void Object016d5a70::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: slot 3 of Object016d5ac0, its key function, as
 * Object016d5a70's above: the vtable emitted here, merged by the link stage
 * with the identical one of Track016d5ac0 */
void Object016d5ac0::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* FUN_01411be0: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5a48::Object016d5a48(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        frames40[key].resetSecond();
    }
}

/* FUN_0140d390: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6 (FUN_01415cb0's body with this file's
 * part and element). Called twice by the holder's constructor FUN_010d9730 */
Object016d5a70::Object016d5a70()
    : Object016d5a48(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108()
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0.0f;
    unknowne8 = 1;
    unknowne0 = 2;
    unknowne4 = 0;
    recordsc8.resize(2);
    unknown110[0] = 0.98f;
    unknown110[1] = 0.992f;
    unknown110[2] = 0.25f;
    unknown110[3] = 0.35f;
    slot6();
}

/* FUN_0140d6a0: the same over the other class, two frame entries, then
 * slot 10 (FUN_01415fc0's body) */
Object016d5ac0::Object016d5ac0()
    : Object016d5a48(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c()
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0.0f;
    unknowne8 = 1;
    unknowne0 = 2;
    unknowne4 = 0;
    entries.resize(2);
    unknown114 = 0.25f;
    unknown118 = 0.35f;
    slot10();
}

/* derived names: the types of the four components an object of
 * Object016c1520 finds on its node (FUN_010e9860) */
extern Type00503fb0 *D_57db090;
extern Type00503fb0 *D_5814678;
extern Type00503fb0 *D_5814e08;
extern Type00503fb0 *D_5829020;

/* derived names: the worker a run hands its pass to while the owner keeps
 * its objects waiting: an event flag set (bit 0) for it, a semaphore waited
 * on for its answer, then, under the mutex, the count of the passes asked
 * one less (0x10e9ec4 to 0x10e9f49; the call at 0x10e9ed5 is the PLT entry
 * of sceKernelSetEventFlag) */
extern Holder01384780 D_5823558;
extern Holder013847b0 D_5823568;
extern Mutex013847e0 D_5823570;
extern int D_58235a8;

/* derived names: what FUN_010ef7f0 is handed for an element of the run's
 * array (0x10ea40d: its pointer and count, a zero and its int at +0x14) */
struct View010ef7f0 { /* derived name */
    void *data;
    int count;
    int unknownc;
    int unknown10;
};

void FUN_010ef7f0(View010ef7f0 *view); /* derived name: not traced */

/* derived names: an object of Object016c1520 bound to the context's node in
 * its first pass 1: the components of the four types, the node, the
 * owner's pointer at +0xb8 and its waiter, the object entered in the
 * owner's array of references (0x10e9bf0 to 0x10e9e66) */
static void bind(Object016c1520 *object, Context016b4560 *context) /* derived name */
{
    Object016b85e0 *node = context->node;
    object->componentc0 = node->component(D_57db090);
    object->node240 = node;
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(object->owner.get());
    object->unknown248 = holder->unknownb8;
    holder->held.add(Ref00503fb0<Object016b9108>(object));
    object->componentc8 = node->component(D_5814678);
    object->componentd0 = node->component(D_5814e08);
    object->componentd8 = node->component(D_5829020);
    object->owner250 = static_cast<Owner00f707b0 *>(object->owner.get());
    object->waiter258 = object->owner250->unknown188;
}

/* derived names: the object's run in a pass of the maker's slot 5, inlined
 * there (a file's static with one caller): bound in its first pass 1, then,
 * while the owner lets it, its slots and rates set up and the pass run; an
 * owner that holds its objects has the pass handed to the worker instead */
static void run(Object016c1520 *object, Context016b4560 *context) /* derived name */
{
    const int pass = context->pass678;
    if (pass == 1) {
        if (!object->bound224)
            bind(object, context);
    } else if (!object->active220)
        return;
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(object->owner.get());
    if (!holder || !object->componentc0)
        return;
    if (holder->unknownb0 || object->unknown1ac) {
        if (pass == 2)
            return;
        Waiter010e9860 *waiter = object->waiter258;
        if (waiter->unknownaf28) {
            scePthreadSelf(); /* asked before the flag and not kept (0x10e9ec4) */
            sceKernelSetEventFlag(D_5823558.handle, 1);
            sceKernelWaitSema(D_5823568.handle, 1, 0);
            {
                MutexLock013847e0 lock(D_5823570);
                --D_58235a8;
            }
            waiter->unknownaf2c = 1;
        }
        return;
    }
    object->FUN_013cd810(context, holder, object->name210, pass != 2);
    if (pass == 1 && !object->bound224) {
        holder->startRate(object->name210);
        object->readRate();
        object->makeSlots();
        object->FUN_010dbbd0();
        object->active220 = 1;
    } else {
        object->readRate();
        object->resetSlots();
    }
    if (object->done214)
        return;
    if (pass == 1) {
        object->FUN_010ddf10();
        const int count = object->array108.size();
        for (int i = 0; i < count; ++i) {
            Element013cd320 &element = object->array108[i];
            if (element.unknown8) {
                View010ef7f0 view = {element.unknown0, element.unknown8, 0, element.unknown14};
                FUN_010ef7f0(&view);
            }
            if (object->array108[i].unknown20)
                object->FUN_013cdc40(&object->array108[i]);
        }
    } else
        object->FUN_013cd5c0();
    if (pass == 2 && !object->bound224)
        object->bound224 = 1;
}

/* derived names: slot 5, the slot 5 of FUN_00fc5680 (leaf_00fc5a20.cpp) for
 * the objects of Object016c1520's type, the object's run inlined */
// NONMATCHING: 450/766 in a mini module (3118 bytes, base 3137): the rate's 1/30 and 30.0f are stored as one paired qword (movabs) where the base keeps two dword stores, and the values' 0x1c clear is cut short by the stores after it (one vmovups where the base has two overlapping); the rate push's growth reads the block's owner with the null default (`cmp edx, 0xa`, the open split of tlg_game_block.h); the slot loop has two first iterations peeled where the base has three; register choices around them
void Object016c1558::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c1520 *object = static_cast<Object016c1520 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c1520 *>(D_5945a38->object(Name(), D_5ad1ef8.first));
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
        run(object, context);
}

/* derived names: sixteen floats returned by value, four rows */
struct Rows0134b9f0 { /* derived name */
    Float4Data rows[4];
};

/* derived name: the rotation of a quaternion as four rows (not written) */
void FUN_0134b9f0(Rows0134b9f0 *rows, const Float4Data &q); /* derived name: func_00315310.cpp */

/* the origin and no turn */
inline Pose016c1520::Pose016c1520() : position(0.0f, 0.0f, 0.0f, 0.0f)
{
    rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
}

/* the poses from +0x4b0 (inlined in FUN_010d9730) */
inline Poses016c1520::Poses016c1520() : unknown0(_mm_setzero_ps()), unknowndc(0.5f), unknowne0(0.5f)
{
    const Float4A w(VECTOR_W);
    poses10[3].position = w;
    poses10[3].rotation = w;
    poses10[5].position = poses10[3].position;
    poses10[5].rotation = poses10[3].rotation;
    poses10[4].position = poses10[3].position;
    poses10[4].rotation = poses10[3].rotation;
    poses10[2].position = poses10[3].position;
    poses10[2].rotation = poses10[3].rotation;
    unknownd0 = 0;
    unknowne4 = 2;
    unknowne6 = 2;
    unknownd8 = 0;
    unknownd4 = 0;
}

/* the head of a chain (inlined in FUN_010d9730) */
inline ChainBase016c1520::ChainBase016c1520(int count, int count2, Point016c1520 *points)
    : unknown0(_mm_setzero_ps()), unknown10(VECTOR_W.v), radius(5.5f), count(count), count2(count2),
      points(points)
{
}

/* the fields at +0x5530 (inlined in FUN_010d9730) */
inline Points5530016c1520::Points5530016c1520() : unknown30(0)
{
    /* the pointer is cleared ahead of the ints (0x10da396, 0x10da3a8), then
     * VECTOR_W read once and stored to both points (0x10da3b8 to 0x10da3f2) */
    for (int i = 0; i < 11; ++i)
        unknown0[i] = 0;
    const Float4 w(VECTOR_W);
    point40 = w;
    point50 = w;
}

/* an index cleared, then a frame and a vector */
inline Bone016c1520::Bone016c1520()
    : index(0), unknown10(_mm_setzero_ps()), unknown20(VECTOR_W.v), unknown30(_mm_setzero_ps())
{
}

/* the identity from the unit's axes */
inline Matrix016d59e0::Matrix016d59e0()
{
    rows[0] = reinterpret_cast<const Float4A &>(VECTOR_X);
    rows[1] = reinterpret_cast<const Float4A &>(VECTOR_Y);
    rows[2] = reinterpret_cast<const Float4A &>(VECTOR_Z);
    rows[3] = reinterpret_cast<const Float4A &>(VECTOR_W);
}

/* the base of the member at +0x260 (inlined in FUN_010d9730) */
inline Object016d59b0::Object016d59b0()
    : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
      unknown40(_mm_setzero_ps()), unknown50(_mm_setzero_ps()), value(0.0f), time(0.0f),
      duration(0.75f), restarted(0)
{
}

/* the member at +0x260 (inlined in FUN_010d9730): the rows of the half turn
 * from -y to y and of its inverse, the conjugate */
inline Object016d59e0::Object016d59e0()
    : unknown70(0), unknown80(_mm_setzero_ps()), unknown90(VECTOR_W.v), unknowna0(VECTOR_Y),
      unknownb0(0x2000000), unknownb4(-1), unknowne8(0), unknown140(VECTOR_Y), unknown150(7.5f)
{
    unknowne8 = 0;
    unknownec = 0;
    array110.clear();
    const Float4 y(VECTOR_Y);
    Object0020d4b0 turn;
    FUN_00208b90(&turn, -y.x, -y.y, -y.z, unknown140.x, unknown140.y, unknown140.z);
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, turn.rotation.xyzw);
    turn1a0.set(rows);
    Float4Data inverse = {-turn.rotation.xyzw.x, -turn.rotation.xyzw.y, -turn.rotation.xyzw.z,
                          turn.rotation.xyzw.w};
    FUN_0134b9f0(&rows, inverse);
    turn160.set(rows);
    unknown130 = 0;
}

/* derived names: FUN_010d9730, the holder's constructor (made by
 * FUN_010d55c0 in a 0x6040-byte block): the two bases, the tuning values,
 * the members built in member order, then the flags, the Name from a string
 * and the pointers after it (Object016c1280's constructor,
 * func_0108cf60.cpp, with this class's members) */
// NONMATCHING: every member from +0x194 to the end written in the base's
// order (round 992C): 6912 bytes for 6704 in a probe module (with
// leaf_00c1b7f0.cpp and leaf_0139e0d0.cpp), every call the base's but two.
// Residual: (a) FrameSet010ef520's constructor (FUN_0140d2b0) inlined at
// +0x5670 and +0x56d0, two calls in the base; (b) store widths: the float
// pairs at +0x58c, +0x1a90 and +0x54f0 one 64-bit store here, two in the
// base, and the two shorts at +0x594 two stores here, one in the base; (c)
// the base reads VECTOR_Y once for +0x3a0 and the turn's last three
// arguments and keeps it across the arrays' thread reads, here they are
// read again; (d) array110's clear() keeps its capacity test here,
// the base stores the count only; then the registers.
// Round 1902C (Float4A's subscript constructor, Frame016c1128's _mm_store_ps): single-unit
// 6234 bytes, 10/1133 (the probe module not re-measured).
Object016c1520::Object016c1520(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1ac(0), rate1b0(0), rate1b4(0), unknown1c0(),
      unknown1d4(0), unknown1d8(-1), unknown1dc(-1), unknown1e0(0.2f), unknown1e4(0.24f),
      unknown1e8(0.462f), unknown1ec(0), unknown1f0(1.35f), unknown1f4(5.4f), unknown1f8(0.75f),
      unknown1fc(3.0f), unknown200(0.7f), unknown204(3.0f), unknown208(1.0f), unknown20c(3.4f),
      unknown460(0.3f), unknown464(10.0f / 3.0f), unknown470(_mm_setzero_ps()), unknown480(0)
{
    done214 = false;
    unknown218 = -1;
    unknown21c = -1;
    active220 = 0;
    bound224 = 0;
    name210 = Name(D_15c8d6b, false);
    registry = 0;
    node240 = 0;
    unknown248 = 0;
}

/* derived name: a row set to the cross product of two directions, w zero
 * (the three products made before the row is written) */
static inline void setCross(Float4Data &row, const Float4Data &u, const Float4Data &v)
{
    const float x = u.y * v.z - u.z * v.y;
    const float y = u.z * v.x - u.x * v.z;
    const float z = u.x * v.y - u.y * v.x;
    row.x = x;
    row.y = y;
    row.z = z;
    row.w = 0.0f;
}

/* FUN_014119e0: the joints spread evenly over the arc, centred on zero; each
 * joint's three rows are planes, a normal and the plane's distance: the first
 * through the direction to its middle, facing back, the second and third
 * through the origin, the cross products of the directions to its start and
 * its end with this file's VECTOR_Y, the start's turned round and its w kept.
 * That the start's is a product turned round is read from the order of its y
 * lane (the cosine's product ahead of the sine's: 0x1411b3d to 0x1411b6b) */
void FUN_014119e0(Joint016c1520 *joints, int count, float degrees)
{
    const float step = degrees / count;
    const float half = degrees * 0.5f;
    const Float4Data &up = reinterpret_cast<const Float4Data &>(VECTOR_Y);
    Joint016c1520 *joint = joints;
    for (int i = 0; i < count; ++i, ++joint) {
        const float start = i * step - half;
        const float middle = start + step * 0.5f;
        const float end = start + step;
        const float toRadians = 3.14159265f / 180.0f;
        const Float4Data first = {sinf(start * toRadians), 0.0f, cosf(start * toRadians), 0.0f};
        const Float4Data centre = {sinf(middle * toRadians), 0.0f, cosf(middle * toRadians), 0.0f};
        const Float4Data last = {sinf(end * toRadians), 0.0f, cosf(end * toRadians), 0.0f};
        const float x = -centre.x;
        const float y = -centre.y;
        const float z = -centre.z;
        const Float4Data back = {x, y, z, -x * centre.x - y * centre.y - z * centre.z};
        joint->rows[0] = back;
        Float4Data side;
        setCross(side, first, up);
        const Float4Data inward = {-side.x, -side.y, -side.z, side.w};
        joint->rows[1] = inward;
        setCross(joint->rows[2], last, up);
    }
}

/* The magnitude written out, not fabsf: the library call's fold of
 * fabsf(x * x) to x * x (SimplifyLibCalls) would drop the base's mask of
 * each square; the select becomes the mask in code generation. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

static inline float quotientSquared(float n, float d) /* derived name */
{
    const float dd = d * d;
    return absolute(dd) > 1e-10f ? n * n / dd : 0.0f;
}

/* derived names: a reach of three lengths toward a direction: the reciprocal
 * length of the direction divided by the lengths component by component (a
 * copy of FUN_00fdad10, leaf_00fdad10.cpp, over this unit's constants).
 * Local to its unit, the two by reference: the link passes their lanes in
 * xmm0 to xmm5. Never inlined (D106): every call site a call (0x10ea946,
 * 0x10ea96e, 0x10f13f9, 0x140fbf5, 0x1415581, 0x141579b). */
static NOINLINE float FUN_010efc00(const Float4 &lengths,
                                   const Float4 &direction) /* derived name */
{
    if (!(absolute(lengths.x * direction.x + lengths.y * direction.y + lengths.z * direction.z) >
          1e-10f))
        return 0.0f;
    const float qx = quotientSquared(direction.x, lengths.x);
    const float qy = quotientSquared(direction.y, lengths.y);
    const float qz = quotientSquared(direction.z, lengths.z);
    const float sum = qx + qy + qz;
    if (!(absolute(sum) > 1e-10f))
        return 0.0f;
    return 1.0f / sqrtf(sum < 0.0f ? 0.0f : sum);
}

/* derived name: a joint turned toward a point (leaf_01411710.cpp) */
void FUN_01411710(Frame016c1128 *frames, unsigned index, Float4A target); /* derived name */

/* derived name: the point at a distance along a frame's y axis (the axis in
 * a slot the frame below takes over: [rbp-0x70] at 0x10f119b and 0x10f1277) */
static inline Float4A pointAlong(const Frame016c1128 &frame, float distance) /* derived name */
{
    Float4A axis;
    FUN_013533f0(&axis, frame.unknown10.xyzw);
    return Float4A(frame.unknown0.x + distance * axis.x, frame.unknown0.y + distance * axis.y,
                   frame.unknown0.z + distance * axis.z, frame.unknown0.w);
}

/* derived name: a frame moved by an offset along its own axes (the offset
 * one vector of the pool, 0x10f1225; turned and added in a slot the
 * direction turned back takes over, [rbp-0x80] at 0x10f1283 and 0x10f138a) */
static inline void moveBy(Frame016c1128 &frame, const Vector4 &offset) /* derived name */
{
    Float4A point;
    _mm_store_ps(&point.x, offset.v);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    const float x = point.x + frame.unknown0.x;
    const float y = point.y + frame.unknown0.y;
    const float z = point.z + frame.unknown0.z;
    point.x = x;
    point.y = y;
    point.z = z;
    frame.unknown0 = static_cast<const Float4Data &>(point);
}

/* derived name: where a hand is held by the reach from its shoulder: the
 * shoulder at a fixed offset in the body's frame, the distance past the
 * reach FUN_010efc00 gives for the direction eased in (softness 0.1); false
 * when the hand is on the shoulder. The shoulder's frame ends here: the
 * matrix after it has its slot ([rbp-0x70], 0x10f157f) */
static inline bool heldByReach(Float4A &held, const Frame016c1128 &body,
                               const Float4A &hand) /* derived name */
{
    Frame016c1128 shoulder = body; /* derived name */
    moveBy(shoulder, Vector4(0.529f, -0.509f, 0.0f, 1.0f));
    const Float4A from = shoulder.unknown0; /* derived name */
    const float dx = hand.x - from.x;
    const float dy = hand.y - from.y;
    const float dz = hand.z - from.z;
    const float length = sqrtf(dx * dx + dy * dy + dz * dz);
    if (length < 1e-10f)
        return false;
    const float scale = 1.0f / length;
    const Float4A direction(scale * dx, scale * dy, scale * dz, hand.w);
    const Float4 back = turnedBack(shoulder.unknown10, direction);
    const float reach = FUN_010efc00(Float4(1.386f, 1.1f, 0.84f, 0.0f), back);
    const float distance = soften01401530(length - reach, 0.1f) + reach; /* derived name */
    held = Float4A(from.x + distance * direction.x, from.y + distance * direction.y,
                   from.z + distance * direction.z, from.w);
    return true;
}

/* derived name: the rotation that looks from a point to another with its up
 * toward a third, or this file's VECTOR_W when the matrix cannot be made
 * (func_00f909f0.cpp's lookAlong) */
static inline void lookAt(Float4A &rotation, const Float4A &up, const Float4A &from,
                          const Float4A &to, int axes) /* derived name */
{
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, from.x, from.y, from.z, to.x, to.y, to.z, axes)) {
        Vector4Loop q;
        matrix.getRotation(q);
        _mm_store_ps(&rotation.x, q.vector());
    } else {
        const Float4A unit(VECTOR_W);
        rotation.set(unit.x, unit.y, unit.z, unit.w);
    }
}

/* derived names: the current record's second joint held by the reach from
 * the shoulder and turned toward its third from there, its up a point six
 * units along its y axis; then blended with the frame it had by the weight
 * below 0.99999 and the first joint turned toward the result. Nothing when
 * the weight is below 1e-5 or the joint is on the shoulder. */
// NONMATCHING: 1602 bytes as the base, 229/297 by position, 251 of 296 aligned, in a mini module with
// leaf_01411710.cpp (round 2182C, 3 compiles; 1660 bytes, 18/297 before). The stack, every call and its
// arguments, the goal's pool vector (0x10f1225), the share multiplied out (0x10f149a) and all from
// 0x10f15a8 are the base's. Left: (1) registers of the three sums and the direction from 0x10f12a4: x, y,
// z in xmm6, xmm7, xmm0 there, xmm2, xmm6, xmm7 here, and the spills of the direction's lanes in the
// opposite order; (2) the ease's last sum: the base adds m1's term, p1's, then p0's, then m0's
// (0x10f1524 to 0x10f1531), the text of FUN_00f54a10 the points and the tangents apart; (3) the
// negative size's block after the first piece (`jb`, 0x10f1421), before it here.
void Object016d5a70::FUN_010f1150(float weight)
{
    if (weight < 1e-5f)
        return;
    const Frame016c1128 saved = recordsc8.at(unknowne8).frame20;
    const Float4A tip = pointAlong(recordsc8.at(unknowne8).frame20, 6.0f); /* derived name */
    const Float4A position = recordsc8.at(unknowne8).frame20.unknown0;
    Float4A held; /* derived name */
    if (!heldByReach(held, frame60, position))
        return;
    recordsc8.at(unknowne8).frame20.unknown0 = static_cast<const Float4Data &>(held);
    Element0140d5c0 &aimed = recordsc8.at(unknowne8);
    lookAt(aimed.frame20.unknown10.xyzw, tip, held, aimed.frame40.unknown0, 1);
    if (weight < 0.99999f) {
        Element0140d5c0 &blended = recordsc8.at(unknowne8);
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, saved, blended.frame20, weight);
        setFrame(blended.frame20, between);
    }
    Element0140d5c0 &last = recordsc8.at(unknowne8);
    FUN_01411710(&last.frame0, 0, last.frame20.unknown0);
}

/* derived name: a value moved toward a target at a speed (leaf_010f2570.cpp) */
void FUN_010f2570(float *value, float target, float speed, float step); /* derived name */

/* derived names: the clock FUN_0140fb50's context points to at +0x10 */
struct Clock0140fb50 { /* derived name */
    u8 unknown0[0x14];
    float step14; /* +0x14: the frame's step */
};

/* derived names: the scene the context points to at +0x70 */
struct Scene0140fb50 { /* derived name */
    u8 unknown0[0x1a58];
    int unknown1a58; /* +0x1a58: set: the height taken at once */
};

/* derived names: the context FUN_010ddf10 hands FUN_0140f890 and FUN_0140fb50 (r8) */
struct Context0140fb50 { /* derived name */
    u8 unknown0[0x10];
    Clock0140fb50 *clock10; /* +0x10 */
    u8 unknown18[0x28];
    Float4A side40; /* +0x40: an element's x axis when its direction is lost */
    u8 unknown50[0x20];
    Scene0140fb50 *scene70; /* +0x70 */
};

/* derived names: one 0x50-byte element of Object016c1520's array at +0x490
 * (FUN_010ddf10 passes elements 0 to 4) */
struct Element0140fb50 {   /* derived name */
    Float4A position0;     /* +0x0 */
    Quaternion rotation10; /* +0x10 */
    Float4Data lengths20;  /* +0x20: the reach along each axis, copied whole (0x140fbb4) */
    u8 unknown30[0x4];
    float unknown34; /* +0x34: added to the reach */
    u8 unknown38[0x8];
    int aimed40;    /* +0x40: 1 when the height came from the two points */
    float reach44;  /* +0x44 */
    float height48; /* +0x48 */
    float height4c; /* +0x4c: eased toward +0x48 */
};

/* derived name: a copy of FUN_00f51a20 (leaf_010f17a0.cpp) */
void FUN_010f17a0(Float4 &out, const Float4 &v, float nx, float ny, float nz); /* derived name */

/* derived name: a matrix's row as four floats */
static inline Float4A &rowOf(Matrix010c25d0 &matrix, int index) /* derived name */
{
    return reinterpret_cast<Float4A &>(matrix.rows[index]);
}

/* derived name: a matrix's row by value, made from its four lanes in turn: FUN_0140f890's
 * first arm reads two rows whole ahead of their cross product (0x140f986 to 0x140f99f). The
 * getter is inferred: one site */
static inline Float4A row(const Matrix010c25d0 &matrix, int index) /* derived name */
{
    const Vec4 &lanes = matrix.rows[index];
    return Float4A(lane(lanes, 0), lane(lanes, 1), lane(lanes, 2), lane(lanes, 3));
}

/* derived name: a matrix's rows set to this file's axes and VECTOR_W */
static inline void setAxes(Matrix010c25d0 &matrix) /* derived name */
{
    rowOf(matrix, 0) = VECTOR_X.floats();
    rowOf(matrix, 1) = VECTOR_Y.floats();
    rowOf(matrix, 2) = VECTOR_Z.floats();
    rowOf(matrix, 3) = VECTOR_W.floats();
}

/* derived name: a matrix's rotation by value (a slot for each of its two
 * sites below, 0x140f955 and 0x140fa2c) */
static inline Quaternion rotationOf(const Matrix010c25d0 &matrix) /* derived name */
{
    Quaternion rotation;
    FUN_013cee80(&rotation.xyzw.x, &matrix);
    return rotation;
}

/* derived names: an element put at a position and turned: its y axis `up`,
 * its x axis the direction with its part along `up` removed, or the
 * context's where less than 1e-5 of it is left, its z axis their cross
 * product. Its reach along x is 0.8 of the direction's length, or 0.75;
 * 0.285 along y and 0.75 along z. Called from 5 sites in FUN_010ddf10. */
void FUN_0140f890(Element0140fb50 *self, const Float4A &position, const Float4 &direction,
                  const Float4A &up, Context0140fb50 *context) /* derived name */
{
    self->position0 = position;
    Float4 across;
    FUN_010f17a0(across, direction, up.x, up.y, up.z);
    const float length = sqrtf(across.x * across.x + across.y * across.y + across.z * across.z);
    if (length < 1e-5f) {
        Matrix010c25d0 matrix;
        setAxes(matrix);
        rowOf(matrix, 0) = context->side40;
        rowOf(matrix, 1) = up;
        setCross(rowOf(matrix, 2).data(), row(matrix, 0), row(matrix, 1));
        rowOf(matrix, 3) = Float4A(VECTOR_W);
        self->rotation10 = rotationOf(matrix);
        self->lengths20.x = 0.75f;
        self->lengths20.y = 0.285f;
        self->lengths20.z = 0.75f;
    } else {
        const float scale = 1.0f / length;
        const Float4A side(across.x * scale, across.y * scale, across.z * scale, across.w);
        Matrix010c25d0 matrix;
        setAxes(matrix);
        rowOf(matrix, 0) = side;
        rowOf(matrix, 1) = up;
        setCross(rowOf(matrix, 2).data(), side, up);
        rowOf(matrix, 3) = Float4A(VECTOR_W);
        self->rotation10 = rotationOf(matrix);
        self->lengths20.x = length * 0.8f;
        self->lengths20.y = 0.285f;
        self->lengths20.z = 0.75f;
    }
}

/* derived name: from the reach in this file's VECTOR_Y turned back by the
 * element's rotation: when `aimed`, the height `from` takes toward `to` by
 * the angle the line between them makes with the vertical (35 to 85
 * degrees), else the reach itself; then eased into +0x4c (at once when the
 * scene says so). Called from 5 sites in FUN_010ddf10. */
void FUN_0140fb50(Element0140fb50 *self, const Float4 &from, const Float4 &to, int aimed,
                  Context0140fb50 *context) /* derived name */
{
    self->aimed40 = 0;
    const Float4 back = turnedBack(self->rotation10, Float4A(VECTOR_Y));
    const Float4 lengths(self->lengths20);
    const float reach = FUN_010efc00(lengths, back);
    self->reach44 = reach + 7.5f + self->unknown34;
    float height;
    if (aimed) {
        const Float4 start(from);
        const float dx = to.x - start.x;
        const float dy = to.y - start.y;
        const float dz = to.z - start.z;
        const float length = sqrtf(dx * dx + dy * dy + dz * dz);
        const float dot =
            dx * lane(VECTOR_Y.v, 0) + dy * lane(VECTOR_Y.v, 1) + dz * lane(VECTOR_Y.v, 2);
        const float cosine = std::max(dot / length, 0.0f);
        const float degrees = acosf(clampTo(cosine, -1.0f, 1.0f)) * 57.295776f;
        self->aimed40 = 1;
        height = (clampTo(degrees, 35.0f, 85.0f) - 35.0f) / 50.0f * reach + start.y;
    } else {
        height = self->reach44;
    }
    self->height48 = height;
    if (context->scene70->unknown1a58 != 0) {
        self->height4c = height;
    } else {
        const float step = context->clock10->step14;
        FUN_010f2570(&self->height4c, height, height > self->height4c ? 2.25f : 6.75f, step);
    }
}

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* the keys set from the current record: its two lengths measured again (as
 * FUN_0140f370 ends), the first and second keys' rotations solved by
 * FUN_00f53f00 for the first length about this file's VECTOR_Z and the third
 * and fourth keys' for the second about its opposite (w kept: `xor` of three
 * lanes at 0x14102d4..0x14102ea), each pair's first then turned by the
 * record's rotation before it (the joint's, the first frame's) and the second
 * by the first; the fifth key takes the second frame's rotation, the first key
 * the joint's position, and each key after it is laid out from the one
 * before. Every access re-reads the record (0x1410237, 0x1410293) */
void Object016d5a70::FUN_01410130()
{
    Element0140d5c0 &record = recordsc8.at(unknowne8);
    record.lengths[0] = distance(record.frame20.unknown0, record.frame0.unknown0);
    record.lengths[1] = distance(record.frame40.unknown0, record.frame20.unknown0);
    const float firstReach = recordsc8.at(unknowne8).lengths[0]; /* derived name */
    FUN_00f53f00(values80[1], values80[2], firstReach, Float4(VECTOR_Z),
                 frames40.at(0).unknown10.xyzw, frames40.at(1).unknown10.xyzw);
    const float secondReach = recordsc8.at(unknowne8).lengths[1]; /* derived name */
    FUN_00f53f00(values80[3], values80[4], secondReach, oppositeZ(), frames40.at(2).unknown10.xyzw,
                 frames40.at(3).unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(0).unknown10.xyzw, recordsc8.at(unknowne8).frame0.unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, frames40.at(0).unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(2).unknown10.xyzw, recordsc8.at(unknowne8).frame20.unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(3).unknown10.xyzw, frames40.at(2).unknown10.xyzw);
    frames40.at(4).unknown10 = recordsc8.at(unknowne8).frame40.unknown10;
    _mm_store_ps(&frames40.at(0).unknown0.x,
                 _mm_load_ps(&recordsc8.at(unknowne8).frame0.unknown0.x));
    layKey(1);
    layKey(2);
    layKey(3);
    layKey(4);
}

/* slot 6: the current entry's second frame turned from the direction to
 * its third frame toward the direction to the target's position, then its
 * third frame the target and its fourth the next (FUN_014622f0's body,
 * func_011af640.cpp) */
void Object016d5ac0::FUN_01413df0(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry010ef520 &entry = entries.at(unknowne8);
    const Float4A &second = entry.frames[1].unknown0; /* derived name */
    const Float4 origin(second.x, second.y, second.z, second.w);
    Float4 from = direction(origin, entry.frames[2].unknown0);
    Float4 to = direction(origin, target.unknown0);
    Float4A turn;
    FUN_01401f60(&turn, &from, to);
    FUN_013cf1d0(&entries.at(unknowne8).frames[1].unknown10.xyzw, turn);
    setFrame(entries.at(unknowne8).frames[2], target);
    setFrame(entries.at(unknowne8).frames[3], next);
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_010f1e40(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const Float4A to = relativeTo(*target, x, y, z);
    Float4A up = relativeTo(*vector, x, y, z);
    const float dot = to.x * up.x + to.y * up.y + to.z * up.z;
    const float lengths =
        sqrtf(lengthSquared(to.x, to.y, to.z)) * sqrtf(lengthSquared(up.x, up.y, up.z));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.295776f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const Vector0077bac0 turned =
            toUp * Vector0077bac0(up) + toAxis * Vector0077bac0(axisX, axisY, axisZ);
        up.set(turned.x, turned.y, turned.z, vector->w);
        makeUnit(up);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}

/* slot 5, FUN_014123d0: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5a70::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown110[2];
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown110[3];
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}

/* slot 7, FUN_01413fe0: FUN_013ff4e0's body (func_0108cf60.cpp) */
void Object016d5ac0::slot7(const Frame016c1128 &target)
{
    const Float4A &goal = target.unknown0;                          /* derived name */
    const Float4A &root = entries.at(unknowne8).frames[1].unknown0; /* derived name */
    Float4 toEnd(relativeTo(entries.at(unknowne8).frames[3].unknown0, root.x, root.y,
                            root.z));                                         /* derived name */
    Float4 toGoal(goal.x - root.x, goal.y - root.y, goal.z - root.z, goal.w); /* derived name */
    const float endLength = sqrtf(lengthSquared(toEnd.x, toEnd.y, toEnd.z));
    const float goalLength = sqrtf(lengthSquared(toGoal.x, toGoal.y, toGoal.z));
    if (endLength > 1e-10f) {
        const float scale = 1.0f / endLength;
        const float x = scale * toEnd.x, y = scale * toEnd.y, z = scale * toEnd.z;
        toEnd.x = x;
        toEnd.y = y;
        toEnd.z = z;
    }
    if (goalLength > 1e-10f) {
        const float scale = 1.0f / goalLength;
        const float x = scale * toGoal.x, y = scale * toGoal.y, z = scale * toGoal.z;
        toGoal.x = x;
        toGoal.y = y;
        toGoal.z = z;
    }
    const float stretch = endLength <= 1e-10f ? 1.0f : goalLength / endLength; /* derived name */
    {
        Float4A turn;
        FUN_01401f60(&turn, &toEnd, toGoal);
        FUN_013cf1d0(&entries.at(unknowne8).frames[1].unknown10.xyzw, turn);
        takeOff(entries.at(unknowne8).frames[2].unknown0, entries.at(unknowne8).frames[1].unknown0);
        turnBy(entries.at(unknowne8).frames[2].unknown0, turn);
        scaleBy(entries.at(unknowne8).frames[2].unknown0, stretch);
        putOn(entries.at(unknowne8).frames[2].unknown0, entries.at(unknowne8).frames[1].unknown0);
        FUN_013cf1d0(&entries.at(unknowne8).frames[2].unknown10.xyzw, turn);
    }
    FUN_01413ca0(entries.at(unknowne8).frames, 2, goal);
    Frame016c1128 &middle = entries.at(unknowne8).frames[2];      /* derived name */
    const AxisValue01353470 along = axisX(middle.unknown10.xyzw); /* derived name */
    const float backX = values80[4] * along.x, backY = values80[4] * along.y,
                backZ = values80[4] * along.z; /* derived names */
    middle.unknown0 = Float4A(goal.x - backX, goal.y - backY, goal.z - backZ, goal.w);
    if (endLength > 1e-10f) {
        const float part = (stretch - 1.0f) * 0.5f + 1.0f;                /* derived name */
        const Float4A &first = entries.at(unknowne8).frames[1].unknown0;  /* derived name */
        const Float4A &second = entries.at(unknowne8).frames[2].unknown0; /* derived name */
        const Float4 start(first);                                        /* derived name */
        const float dx = second.x - start.x, dy = second.y - start.y, dz = second.z - start.z;
        const float x = dx * part, y = dy * part, z = dz * part;
        Float4 toPole;                                                           /* derived name */
        const Float4A stretched(first.x + x, first.y + y, first.z + z, first.w); /* derived name */
        const Float4 origin(goal);                                               /* derived name */
        toPole = direction(origin, stretched);
        Float4 toMiddle(second.x - goal.x, second.y - goal.y, second.z - goal.z,
                        second.w); /* derived name */
        makeUnit(toMiddle);
        const Float4 from(toMiddle); /* derived name */
        const float cosine = toPole.x * from.x + toPole.y * from.y + toPole.z * from.z;
        const float angle =
            acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
        Float4A bend; /* derived name */
        if (angle > 12.0f) {
            const float eased = softLimit01403bc0(angle, 12.0f, 20.0f); /* derived name */
            FUN_01401f60(&bend, &from, toPole);
            bend = scaledTurn(bend, eased / angle);
            toPole = turned(bend, toMiddle);
        }
        const Float4A swung(toPole);                           /* derived name */
        Frame016c1128 &bent = entries.at(unknowne8).frames[2]; /* derived name */
        const float outX = values80[4] * swung.x, outY = values80[4] * swung.y,
                    outZ = values80[4] * swung.z; /* derived names */
        bent.unknown0 = Float4A(goal.x + outX, goal.y + outY, goal.z + outZ, goal.w);
        const AxisValue01353470 axis = axisX(entries.at(unknowne8).frames[2].unknown10.xyzw);
        FUN_01401f60(&bend, &axis, reversed(swung));
        FUN_013cf1d0(&entries.at(unknowne8).frames[2].unknown10.xyzw, bend);
    }
    FUN_01413ca0(entries.at(unknowne8).frames, 1, entries.at(unknowne8).frames[2].unknown0);
    setFrame(entries.at(unknowne8).frames[3], target);
}

/* slot 9, FUN_01414a10: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5ac0::slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown114;
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown118;
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}

/* FUN_01400700's twin over this file's entry and VECTOR_Z: the current
 * entry's frames given to the keys (func_0108cf60.cpp) */
void Object016d5ac0::FUN_014113d0()
{
    const Float4A &second = entries.at(unknowne8).frames[1].unknown0; /* derived name */
    const Float4A &third = entries.at(unknowne8).frames[2].unknown0;  /* derived name */
    entries.at(unknowne8).unknown80 =
        sqrtf(lengthSquared(third.x - second.x, third.y - second.y, third.z - second.z));
    const float reach = entries.at(unknowne8).unknown80; /* derived name */
    FUN_00f53f00(values80[2], values80[3], reach, Float4(VECTOR_Z), frames40.at(1).unknown10.xyzw,
                 frames40.at(2).unknown10.xyzw);
    frames40.at(0).unknown10 = entries.at(unknowne8).frames[0].unknown10;
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, entries.at(unknowne8).frames[1].unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(2).unknown10.xyzw, frames40.at(1).unknown10.xyzw);
    frames40.at(3).unknown10 = entries.at(unknowne8).frames[2].unknown10;
    frames40.at(4).unknown10 = entries.at(unknowne8).frames[3].unknown10;
    frames40.at(0).unknown0 = entries.at(unknowne8).frames[0].unknown0;
    layKey(1);
    layKey(2);
    layKey(3);
    layKey(4);
}

/* derived names: FUN_01459630's body (func_011af640.cpp) over this file's
 * class and record */
void Object016d5a70::FUN_0140de30(int side)
{
    for (unsigned i = 0; i < count; ++i) {
        FrameSet00fda5c0 &set = sets28.at(i);
        takeRestPose(model, set.frames.at(side), values10.at(i));
    }
    for (int k = 0; k < 5; ++k)
        valuesf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108[0] = valuesf0.at(1) + valuesf0.at(2);
    unknown108[1] = valuesf0.at(3) + valuesf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    Float4A offset;
    for (int i = 1; i < 5; ++i) {
        Frame016c1128 &frame = frames40.at(i);
        const Frame016c1128 parent(frames40.at(i - 1));
        const Frame016c1128 &local = sets28.at(i).frames.at(side);
        Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                             static_cast<const Float4Data &>(parent.unknown10.xyzw));
        offset = static_cast<const Float4Data &>(local.unknown0);
        FUN_0134b990(&placed.unknown10.xyzw, &offset);
        const float px = parent.unknown0.x;
        const float py = parent.unknown0.y;
        const float pz = parent.unknown0.z;
        const float x = px + offset.x;
        const float y = py + offset.y;
        const float z = pz + offset.z;
        placed.unknown0.x = x;
        placed.unknown0.y = y;
        placed.unknown0.z = z;
        FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
        frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                              static_cast<const Float4Data &>(placed.unknown10.xyzw));
    }
    recordsc8.at(unknowne4).frame0.unknown0 = frames40.at(0).unknown0;
    float *rotation0 = &recordsc8.at(unknowne4).frame0.unknown10.xyzw.x;
    const float x0 = frames40.at(0).unknown0.x;
    const float y0 = frames40.at(0).unknown0.y;
    const float z0 = frames40.at(0).unknown0.z;
    Vector4Loop aimed0;
    Float4A to0;
    _mm_store_ps(&to0.x, frames40.at(2).unknown0.vector());
    Float4A up0;
    _mm_store_ps(&up0.x, frames40.at(1).unknown0.vector());
    const AxisValue01353470 axis0 = axisY(frames40.at(0).unknown10.xyzw);
    FUN_010f1e40(&aimed0, &to0, &up0, x0, y0, z0, axis0.x, axis0.y, axis0.z);
    _mm_store_ps(rotation0, _mm_load_ps(aimed0.v));
    recordsc8.at(unknowne4).frame20.unknown0 = frames40.at(2).unknown0;
    float *rotation1 = &recordsc8.at(unknowne4).frame20.unknown10.xyzw.x;
    const float x1 = frames40.at(2).unknown0.x;
    const float y1 = frames40.at(2).unknown0.y;
    const float z1 = frames40.at(2).unknown0.z;
    Vector4Loop aimed1;
    Float4A to1;
    _mm_store_ps(&to1.x, frames40.at(4).unknown0.vector());
    Float4A up1;
    _mm_store_ps(&up1.x, frames40.at(3).unknown0.vector());
    const AxisValue01353470 axis1 = axisY(frames40.at(2).unknown10.xyzw);
    FUN_010f1e40(&aimed1, &to1, &up1, x1, y1, z1, axis1.x, axis1.y, axis1.z);
    _mm_store_ps(rotation1, _mm_load_ps(aimed1.v));
    Float4A &turned = recordsc8.at(unknowne4).frame20.unknown10.xyzw;
    const Float4A aim(turned);
    turned.set(aim.w, aim.z, -aim.y, -aim.x);
    recordsc8.at(unknowne4).frame40 = frames40.at(4);
    Element0140d5c0 &entry = recordsc8.at(unknowne4);
    entry.lengths[0] = distance(entry.frame20.unknown0, entry.frame0.unknown0);
    entry.lengths[1] = distance(entry.frame40.unknown0, entry.frame20.unknown0);
}

/* derived names: FUN_01459de0's body (func_011af640.cpp) over this file's
 * class and frame entry */
void Object016d5ac0::FUN_0140e5e0(int side)
{
    for (unsigned i = 0; i < count; ++i) {
        FrameSet00fda5c0 &set = sets28.at(i);
        takeRestPose(model, set.frames.at(side), values10.at(i));
    }
    for (int k = 0; k < 5; ++k)
        valuesf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108 = valuesf0.at(2) + valuesf0.at(3);
    unknown10c[1] = unknown108 + valuesf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    Float4A offset;
    for (int i = 1; i < 5; ++i) {
        Frame016c1128 &frame = frames40.at(i);
        const Frame016c1128 parent(frames40.at(i - 1));
        const Frame016c1128 &local = sets28.at(i).frames.at(side);
        Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                             static_cast<const Float4Data &>(parent.unknown10.xyzw));
        offset = static_cast<const Float4Data &>(local.unknown0);
        FUN_0134b990(&placed.unknown10.xyzw, &offset);
        const float px = parent.unknown0.x;
        const float py = parent.unknown0.y;
        const float pz = parent.unknown0.z;
        const float x = px + offset.x;
        const float y = py + offset.y;
        const float z = pz + offset.z;
        placed.unknown0.x = x;
        placed.unknown0.y = y;
        placed.unknown0.z = z;
        FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
        frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                              static_cast<const Float4Data &>(placed.unknown10.xyzw));
    }
    entries.at(unknowne4).frames[0] = frames40.at(0);
    entries.at(unknowne4).frames[1].unknown0 = frames40.at(1).unknown0;
    float *rotation = &entries.at(unknowne4).frames[1].unknown10.xyzw.x;
    const float x = frames40.at(1).unknown0.x;
    const float y = frames40.at(1).unknown0.y;
    const float z = frames40.at(1).unknown0.z;
    Vector4Loop aimed;
    Float4A to;
    _mm_store_ps(&to.x, frames40.at(3).unknown0.vector());
    Float4A up;
    _mm_store_ps(&up.x, frames40.at(2).unknown0.vector());
    const AxisValue01353470 axis = axisY(frames40.at(2).unknown10.xyzw);
    FUN_010f1e40(&aimed, &to, &up, x, y, z, axis.x, axis.y, axis.z);
    _mm_store_ps(rotation, _mm_load_ps(aimed.v));
    entries.at(unknowne4).frames[2] = frames40.at(3);
    entries.at(unknowne4).frames[3] = frames40.at(4);
    FrameEntry010ef520 &record = entries.at(unknowne4);
    unknown10c[0] = distance(record.frames[1].unknown0, record.frames[3].unknown0);
    record.unknown80 = distance(record.frames[2].unknown0, record.frames[1].unknown0);
}
