/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames00f3bf40.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_record00f51f20.h"
#include "tlg_game_record00f52000.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00faa6c0.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_object016ca608.h"
#include "tlg_game_object016ca768.h"
#include "tlg_game_object016bfea0.h"
#include "tlg_game_plane00fbb4b0.h"
#include "tlg_game_name.h"
#include "tlg_game_pair013e3840.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_reach013df660.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_blend0147b1d0.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_record00fbd1d0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_unit_x.h"
#include "tlg_game_sight013dd120.h"
#include "tlg_libc.h"
#include <functional>

/* derived names: FUN_00fba4b0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c59b7[30];
extern const char D_15c9a05[17];
extern const char D_15c9a16[39];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acf110(D_15cb5dd, false);
Name D_5acf114(D_15cb5e6, false);
Name D_5acefdc(D_15c59b7, false);
Name D_5acf118(D_15c9a05, false);
Name D_5acf020(D_15c9a16, false);

/* FUN_013e2700 */
template void Array05943280<FadeEntry00fba4b0>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d3ef8::slot2()
{
    state = 1;
    FadeTarget013d2490 *target = owner->target;
    for (int i = 0; i < target->count; ++i) {
        FadeEntry013d2490 &entry = entries.at(i);
        entry.unknown50 = model->poses[target->unknown28[i]].transform.rotation.xyzw;
        makeWPositive(entry.unknown50);
        setLanes(entry.unknown60, VECTOR_W);
    }
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d3ef8::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013e0310() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d4318 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013e12e0 */
class Object016d4318 : public FadeRig013d1440 /* derived name */
{
  public:
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d4318();

    int unknown48; /* +0x48: zero from the constructor, after the vptr (inlined into FUN_00f9ab50 here) */
};

/* FUN_013e14a0 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013e1490): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d4318::~Object016d4318()
{
    for (unsigned i = 0; i < elements.size(); ++i) {
        if (elements.at(i)) {
            delete elements.at(i);
            elements.at(i) = 0;
        }
    }
    elements.clear();
}

/* derived name: this file's copy of FUN_013d1440 (func_00f509e0.cpp) */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 360 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_013e12e0(Object016d4318 *self) /* derived name */
{
    FadeTarget013d2490 *target = self->target;
    for (int i = 0; i < target->count; ++i) {
        FadeTargetEntry013d2490 &entry = target->entries[i];
        FadeModel013d4610 *model = self->model;
        const int index = target->unknown28[i];
        model->FUN_013ce2d0(&entry.unknown50.unknown0, index, model->poses);
        model->FUN_013ce660(&entry.unknown50.unknown10, index, model->poses);
        takePose(entry.unknown70, *self->model, target->unknown28[i]);
    }
}

/* derived names: the rotation followed by the blend's offset (FUN_013439c0),
 * turned toward the blend's target by its fraction: this file's copy of
 * FUN_0147b1d0 (func_01249ca0.cpp) */
void FUN_013df3c0(Float4A *out, const Blend0147b1d0 *blend,
                  const Float4A *rotation) /* derived name */
{
    Float4A product;
    FUN_013439c0(&product, rotation, &blend->offset);
    *out = slerp(product, blend->target, blend->t);
}

/* derived names: a 32-byte tree node of this file: the index of its joint
 * in the fade's target (FUN_00faab20 reads it as one, `movsxd rcx, dword
 * [rcx]`) and its children, an array of nodes at +0x8 */
class TreeNode013dfc20 /* derived name */
{
  public:
    TreeNode013dfc20() : index(0) {}

    /* the index and the children copied, never the word at +0x4 (FUN_013e4840:
     * `mov eax, [r14]; mov [r15], eax`, then the children's copy) */
    TreeNode013dfc20(const TreeNode013dfc20 &other) : index(other.index), children(other.children)
    {
    }

    ~TreeNode013dfc20();

    int index; /* +0x0: copied with the node */
    /* +0x4: not set by the constructor; a field, not padding: FUN_00fab090's
     * stack protector orders a node made in its frame below its segments
     * (0xfab0f7 against 0xfab0c4), as an object with no array of its own */
    int unknown4;
    Array01343a80<TreeNode013dfc20> children; /* +0x8 */
};

/* FUN_013dfc20: each child destroyed first to last, then the children's block
 * released */
TreeNode013dfc20::~TreeNode013dfc20() {}

// NONMATCHING: the node's copy constructor (FUN_013e4840 in the base, the
// children's copy inlined into it and a call to itself per child) is inlined
// here and calls the children's copy: in stage 1 the inliner takes the call
// sites of the SCC {node copy, array copy} in the order its DFS pops them (a
// reading of Inliner.cpp, not compiled), and the base's order needs the SCC
// entered through the array's copy (a caller of it in this unit, not written
// yet)
/* FUN_013dfb60: a copy of a node appended to a node array, its index returned */
template unsigned Array05943280<TreeNode013dfc20>::add(const TreeNode013dfc20 &);

/* FUN_00fbb4b0: equal here as well since clear(size) reads the owner first (round 1041B); its
 * row is leaf_00fbb4b0.cpp's */
template void Array05943280<Plane00fbb4b0>::operator=(const Array05943280<Plane00fbb4b0> &);

/* FUN_00fbb590 */
template void Array05943280<Plane00fbb4b0>::push(const Plane00fbb4b0 &);

/* derived name: rotated by the inverse of the rotation, in place
 * (leaf_0135b050.cpp) */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set */
static inline FadeTargetEntry013d2490 &joint(Object016d3ef8 *fade, const int &i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        Object013cd320 &skeleton = *fade->model;
        const int index = target->unknown28[i];
        skeleton.FUN_013ce2d0(&entry.unknown50.unknown0, index, skeleton.poses);
        skeleton.FUN_013ce660(&entry.unknown50.unknown10, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived: the joints of a record, one per record of the input */
static const int D_1557d40[2] = {
/* the joint its place is held in */
#include "gen/D_1557d40.inc"
};
static const int D_1557d48[2] = {
/* the joint its turn is taken from */
#include "gen/D_1557d48.inc"
};
static const int D_1557d50[2] = {
/* the limb's root */
#include "gen/D_1557d50.inc"
};
static const int D_1557d58[2] = {
/* the limb's end */
#include "gen/D_1557d58.inc"
};

/* derived name: a value moved toward a target (leaf_00fbcff0.cpp) */
void FUN_00fbcff0(float *value, float target, float speed, float step);

/* derived name: a record's point approached from where the pose of a target's joint stands, by the
 * record's value. FUN_00fa6c50 begins with the same (0xfa6c9f to 0xfa6d36; 0xfa5669 to 0xfa5717 in
 * FUN_00fa5620), its position over in the same way before the next local takes its place (rbp-0x80
 * at 0xfa6cb1 and 0xfa6e48; 0xfa567b and 0xfa5815) */
static inline Float4 approachedPoint(const Object016d4b58 *context,
                                     const StepRecord00fb5c50 &record, int index) /* derived name */
{
    const FadeTarget013d2490 *target = context->target;
    Object013cd320 &skeleton = *context->model;
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    skeleton.FUN_013ce2d0(&position, target->unknown28[D_5acef60[index].unknown8], skeleton.poses);
    const float value = record.value;
    const Float4A goal(record.point);
    return Float4((goal.x - position.x) * value + position.x,
                  (goal.y - position.y) * value + position.y,
                  (goal.z - position.z) * value + position.z, position.w);
}

/* derived name: a rotation taken part of the way to a blend's target */
static inline Float4A blended(const Blend0147b1d0 &blend,
                              const Float4A &rotation) /* derived name */
{
    Float4A result;
    FUN_013df3c0(&result, &blend, &rotation);
    return result;
}

/* derived name: how far one point is from another */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived name: one over a vector's length by x, y and z, or 0 when the length's square is at
 * most the squared epsilon (the normal in slot 2 of FUN_00fa5620's lambda, 0xfbdc42 to 0xfbdc84;
 * the direction in FUN_00fa5620 itself) */
static inline float inverseLength(const Float4A &v) /* derived name */
{
    const float lengthSquared = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        return 1.0f / sqrtf(lengthSquared);
    return 0.0f;
}

/* derived names: one plane appended for a record of the input: its limb (a
 * root, joint 3 and an end) solved to reach the record's point, the middle
 * held off the plane of the three; how far the solved limb turns joint 2,
 * as a weight on one of the context's two limits, eased into the object's
 * float; the identity turned toward that turn by the float. The lambda is
 * the implementation of the vtable at 0x16c0130 (the `lea` at 0xfa5d45),
 * made on the heap (0xfa5cfc) with three points by reference (0xfa5d5a to
 * 0xfa5d62): its slot 2 (0xfbdbd0) gives the root's place moved along the
 * normal of the plane of the three */
// NONMATCHING: 4584 bytes for 4541, 800 of 826 aligned; slot 2 of the lambda is equal. Left:
// &self->model is formed in the head of joint D_1557d58's test, the base forms it one joint earlier
// (0xfa595d), and the registers and spills behind it
void FUN_00fa5620(Object00fa5620 *self, Object016d4b58 *context,
                  Array01343a80<Plane00fbb4b0> *planes, int index) /* derived name */
{
    const StepRecord00fb5c50 &record = context->records.at(index);
    Float4 point = approachedPoint(context, record, index);
    if (record.isPlaced) {
        const FadeTargetEntry013d2490 *entries = self->owner->target->entries;
        const Float4A held(entries[D_1557d40[index]].unknown70.unknown0);
        const Float4A rotation =
            blended(record, Float4A(entries[D_1557d48[index]].unknown70.unknown10.xyzw));
        const Float4A moved =
            turned(rotation, Float4(held.x + record.place.x, held.y + record.place.y,
                                    held.z + record.place.z, held.w));
        point.x -= moved.x;
        point.y -= moved.y;
        point.z -= moved.z;
    }
    const Frame016c1128 &upper = joint(self, D_1557d50[index]).unknown50;
    const Frame016c1128 &root = joint(self, 3).unknown50;
    const Float4A &first = upper.unknown0;
    const Float4A &second = root.unknown0;
    const Frame016c1128 &end = joint(self, D_1557d58[index]).unknown50;
    const Float4A target(point);
    Reach013df660 reach;
    const float upperLength = distance(root.unknown0, upper.unknown0);
    const float lowerLength = self->model->solver->unknown1608;
    float reached = distance(root.unknown0, target);
    const float length = lowerLength + upperLength;
    if (length - reached < 0.0005f)
        reached = length - 0.0005f;
    reach.lengths = Float4A(upperLength, lowerLength, reached, 0.0f).data();
    reach.target = target;
    reach.root = root;
    reach.end = end;
    const Object013cd320 &drawn = *self->model;
    reach.move = [&first, &second, &target](const Reach013df660 &solved, const Float4A &) {
        const Float4A u = less(target, first);
        const Float4A v = less(second, first);
        const Float4A across(u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x,
                             0.0f);
        const float scale = inverseLength(across);
        const Float4A normal(scale * across.x, scale * across.y, scale * across.z, 0.0f);
        const Float4A &from = solved.root.unknown0;
        return Float4A(normal.x + from.x, normal.y + from.y, normal.z + from.z, from.w);
    };
    reach.axis.direction = oppositeZ();
    reach.skeleton = self->model;
    Turns013df660 turns;
    turns.root = VECTOR_W.floats();
    turns.middle = VECTOR_W.floats();
    solveLimb<Object016d3ef8>(&turns, &reach);
    /* the two axes are computed and their slot is never read (0xfa5df8, 0xfa5e08): the arguments of
     * a draw that is empty in retail, as in FUN_00f6a330. The bytes do not show which places are
     * handed on */
    debugDrawAxis(&drawn, first, axisX(turns.root));
    debugDrawAxis(&drawn, second, axisX(turns.middle));
    Plane00fbb4b0 plane;
    const Float4A side(first.x - second.x, first.y - second.y, first.z - second.z, 0.0f);
    const float scale = inverseLength(side);
    const Float4A direction(scale * side.x, scale * side.y, scale * side.z, first.w);
    const Float4A &rootTurn = root.unknown10.xyzw;
    const Float4A axis = axisX(turns.root);
    Float4A before;
    before = product(conjugate(joint(self, 2).unknown50.unknown10.xyzw), rootTurn);
    Float4A after;
    after = product(product(conjugate(joint(self, 2).unknown50.unknown10.xyzw),
                            Object0020d4b0(direction, axis).rotation.xyzw),
                    rootTurn);
    Float4A difference;
    difference = product(conjugate(before), after);
    const float size = fabsf(dot4(Vector4(difference).v, VECTOR_W.v));
    const float weight = fade013e7030::easeOutSine(
        (fade013e7030::clamp(size, 0.05f, 0.3f) - 0.05f) / (0.3f - 0.05f));
    const Float4A afterAxis = axisX(after);
    const Float4A beforeAxis = axisX(before);
    const float limit = afterAxis.x * beforeAxis.y - afterAxis.y * beforeAxis.x >= 0.0f
                            ? context->member2b0.entry450.weight
                            : context->member2b0.entry488.weight;
    float amount = 1.0f;
    if (context->holder8d8) {
        const StepTarget00fb5c50 *target = context->holder8d8->target();
        if (target)
            amount = *context->faded(&target->unknown21c);
    }
    Object013cd320 &skeleton = *self->model;
    const float step = skeleton.owner28->rateOf(skeleton.name30)->values.step;
    FUN_00fbcff0(&self->unknown70, limit * weight * amount, 6.0f, step);
    plane.plane = slerp(unitRotation(), difference, self->unknown70);
    plane.unknown14 = self->unknown70;
    plane.unknown10 = self->model->planeKinds[3];
    planes->push(plane);
}

/* derived name: the point less the origin, the point's w kept: the point
 * copied, then its x, y and z set to the differences */
static inline Float4A offset(const Float4A &point, const Float4A &origin) /* derived name */
{
    Float4A result(point[0], point[1], point[2], point[3]);
    const float x = point[0] - origin[0];
    const float y = point[1] - origin[1];
    const float z = point[2] - origin[2];
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

/* derived name: the point turned by the inverse of the rotation */
static inline Float4A inverseRotated(Float4A point, const Quaternion &rotation) /* derived name */
{
    FUN_0135b050(&rotation, &point);
    return point;
}

/* derived name: a joint's position from the root joint's, in the root's frame */
static inline Float4A fromRoot(Object016d3ef8 *fade, const FadeTargetEntry013d2490 &root,
                               const int &i) /* derived name */
{
    return inverseRotated(offset(joint(fade, i).unknown50.unknown0, root.unknown50.unknown0),
                          root.unknown50.unknown10);
}

/* derived names: the bones of the tree under node as segments from their
 * parent's joint to their own, in the root joint's frame, appended in tree
 * order. The fade is this unit's fading state (model at +0x8, owner at
 * +0x10 whose +0x40 is the target), taken as Object016d3ef8. The append is
 * out of line only while it has two callers (this one and FUN_0123d660, its
 * copy in func_01249ca0.cpp: cost 250 at stage 1, 175 at the link). */
/* joint() names the skeleton before it reads the index (the index, defined later, is the heavier
 * range and keeps r13d; &skeleton is spilled), and takes the index by reference (the node's index
 * is read after the fade's target) */
void FUN_00faab20(Object016d3ef8 *fade, Array01343a80<Record00fbd1d0> &segments,
                  const TreeNode013dfc20 &node, const TreeNode013dfc20 &parent) /* derived name */
{
    const FadeTargetEntry013d2490 &root = joint(fade, 0);
    const Float4A from = fromRoot(fade, root, parent.index);
    const Float4A to = fromRoot(fade, root, node.index);
    segments.push(Record00fbd1d0(from, to));
    for (unsigned i = 0; i < node.children.size(); ++i)
        FUN_00faab20(fade, segments, node.children.at(i), node);
}

/* derived names: the box of the bones under node (FUN_00faab20's segments
 * from a node of no joint): its centre, and the smaller of the scales of two
 * of its axes (200 over the box's size along each, the axes picked by index) */
// NONMATCHING: 120/145 by an aligned diff in a mini with the heap index's units (round 2166B, 3 compiles;
// 600 bytes for 592). READ: the base sets no rax to the result, but orders its stores as a noalias result's:
// ArgumentPromotion took `sret` off, so an argument was promoted: the fade is read from a closure. This is a
// lambda of FUN_00fac240 (its two calls: axes 2, 0 and 0, 1; that function is not written), its copy
// FUN_0123d980 one of FUN_0123ed80. LEFT: the order of the loop's statements (the base loads y, z, x, x').
// The bounds are indexed at each use: a reference local after them moves minX to the front of the phis.
Float4A FUN_00faae40(Object016d3ef8 *fade, const TreeNode013dfc20 &node, int first,
                     int second) /* derived name */
{
    Array01343a80<Record00fbd1d0> segments;
    FUN_00faab20(fade, segments, node, TreeNode013dfc20());
    float minX = 1e9f;
    float minY = 1e9f;
    float minZ = 1e9f;
    float maxX = -1e9f;
    float maxY = -1e9f;
    float maxZ = -1e9f;
    for (unsigned i = 0; i < segments.size(); ++i) {
        minX = minX < segments.at(i).from.x ? minX : segments.at(i).from.x;
        minY = minY < segments.at(i).from.y ? minY : segments.at(i).from.y;
        minZ = minZ < segments.at(i).from.z ? minZ : segments.at(i).from.z;
        maxX = maxX > segments.at(i).from.x ? maxX : segments.at(i).from.x;
        maxY = maxY > segments.at(i).from.y ? maxY : segments.at(i).from.y;
        maxZ = maxZ > segments.at(i).from.z ? maxZ : segments.at(i).from.z;
        minX = minX < segments.at(i).to.x ? minX : segments.at(i).to.x;
        minY = minY < segments.at(i).to.y ? minY : segments.at(i).to.y;
        minZ = minZ < segments.at(i).to.z ? minZ : segments.at(i).to.z;
        maxX = maxX > segments.at(i).to.x ? maxX : segments.at(i).to.x;
        maxY = maxY > segments.at(i).to.y ? maxY : segments.at(i).to.y;
        maxZ = maxZ > segments.at(i).to.z ? maxZ : segments.at(i).to.z;
    }
    float scales[3];
    scales[0] = 200.0f / (maxX - minX);
    scales[1] = 200.0f / (maxY - minY);
    scales[2] = 200.0f / (maxZ - minZ);
    Float4A result;
    result.x = (maxX + minX) * 0.5f;
    result.y = (maxY + minY) * 0.5f;
    result.z = (maxZ + minZ) * 0.5f;
    result.w = scales[first] < scales[second] ? scales[first] : scales[second];
    return result;
}

/* derived names: a point moved onto a plane given by its normal and a point
 * of it, along the normal made unit length; nothing is done for a normal
 * whose three components are all under 1e-10 in size. Local to this file
 * (the base holds one copy per file that uses it), the normal and the
 * plane's point by reference: the link passes their lanes in xmm0 to xmm5.
 * Never inlined (D106): every call site a call (0xfab204, 0xfab230, 0xfab424,
 * 0xfab450, 0xfb922f). */
static NOINLINE void FUN_00fbd2c0(Float4 *point, const Float4Data &normal,
                                  const Float4Data &origin) /* derived name */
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
    const Float4 move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

/* derived names: the bones under node as segments (FUN_00faab20, from a
 * parent of index 0), each end scaled (w kept) and moved onto the plane
 * through the origin across the y axis (this unit's VECTOR_Y: 0x5aceff0);
 * the results are not used */
void FUN_00fab090(Object016d3ef8 *fade, const TreeNode013dfc20 &node,
                  float scale) /* derived name */
{
    const Float4Data origin = {0.0f, 0.0f, 0.0f, 0.0f};
    Array01343a80<Record00fbd1d0> segments;
    FUN_00faab20(fade, segments, node, TreeNode013dfc20());
    for (unsigned i = 0; i < segments.size(); ++i) {
        const Record00fbd1d0 &segment = segments.at(i);
        Float4 from(segment.from.x * scale, segment.from.y * scale, segment.from.z * scale,
                    segment.from.w);
        Float4 to(segment.to.x * scale, segment.to.y * scale, segment.to.z * scale, segment.to.w);
        FUN_00fbd2c0(&from, VECTOR_Y.data(), origin);
        FUN_00fbd2c0(&to, VECTOR_Y.data(), origin);
    }
}

/* derived names: as FUN_00fab090, across the z axis (this unit's VECTOR_Z:
 * 0x5acf000) */
void FUN_00fab2b0(Object016d3ef8 *fade, const TreeNode013dfc20 &node,
                  float scale) /* derived name */
{
    const Float4Data origin = {0.0f, 0.0f, 0.0f, 0.0f};
    Array01343a80<Record00fbd1d0> segments;
    FUN_00faab20(fade, segments, node, TreeNode013dfc20());
    for (unsigned i = 0; i < segments.size(); ++i) {
        const Record00fbd1d0 &segment = segments.at(i);
        Float4 from(segment.from.x * scale, segment.from.y * scale, segment.from.z * scale,
                    segment.from.w);
        Float4 to(segment.to.x * scale, segment.to.y * scale, segment.to.z * scale, segment.to.w);
        FUN_00fbd2c0(&from, VECTOR_Z.data(), origin);
        FUN_00fbd2c0(&to, VECTOR_Z.data(), origin);
    }
}

/* FUN_013e30b0: the base's fields, the three arrays, the vectors and the
 * blend, the part at +0x1d0 with the model, the array at +0x220 with room
 * for four, then the pool made and its bit 1 of +0x100 cleared */
Object016ca568::Object016ca568(Object016bfea0 *model, FadeOwner00fba4b0 *owner, const Name &name,
                               void *unknown50)
    : Object016d3ef8(model, owner, name, unknown50), unknownd0(_mm_setzero_ps()),
      unknowne0(VECTOR_W.v), unknown1b0(_mm_setzero_ps()), part1d0(model), array220(4),
      unknown240(_mm_setzero_ps()), unknown250(_mm_setzero_ps())
{
    pool.make(0, 0);
    pool.get()->flags &= ~2u;
}

/* FUN_013e34f0: the base's fields, the three arrays, the limits and the
 * blend, the part at +0x200 with the model, the array at +0x230 with room
 * for three, then the pool made and its bit 1 of +0x100 cleared */
Object016ca768::Object016ca768(Object016bfea0 *model, FadeOwner00fba4b0 *owner, const Name &name,
                               void *unknown50)
    : Object016d3ef8(model, owner, name, unknown50), part200(model), values230(3)
{
    pool.make(0, 0);
    pool.get()->flags &= ~2u;
}

/* FUN_013e2990: the base's fields, the three arrays, the four elements,
 * the count, the owned object null, three arrays, the count, the part at
 * +0x4f8 with the model, the vector at +0x510 and two arrays */
Object016ca608::Object016ca608(Object016bfea0 *model, FadeOwner00fba4b0 *owner, const Name &name,
                               void *unknown50)
    : Object016d3ef8(model, owner, name, unknown50), count410(4), unknown430(), unknown460(0),
      count4f0(4), member4f8(model), unknown510(_mm_setzero_ps())
{
}

/* the name Object016bfea0's constructor sets */
extern const char D_15c58b9[16];

/* FUN_00f96270: the constructor, the form of Object016c23e0's
 * (FUN_01227740, func_01249ca0.cpp) with this class's offsets: the members
 * in the list, the part at +0x2f0 with its own (tlg_game_object016bfea0.h),
 * then the body's clears, the -1 pair, the name from its string, the
 * registry and the two pointers. */
Object016bfea0::Object016bfea0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1d4(1.0f, 1.0f, 1.0f, 1.0f), unknown1e4(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1f4(1.0f, 1.0f, 1.0f, 1.0f), unknown204(1.0f, 1.0f, 1.0f, 1.0f),
      unknown214(1.0f, 1.0f, 1.0f, 1.0f), unknown224(1.0f, 1.0f, 1.0f, 1.0f), unknown234(1.0f),
      unknown240(0.0f, 0.0f, 0.0f, 0.0f), unknown250(-1.0f), unknown254(0),
      unknownbe0(0.0f, 0.0f, 0.0f, 0.0f)
{
    active268 = 0;
    unknown26c = 0;
    unknown25c = false;
    unknown260 = -1;
    unknown264 = -1;
    name258 = Name(D_15c58b9, false);
    registry = 0;
    unknown288 = 0;
    unknown290 = 0;
}

/* derived names: a leg of the source: where its end is to be, the turn and
 * the offset the end is carried by, the names of its joints, its share of the
 * pull and its length */
struct Leg00fb2500 {   /* derived name */
    Float4 target;     /* +0x0 */
    Float4 rotation;   /* +0x10 */
    int end;           /* +0x20: a name */
    int middle;        /* +0x24: a name */
    int carried;       /* +0x28: a name, in the source's second table */
    float weight;      /* +0x2c */
    float length;      /* +0x30 */
    u8 unknown34[0xc]; /* +0x34 */
    Float4 offset;     /* +0x40 */
    u8 unknown50[0x8];
    int isCarried; /* +0x58 */
    u8 unknown5c[0x74];
};

/* derived names: what slot 3 of Object016bff80 and of Object016bffb0 reads:
 * its frames under names, the frames its legs are carried by, the two legs,
 * the name of the frame moved and of the frame the pull is laid level in, how
 * far a leg reaches, and a direction */
struct Source00fb33a0 : Frames00f3bf40 { /* derived name */

    /* the leg of an index: the legs are two members, not an array: their
     * address (source + 0x60) stays a value of its own beside index * 0xd0
     * (r14 and rbx, 0xfb26eb and 0xfb2707) */
    const Leg00fb2500 &leg(int index) const /* derived name */
    {
        return (&first)[index];
    }

    FrameTable012444b0 carried; /* +0x20 */
    u8 unknown38[0x28];
    Leg00fb2500 first;  /* +0x60 */
    Leg00fb2500 second; /* +0x130 */
    u8 unknown200[0x1b0];
    int name3b0; /* +0x3b0 */
    int name3b4; /* +0x3b4 */
    float reach; /* +0x3b8 */
    u8 unknown3bc[0x14];
    Float4 unknown3d0; /* +0x3d0 */
    u8 unknown3e0[0x8];
    float weight; /* +0x3e8 */
    int isRigid;  /* +0x3ec: a leg shorter than its reach pulls too */
};

/* a vector less its part along a unit normal (leaf_00fbd180.cpp) */
void FUN_00fbd180(Float4A &out, const Float4A &v, float nx, float ny, float nz);

/* derived name: a direction turned back by a rotation and handed back by
 * value, read through the pointer the call returns (0xfb3605) */
static inline Float4A turnedBack(const Quaternion &rotation, const Float4 &vector)
{
    Float4A point(vector.x, vector.y, vector.z, vector.w);
    const Float4 &moved = FUN_0135b050(&rotation, &point)->unaligned();
    return Float4A(moved.x, moved.y, moved.z, moved.w);
}

/* derived name: tlg_game_vector.h's selectLess over four floats in memory:
 * lane by lane, a's lane where x's is under limit's, else b's, each copied
 * from the object chosen (three 32-bit integer loads, 0xfb2d33) */
static inline Float4A selectLess(const Vec4 &x, const Vec4 &limit, const Float4A &a,
                                 const Float4A &b) /* derived name */
{
    return Float4A((lane(x, 0) < lane(limit, 0) ? a : b).x, (lane(x, 1) < lane(limit, 1) ? a : b).y,
                   (lane(x, 2) < lane(limit, 2) ? a : b).z,
                   (lane(x, 3) < lane(limit, 3) ? a : b).w);
}

/* derived name: tlg_game_vector.h's normalized over four floats, with what a
 * length under the epsilon gives handed in (the caller's zero, one for each
 * call: rbp-0x90 and rbp-0xc0) and the vector's own w kept beside the unit x,
 * y and z (0xfb2d4c) */
static inline Float4A normalizedOr(const Float4A &v, const Float4A &otherwise) /* derived name */
{
    const float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    const Vector4 lengths(length, length, length, length);
    const Vec4 divisor = selectLess(lengths.v, VECTOR_EPSILON.v, VECTOR_ONE.v, lengths.v);
    const Float4A unit = selectLess(lengths.v, VECTOR_EPSILON.v, otherwise,
                                    Float4A(v[0] / lane(divisor, 0), v[1] / lane(divisor, 1),
                                            v[2] / lane(divisor, 2), v[3] / lane(divisor, 3)));
    return Float4A(unit.x, unit.y, unit.z, v[3]);
}

/* derived name: a value whose size is past a limit held softly between the
 * limit and an end, its sign kept: tlg_game_ease01401530.h's softLimit01403bc0
 * with the size a choice of the value and its negation (`vblendvps`,
 * 0xfb2f62), tested again as a size (`vandps`, 0xfb2f72). Not local to the
 * file: the caller's constants reach it only in the caller's loop, where the
 * ease's 0.99999 stays a value of its own (0xfb2f97, scaled at 0xfb3091) */
inline float softLimit00fb2500(float value, float limit, float end) /* derived name */
{
    const float size = value > 0.0f ? value : -value;
    if (size >= limit && fabsf(size) > 1e-10f) {
        const float excess = size - limit;
        const float span = end - limit;
        const float share = (span > 0.0f ? span : -span) > 1e-10f ? excess / span : excess;
        float curve;
        if (share >= 10.0f) {
            curve = 0.99999f;
        } else {
            float t, p0, p1, m0, m1;
            if (share < 2.9f) {
                t = share * 0.344828f;
                p0 = 0.0f;
                m0 = 1.4143474f;
                p1 = 0.76543f;
                m1 = 0.3402686f;
            } else {
                t = (share - 2.9f) * 0.140845f;
                p0 = 0.76543f;
                m0 = 0.8330714f;
                p1 = 0.993262f;
                m1 = 0.0245305f;
            }
            const float start = (t * t * t * 2.0f - t * t * 3.0f + 1.0f) * p0;
            const float finish = t * t * (3.0f - 2.0f * t) * p1;
            const float startSlope = (t * t * t - t * t * 2.0f + t) * m0;
            const float finishSlope = (t * t * t - t * t) * m1;
            curve = start + startSlope + finish + finishSlope;
        }
        value = copySign01401530(curve * span + limit, value);
    }
    return value;
}

/* derived names: the place of the frame at the first name, moved after the
 * legs that do not reach their targets. Each leg's target is taken from where
 * its end is (carried by its turn when it has one); past the reach the place
 * is pulled along the difference, laid level in the second name's frame but
 * for the part `level` keeps, by a length held softly to 0.3 and the two
 * weights; the next leg starts from the pull. The middle joint's frame is
 * looked up and not used (0xfb283f to 0xfb28f9). */
// NONMATCHING: 488 of 618 lines aligned, 3,145 bytes for 3,143 (round 2188D, two compiles in a mini with
// leaf_00fbd180.cpp, leaf_0134b990.cpp and leaf_0135b050.cpp): the blocks, the calls, the frame and every sum are
// the base's; left is the vector registers' choice (the pull's y and z in xmm7 and xmm9, here xmm9 and xmm10; the
// difference's x in xmm10, here xmm0). First cause read: in the carried arm the base adds the pull to z, y and x
// before the offset is added to any (0xfb2a63 to 0xfb2a7d), here lane by lane: the carried end moved by the pull is
// a point of its own.
void FUN_00fb2500(Float4A *point, const Source00fb33a0 *source, float level) /* derived name */
{
    const Float4A start = source->frame(source->name3b0).position;
    const JointFrame013eb0a0 &levelFrame = source->frame(source->name3b4);
    const Frame016c1128 facing(levelFrame.position, levelFrame.rotation);
    *point = start;
    Float4A pull(0.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; ++i) {
        const Leg00fb2500 &leg = source->leg(i);
        const Float4A end = source->frame(leg.end).position;
        const Float4A middle = source->frame(leg.middle).position;
        const Float4A carried = source->carried.frame(leg.carried).position;
        Float4A target(leg.target);
        const Float4A rotation(leg.rotation);
        if (leg.isCarried) {
            const Float4A moved =
                turned(rotation,
                       Float4(carried.x + pull.x + leg.offset.x, carried.y + pull.y + leg.offset.y,
                              carried.z + pull.z + leg.offset.z, carried.w));
            target.x -= moved.x;
            target.y -= moved.y;
            target.z -= moved.z;
        }
        const float reach = source->reach - 0.0005f;
        const Float4A difference(target.x - (end.x + pull.x), target.y - (end.y + pull.y),
                                 target.z - (end.z + pull.z), target.w);
        const float length = sqrtf(difference.x * difference.x + difference.y * difference.y +
                                   difference.z * difference.z);
        const float slack = reach - length;
        const bool isPast = reach < length;
        const bool isOff = (slack > 0.0f ? slack : -slack) > 1e-05f;
        if (source->isRigid == 0 ? isPast : isOff) {
            const Float4A direction = normalizedOr(difference, Float4A(0.0f, 0.0f, 0.0f, 0.0f));
            const Float4A inFacing = turnedBack(facing.unknown10, direction.unaligned());
            Float4A flat;
            FUN_00fbd180(flat, inFacing, lane(VECTOR_Y.v, 0), lane(VECTOR_Y.v, 1),
                         lane(VECTOR_Y.v, 2));
            const Float4A along = normalizedOr(turned(facing.unknown10.xyzw, flat.unaligned()),
                                               Float4A(0.0f, 0.0f, 0.0f, 0.0f));
            const float x = (direction.x - along.x) * level + along.x;
            const float y = (direction.y - along.y) * level + along.y;
            const float z = (direction.z - along.z) * level + along.z;
            const float amount = softLimit00fb2500(length - reach, 0.2f, 0.3f);
            const float weight = leg.weight * source->weight;
            pull.x = amount * x * weight;
            pull.y = amount * y * weight;
            pull.z = amount * z * weight;
            const float movedX = point->x + pull.x;
            const float movedY = point->y + pull.y;
            const float movedZ = point->z + pull.z;
            point->x = movedX;
            point->y = movedY;
            point->z = movedZ;
        }
    }
}

/* derived names: two names of a source's list: the one a rotation is kept
 * under and the one of the frame it is turned by (0xfb19f4, 0xfb1a29) */
struct NamePair00fb1990 { /* derived name */
    int first;            /* +0x0 */
    int second;           /* +0x4 */
};

/* derived names: what slot 2 of Object016bff50 reads: two tables of frames
 * under names, whether it keeps rotations (0) or gives them back (1), the
 * rotations kept and the names it goes through */
struct Source00fb1990 { /* derived name */
    u8 unknown0[0x8];
    FrameTable012444b0 table8;  /* +0x8 */
    FrameTable012444b0 table20; /* +0x20 */
    u8 unknown38[0x20];
    int mode58;                               /* +0x58 */
    Array05943280<Record00f52000> *rotations; /* +0x60 */
    Array05943280<NamePair00fb1990> pairs;    /* +0x68 */
};

/* derived names: the class whose vtable is at 0x16bff50
 * (config/vtables.derived.base.txt, stored by FUN_00fba720). Its slot 3 is
 * an empty function; its fields are not traced */
class Object016bff50 /* derived name */
{
  public:
    virtual ~Object016bff50();
    virtual void slot2(Array05943280<Record00f52000> *records,
                       const Source00fb1990 *source); /* derived name */
};

/* derived names: FUN_00fb1990, slot 2: the rotations of the source's names
 * kept, each its frame's in the second table, or each one kept given back:
 * turned by the frame of the pair's second name in the first table
 * (FUN_013439c0) and appended under the pair's first */
void Object016bff50::slot2(Array05943280<Record00f52000> *records, const Source00fb1990 *source)
{
    if (source->mode58 == 0) {
        for (const NamePair00fb1990 &pair : source->pairs) {
            Record00f52000 kept;
            kept.unknown10 = source->table20.frame(pair.first).rotation;
            kept.unknown0 = pair.first;
            source->rotations->pushOwned(kept);
        }
    } else if (source->mode58 == 1) {
        for (const NamePair00fb1990 &pair : source->pairs) {
            for (const Record00f52000 &kept : *source->rotations) {
                if (kept.unknown0 == pair.first) {
                    Record00f52000 record;
                    Float4A rotation;
                    rotation = product(source->table8.frame(pair.second).rotation, kept.unknown10);
                    record.unknown0 = pair.first;
                    record.unknown10 = rotation;
                    records->push(record);
                    break;
                }
            }
        }
    }
}

/* derived names: the class whose vtable is at 0x16bff80
 * (config/vtables.derived.base.txt, stored by FUN_00f9ab50); its joint at
 * +0x8 */
class Object016bff80 /* derived name */
{
  public:
    virtual ~Object016bff80();
    virtual void slot2(); /* derived name */
    virtual void slot3(Array05943280<Record00f51f20> *records,
                       const Source00fb33a0 *source); /* derived name */

  private:
    void fill(Record00f51f20 &record, const Source00fb33a0 *source) const; /* derived name */

    Joint013eb0a0 *joint8; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16bffb0
 * (config/vtables.derived.base.txt, stored by FUN_00f9ab50); its joint at
 * +0x8 */
class Object016bffb0 /* derived name */
{
  public:
    virtual ~Object016bffb0();
    virtual void slot2(); /* derived name */
    virtual void slot3(Array05943280<Record00f51f20> *records,
                       const Source00fb33a0 *source); /* derived name */

  private:
    void fill(Record00f51f20 &record, const Source00fb33a0 *source) const; /* derived name */

    Joint013eb0a0 *joint8; /* +0x8 */
};

/* derived name: a record filled with the source's name and its point moved
 * along the source's direction, turned by the joint's rotation, by half the
 * sum of its two lengths. A member: the joint is read again from the object
 * after the first call (0xfb31a8) */
inline void Object016bff80::fill(Record00f51f20 &record, const Source00fb33a0 *source) const
{
    Float4A point;
    FUN_00fb2500(&point, source, joint8->unknown2a0->unknownc10);
    const float half = (source->first.length + source->second.length) * 0.5f;
    const JointFrame013eb0a0 frame = jointFrame(joint8);
    const Float4A along = turned(frame.rotation, source->unknown3d0);
    const float x = point.x + half * along.x;
    const float y = point.y + half * along.y;
    const float z = point.z + half * along.z;
    point.x = x;
    point.y = y;
    point.z = z;
    record.unknown0 = source->name3b0;
    record.unknown10 = point;
}

/* FUN_00fb3150, slot 3: the source's point moved along its direction,
 * appended with the name */
void Object016bff80::slot3(Array05943280<Record00f51f20> *records, const Source00fb33a0 *source)
{
    Record00f51f20 record;
    fill(record, source);
    records->push(record);
}

/* derived name: a record filled with the source's name and its point brought
 * into the plane across the joint's x axis through the source's own frame.
 * The point is this helper's own local: its slot is the one the joint's
 * product had (-0x70, 0xfb33eb and 0xfb3588) */
inline void Object016bffb0::fill(Record00f51f20 &record, const Source00fb33a0 *source) const
{
    Frame016c1128 frame;
    placeAgainst(frame, joint8);
    const Float4A position = source->frame(source->name3b0).position;
    Float4A point;
    FUN_00fb2500(&point, source, 0.0f);
    const Float4A back =
        turnedBack(frame.unknown10, Float4(point.x - position.x, point.y - position.y,
                                           point.z - position.z, point.w));
    const Float4A flat = turned(frame.unknown10.xyzw, Float4(0.0f, back.y, back.z, back.w));
    point.x = position.x + flat.x;
    point.y = position.y + flat.y;
    point.z = position.z + flat.z;
    point.w = position.w;
    record.unknown0 = source->name3b0;
    record.unknown10 = point;
}

/* derived names: FUN_00fb33a0, slot 3: the source's point (FUN_00fb2500)
 * taken relative to the frame of the name at +0x3b0, turned back by the
 * joint's rotation (FUN_0135b050), its x dropped, turned again
 * (FUN_0134b990) and put back at the frame's position; appended with the
 * name (FUN_00f3bf40's form) */
void Object016bffb0::slot3(Array05943280<Record00f51f20> *records, const Source00fb33a0 *source)
{
    Record00f51f20 record;
    fill(record, source);
    records->push(record);
}

/* derived name: a vector's length by x, y and z */
static inline float lengthOf(const Float4A &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived names: the lengths of a limb of two bones and how far its root's joint is from the
 * point: x the upper bone's (the target's entry `middle`, its pose at +0x70), y the lower one's, z
 * the distance, held half a millimetre under the sum of the two. FUN_00f51a70 and FUN_01213150
 * are its copies in two other files, functions of their own; this one's one call is taken in line
 * at the link (0xfbcc70 to 0xfbcee4): the target is still in memory in the unit, handed over by
 * its address, for its copy into the record leaves the constructor's zeros behind it alone
 * (0xfbca77, 0xfbca7f; without the call the two are one 32-byte zero, as in FUN_00fa5620) */
inline Float4A limbLengths(Object016d3ef8 *fade, const Float4A &point, int end, int root,
                           int middle) /* derived name */
{
    const FadeTarget013d2490 *target = fade->owner->target;
    const Float4A lowerBone(target->entries[end].unknown70.unknown0);
    const Float4A upperBone(target->entries[middle].unknown70.unknown0);
    const Float4A &origin = joint(fade, root).unknown50.unknown0;
    const float upperLength = lengthOf(upperBone);
    const float lowerLength = lengthOf(lowerBone);
    float reached = distance(point, origin);
    const float sum = lowerLength + upperLength;
    if (sum - reached < 0.0005f)
        reached = sum - 0.0005f;
    return Float4A(upperLength, lowerLength, reached, 0.0f);
}

/* derived names: bends the limb root, middle, end so that its end reaches its target entry's
 * point (+0x10), giving the fade's entries of the root and the middle the turns found and the
 * end its target entry's rotation (+0x20), each entry's flag 1 and the fade's word at +0x6c set
 * after it. FUN_012140b0 (func_01212640.cpp) is the same over its own unit's solver */
void FUN_00fbc9b0(Object016d3ef8 *fade, int end, int root, int middle) /* derived name */
{
    const Vector4 target(fade->owner->target->entries[end].unknown10.unknown0);
    Reach013df660 reach;
    reach.target = target.floats();
    reach.root = joint(fade, root).unknown50;
    reach.end = joint(fade, end).unknown50;
    reach.lengths = limbLengths(fade, target.floats(), end, root, middle).data();
    Turns013df660 turns;
    turns.root = VECTOR_W.floats();
    turns.middle = VECTOR_W.floats();
    if (solveLimb<Object016d3ef8>(&turns, &reach)) {
        fade->entries.at(root).unknown0.unknown10.xyzw = turns.root;
        fade->entries.at(root).unknown40 |= 1;
        fade->unknown6c = 1;
        fade->entries.at(middle).unknown0.unknown10.xyzw = turns.middle;
        fade->entries.at(middle).unknown40 |= 1;
        fade->unknown6c = 1;
    }
    Float4A rotation;
    rotation = fade->owner->target->entries[end].unknown10.unknown10.xyzw;
    fade->entries.at(end).unknown0.unknown10.xyzw = rotation;
    fade->entries.at(end).unknown40 |= 1;
    fade->unknown6c = 1;
}

/* derived name: the same text as FUN_00f54500 (func_00f509e0.cpp) over this
 * file's constants: a vector turned toward this file's VECTOR_X or away from
 * it by the curve of its angle from that axis. */
int FUN_00fbd4e0(Float4A *vector, float (*curve)(float, float, float), float end,
                 float start) /* derived name */
{
    const Float4 forward(unitX());
    const float length =
        sqrtf(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    if (fabsf(length) <= 1e-10f)
        return -1;
    const float lengths =
        sqrtf(forward.x * forward.x + forward.y * forward.y + forward.z * forward.z) * length;
    float degrees = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine =
            (vector->x * forward.x + vector->y * forward.y + vector->z * forward.z) / lengths;
        degrees = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    }
    degrees = curve(degrees, end, start);
    if (degrees == 0.0f)
        return 0;
    Float4 axis(forward.y * vector->z - forward.z * vector->y,
                forward.z * vector->x - forward.x * vector->z,
                forward.x * vector->y - forward.y * vector->x, 0.0f);
    const float square = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (square < 1e-6f) {
        axis = Float4(VECTOR_Z);
    } else {
        const float scale = 1.0f / sqrtf(square);
        axis = Float4(axis.x * scale, axis.y * scale, axis.z * scale, 0.0f);
    }
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    const Vector4 &half = VECTOR_HALF;
    const float backX = degrees * lane(half.v, 0) - 90.0f;
    const float backY = degrees * lane(half.v, 1) - 90.0f;
    const float backZ = degrees * lane(half.v, 2) - 90.0f;
    const float hx = backX * 0.017453292f;
    const float hy = backY * 0.017453292f;
    const float hz = backZ * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    turn.set(axis.x * sx, axis.y * sy, axis.z * sz, cw);
    const AxisValue01353470 turned = axisX(turn);
    vector->set(length * turned.x, length * turned.y, length * turned.z, turned.w);
    return 1;
}

// NONMATCHING: 831 of 831 bytes, 177 of 177 instructions, 156 in the listing's equal stretches (round 3000F, in
// a mini's link). Left: from 0x13dd34e to 0x13dd384 the base squares y (0x13dd366) ahead of z (0x13dd36a) and moves x
// (0x13dd377) behind their sum (0x13dd36e); here z is squared first, then x moved, then y squared.
/* derived names: a target seen from a frame: its place in the joint's frame, then its two angles in
 * degrees and its distance in the view's. The same body stands in FUN_0147a900 */
void FUN_013dd120(Sight013dd120 *sight, const Float4A &point, const Joint013eb0a0 *joint,
                  const Frame016c1128 &view)
{
    Frame016c1128 frame;
    placeAgainst(frame, joint);

    sight->place = Float4(pointInto(frame, point));
    const Float4A &seen = pointInto(view, point);
    const float y = seen.y;
    const float z = sight->mirrored ? -seen.z : seen.z;
    sight->pitch = atan2f(y, z) * 57.295776f;
    sight->yaw = atan2f(seen.x, sqrtf(z * z + y * y)) * 57.295776f;
    sight->distance = sqrtf(seen.x * seen.x + y * y + seen.z * seen.z);
    sight->measured = 1;
    sight->target = point;
}
