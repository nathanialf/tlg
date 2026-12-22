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
#include "tlg_game_axis01353470.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_clamp.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_reach013ff4e0.h"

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

/* FUN_0140d2b0 */
FrameSet010ef520::FrameSet010ef520()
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
    : Object016d5a48(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108(0)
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

/* FUN_0140d6a0: the same over the other class, two frame entries, then
 * slot 10 (FUN_01415fc0's body) */
Object016d5ac0::Object016d5ac0()
    : Object016d5a48(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c(0), unknown110(0)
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
inline Points5530016c1520::Points5530016c1520()
    : unknown0(), unknown30(0), point40(VECTOR_W), point50(point40)
{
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
    FUN_0134b9f0(&rows, turn.rotation);
    turn1a0.set(rows);
    Float4Data inverse = {-turn.rotation.x, -turn.rotation.y, -turn.rotation.z, turn.rotation.w};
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
 * joint's first row the direction to its middle turned back (w its length
 * squared), its second and third the cross products of this file's VECTOR_Y
 * with the directions to its start and its end */
// NONMATCHING: 101/111, 507 bytes as the base (4 compiles): the half arc read before the loop
// (both 0.5 products fold the constant, cookbook 3380's neighbour) and the joints walked by a stepped
// pointer (LSR's base at the row, cookbook 132) are the base's. Left: the first row's w, the base adds
// `sin * sin + cos * cos` in that order where Reassociate gives `cos * cos` first (the later call
// ranks higher, cookbook 36945), and this build reads the start's cosine before the first row's stores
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
        const Float4Data back = {-centre.x, -centre.y, -centre.z,
                                 centre.x * centre.x + centre.y * centre.y + centre.z * centre.z};
        joint->rows[0] = back;
        setCross(joint->rows[1], up, first);
        setCross(joint->rows[2], last, up);
    }
}

/* derived names: a reach of three lengths toward a direction (leaf_010efc00.cpp) */
float FUN_010efc00(float ax, float ay, float az, float bx, float by, float bz); /* derived name */
/* derived name: a point turned back by a rotation in place (leaf_0135b050.cpp) */
Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point); /* derived name */

/* derived names: the current record's frame pulled toward a goal held at a
 * fixed offset from the object's frame (the literal at 0x154f330 turned by
 * its rotation): the record's distance from the goal eased toward the reach
 * FUN_010efc00 gives for the direction turned back (the ease of
 * leaf_01401530.cpp, softness 0.1), its rotation aimed from the tip six
 * units along its y axis toward its +0x40 point, then blended with the frame
 * it had by the weight below 0.99999 and its joint turned toward the result.
 * Nothing when the weight is below 1e-5 or the goal is reached. */
// NONMATCHING: 1660 bytes for 1602, first difference at instruction 7 (round 1822F; 18/297); 1692
// bytes single-unit since round 2108C, the joint call handed the record's first frame and its second
// frame's position by value (the base's whole aligned copy at 0x10f1753: lane by lane in a single unit,
// one aligned move in a module, as FUN_01402e30's at 0x14032a3).
// The two frame copies (the record's at 0x10f11a3, the object's at 0x10f1270) are the base's two
// whole moves with Frame016c1128's own copy constructor, and the direction is turned back in a copy
// of its own (`turned`): its lanes are kept in spills across FUN_0135b050 and read from there after
// (0x10f13a1, -0x104..-0x10c), as the base does. Left, in order: (1) the stack (0xe8 in the base,
// 0x118 here): the base gives the axis, the frame and the matrix one slot (-0x70) and the goal and
// the turned copy another (-0x80), so each of the axis, the frame, the goal and the copy ends before
// the next is made: all of them have lifetime markers here (the IR's llvm.lifetime.start on the
// 16-byte goal) but end with the function's scope; a shared placing helper over Float4A
// (round 1822F, placeUnder in tlg_game_rotation.h) cannot take this frame's Vec4 position by
// reference, and its form with the position copied gave 1693 bytes; (2) the goal's literal is one
// `vmovaps` from the pool (0x154f330) where Float4A's four-float constructor gives four float stores
// in the IR and two `movabs` here; (3) FUN_0135b050's result read whole (`vmovdqu [rax]`, lanes by
// vmovd/vpextrd, 0x10f13c1); `const Float4A back = *FUN_0135b050(...)` gives the same three float
// loads as the pointer (round 1822F); (4) the rotation: FUN_013cee80 into a Float4A and
// makeWPositive(Float4A &) (one `vxorps` negation, 0x10f1636), where the header's FUN_013cee80
// takes a Vector4Loop (getRotation: four negations).
void Object016d5a70::FUN_010f1150(float weight)
{
    if (weight < 1e-5f)
        return;
    const Frame016c1128 saved = recordsc8.at(unknowne8).frame20;
    Float4A axis;
    FUN_013533f0(&axis, recordsc8.at(unknowne8).frame20.unknown10.xyzw);
    const Element0140d5c0 &record = recordsc8.at(unknowne8);
    const Float4A tip(record.frame20.unknown0.x + 6.0f * axis.x,
                      record.frame20.unknown0.y + 6.0f * axis.y,
                      record.frame20.unknown0.z + 6.0f * axis.z, record.frame20.unknown0.w);
    const Float4A position(
        recordsc8.at(unknowne8).frame20.unknown0.x, recordsc8.at(unknowne8).frame20.unknown0.y,
        recordsc8.at(unknowne8).frame20.unknown0.z, recordsc8.at(unknowne8).frame20.unknown0.w);
    Frame016c1128 frame = frame60;
    Float4A goal(0.529f, -0.509f, 0.0f, 1.0f);
    FUN_0134b990(&frame.unknown10.xyzw, &goal);
    goal.x = frame.unknown0.x + goal.x;
    goal.y = frame.unknown0.y + goal.y;
    goal.z = frame.unknown0.z + goal.z;
    frame.unknown0.x = goal.x;
    frame.unknown0.y = goal.y;
    frame.unknown0.z = goal.z;
    frame.unknown0.w = goal.w;
    const float dx = position.x - goal.x;
    const float dy = position.y - goal.y;
    const float dz = position.z - goal.z;
    const float length = sqrtf(dx * dx + dy * dy + dz * dz);
    if (length < 1e-10f)
        return;
    const float scale = 1.0f / length;
    Float4A direction(scale * dx, scale * dy, scale * dz, position.w);
    Float4A turned(direction);
    const Float4A *back = FUN_0135b050(&frame.unknown10, &turned);
    const float reach = FUN_010efc00(1.386f, 1.1f, 0.84f, back->x, back->y, back->z);
    const float excess = soften01401530(length - reach, 0.1f);
    const float pulled = excess + reach;
    Element0140d5c0 &placed = recordsc8.at(unknowne8);
    placed.frame20.unknown0.x = goal.x + pulled * direction.x;
    placed.frame20.unknown0.y = goal.y + pulled * direction.y;
    placed.frame20.unknown0.z = goal.z + pulled * direction.z;
    placed.frame20.unknown0.w = goal.w;
    Element0140d5c0 &aimed = recordsc8.at(unknowne8);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &tip, aimed.frame20.unknown0.x, aimed.frame20.unknown0.y,
                     aimed.frame20.unknown0.z, aimed.frame40.unknown0.x, aimed.frame40.unknown0.y,
                     aimed.frame40.unknown0.z, 1)) {
        Vector4Loop q;
        matrix.getRotation(q);
        aimed.frame20.unknown10.xyzw.set(q.v[0], q.v[1], q.v[2], q.v[3]);
    } else {
        aimed.frame20.unknown10.xyzw = Float4A(VECTOR_W);
    }
    if (weight < 0.99999f) {
        Element0140d5c0 &blended = recordsc8.at(unknowne8);
        Frame016c1128 between;
        FUN_00f861d0(between, saved, blended.frame20, weight);
        blended.frame20 = between;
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

/* derived names: the context FUN_010ddf10 hands FUN_0140fb50 (r8) */
struct Context0140fb50 { /* derived name */
    u8 unknown0[0x10];
    Clock0140fb50 *clock10; /* +0x10 */
    u8 unknown18[0x58];
    Scene0140fb50 *scene70; /* +0x70 */
};

/* derived names: one 0x50-byte element of Object016c1520's array at +0x490
 * (FUN_010ddf10 passes elements 0 to 4) */
struct Element0140fb50 { /* derived name */
    u8 unknown0[0x10];
    Rotation rotation10; /* +0x10 */
    Float4Data offset20; /* +0x20: read whole as four floats (0x140fbb4) */
    u8 unknown30[0x4];
    float unknown34; /* +0x34: added to the reach */
    u8 unknown38[0x8];
    int aimed40;    /* +0x40: 1 when the height came from the two points */
    float reach44;  /* +0x44 */
    float height48; /* +0x48 */
    float height4c; /* +0x4c: eased toward +0x48 */
};

/* derived name: from the reach in this file's VECTOR_Y turned back by the
 * element's rotation: when `aimed`, the height `from` takes toward `to` by
 * the angle the line between them makes with the vertical (35 to 85
 * degrees), else the reach itself; then eased into +0x4c (at once when the
 * scene says so). Called from 5 sites in FUN_010ddf10. */
// NONMATCHING: 517 bytes for 553 (round 1832F; 18/122 by the gate, 86/122 aligned). The rest is
// the base's (the clamps, the weight's select, the start's y kept, the easing's tail) except:
// (1) the offset at +0x20 and FUN_0135b050's result are each read whole (`vmovdqu`, 0x140fbb4 and
// 0x140fbb9) and their lanes taken through GPRs (vpextrd/vmovd) into FUN_010efc00's six floats;
// here three float loads each. Neither an implicit copy into a four-byte aligned local
// (`const Float4Data offset = self->offset20;`, or a Float4 member assigned to a Float4 with its
// implicit operator=) gives the whole read: both are memcpys that SROA splits into float slices;
// the base's form needs a 16-byte unsplittable access over the copy (an i128 partition), not
// found. (2) VECTOR_Y's two qwords both loaded before the four stores (0x140fb8d); (3) the dot
// product's and the squared length's schedule (0x140fc4c on).
void FUN_0140fb50(Element0140fb50 *self, const Float4 &from, const Float4 &to, int aimed,
                  Context0140fb50 *context) /* derived name */
{
    self->aimed40 = 0;
    Float4A up(VECTOR_Y);
    const Float4A *turned = FUN_0135b050(&self->rotation10, &up);
    const Float4Data offset = self->offset20;
    const Float4Data back = *turned;
    const float reach = FUN_010efc00(offset.x, offset.y, offset.z, back.x, back.y, back.z);
    self->reach44 = reach + 7.5f + self->unknown34;
    float height;
    if (aimed) {
        const Float4 start(from);
        const float dx = to.x - start.x;
        const float dy = to.y - start.y;
        const float dz = to.z - start.z;
        const float dot =
            dx * lane(VECTOR_Y.v, 0) + dy * lane(VECTOR_Y.v, 1) + dz * lane(VECTOR_Y.v, 2);
        const float cosine = std::max(dot / sqrtf(dx * dx + dy * dy + dz * dz), 0.0f);
        const float degrees = acosf(clampTo(cosine, -1.0f, 1.0f)) * 57.29578f;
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

/* derived name: the distance between two positions (FUN_0140f370's) */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    return sqrtf(lengthSquared(a.x - b.x, a.y - b.y, a.z - b.z));
}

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
