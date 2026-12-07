/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frames00f3bf40.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_record00f51f20.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_object016ca608.h"
#include "tlg_game_object016ca768.h"
#include "tlg_game_object016bfea0.h"
#include "tlg_game_plane00fbb4b0.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_game_record00fbd1d0.h"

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
        reinterpret_cast<Vector4 &>(entry.unknown50) =
            model->skeleton.poses[target->unknown28[i]].rotation;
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
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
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
        FUN_013ce2d0(&model->skeleton, &entry.unknown50, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown60, index, model->skeleton.poses);
        takePose(entry.unknown70, self->model, target->unknown28[i]);
    }
}

/* derived names: a 32-byte tree node of this file: the index of its joint
 * in the fade's target (FUN_00faab20 reads it as one, `movsxd rcx, dword
 * [rcx]`) and its children, an array of nodes at +0x8 */
class TreeNode013dfc20 /* derived name */
{
  public:
    TreeNode013dfc20() : index(0) {}

    ~TreeNode013dfc20();

    int index;                                /* +0x0: copied with the node */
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

/* derived name: rotated by the inverse of the rotation, in place (its
 * definition is not written; leaf_00ff5c30.cpp declares it the same way) */
const Float4 *FUN_0135b050(const Float4A *rotation, const Float4A *point); /* derived name */

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set */
static inline FadeTargetEntry013d2490 &joint(Object016d3ef8 *fade, const int &i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown60, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived name: the point less the origin, the point's w kept: the point
 * copied, then its x, y and z set to the differences */
static inline Float4A offset(const Vec4 &point, const Vec4 &origin) /* derived name */
{
    Float4A result(lane(point, 0), lane(point, 1), lane(point, 2), lane(point, 3));
    const float x = lane(point, 0) - lane(origin, 0);
    const float y = lane(point, 1) - lane(origin, 1);
    const float z = lane(point, 2) - lane(origin, 2);
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

/* derived name: the point turned by the inverse of the rotation */
static inline Float4A inverseRotated(Float4A point, const Vec4 &rotation) /* derived name */
{
    FUN_0135b050(&reinterpret_cast<const Float4A &>(rotation), &point);
    return point;
}

/* derived name: a joint's position from the root joint's, in the root's frame */
static inline Float4A fromRoot(Object016d3ef8 *fade, const FadeTargetEntry013d2490 &root,
                               const int &i) /* derived name */
{
    return inverseRotated(offset(joint(fade, i).unknown50, root.unknown50), root.unknown60);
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
// NONMATCHING: 13/145 single-unit, 498 bytes against 592 (1 compile): FUN_00fab090's residual,
// the module-only inlining of the heap index and of the block's release (94 bytes here, 98 there),
// and the frame's order (the base: the scales nearest the guard, the segments at -0x60, the parent
// node at -0x80)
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
        const Record00fbd1d0 &segment = segments.at(i);
        minX = minX < segment.from.x ? minX : segment.from.x;
        maxX = maxX > segment.from.x ? maxX : segment.from.x;
        minY = minY < segment.from.y ? minY : segment.from.y;
        maxY = maxY > segment.from.y ? maxY : segment.from.y;
        minZ = minZ < segment.from.z ? minZ : segment.from.z;
        maxZ = maxZ > segment.from.z ? maxZ : segment.from.z;
        minX = minX < segment.to.x ? minX : segment.to.x;
        maxX = maxX > segment.to.x ? maxX : segment.to.x;
        minY = minY < segment.to.y ? minY : segment.to.y;
        maxY = maxY > segment.to.y ? maxY : segment.to.y;
        minZ = minZ < segment.to.z ? minZ : segment.to.z;
        maxZ = maxZ > segment.to.z ? maxZ : segment.to.z;
    }
    Float4A result;
    result.x = (maxX + minX) * 0.5f;
    result.y = (maxY + minY) * 0.5f;
    result.z = (maxZ + minZ) * 0.5f;
    float scales[3];
    scales[0] = 200.0f / (maxX - minX);
    scales[1] = 200.0f / (maxY - minY);
    scales[2] = 200.0f / (maxZ - minZ);
    result.w = scales[first] < scales[second] ? scales[first] : scales[second];
    return result;
}

/* derived name: the point moved onto the plane through (ox, oy, oz) whose
 * normal is (nx, ny, nz), in place (its definition is not written; the six
 * floats are what the base's link left of two vectors taken by reference) */
void FUN_00fbd2c0(Float4A *point, float nx, float ny, float nz, float ox, float oy,
                  float oz); /* derived name */

/* derived name: a point's x, y and z times a factor, its fourth word kept */
static inline Float4A scaled(const Float4A &point, float factor) /* derived name */
{
    Float4A result(point);
    result.x = point.x * factor;
    result.y = point.y * factor;
    result.z = point.z * factor;
    return result;
}

/* derived name: a point moved onto the plane through the origin across an axis */
static inline void flatten(Float4A &point, const Vector4 &axis) /* derived name */
{
    FUN_00fbd2c0(&point, lane(axis.v, 0), lane(axis.v, 1), lane(axis.v, 2), 0.0f, 0.0f, 0.0f);
}

/* derived names: the bones under node gathered as segments (FUN_00faab20,
 * from a node of no joint as the parent), then each segment's ends scaled
 * and flattened across the y axis. Nothing is done with the moved ends:
 * what read them is not in this build. */
// NONMATCHING: 14/125 single-unit, 437 bytes against 535 (2 compiles); the loop, the calls and the
// frame's size are the base's. Left: (1) the frame's order: the base has the segments nearest the
// guard (-0x50) and the parent node under them (-0x70); here the node is first, because its IR
// type holds clang's explicit `[4 x i8]` padding before the children (Array01343a80's IR
// alignment is 4: its base is the packed base-subobject type), which the stack protector's
// layout counts as an array. An array class of one piece (alignment 8) gives no padding member:
// a question for tlg_game_array01343a80.h, not for this function. (2) currentHeapIndex and the
// block's release are inlined in the base (other units' bodies: module only).
void FUN_00fab090(Object016d3ef8 *fade, const TreeNode013dfc20 &node,
                  float scale) /* derived name */
{
    Array01343a80<Record00fbd1d0> segments;
    FUN_00faab20(fade, segments, node, TreeNode013dfc20());
    for (unsigned i = 0; i < segments.size(); ++i) {
        Float4A from = scaled(segments.at(i).from, scale);
        Float4A to = scaled(segments.at(i).to, scale);
        flatten(from, VECTOR_Y);
        flatten(to, VECTOR_Y);
    }
}

/* derived name: the same across the z axis */
// NONMATCHING: FUN_00fab090's residual (its copy over VECTOR_Z).
void FUN_00fab2b0(Object016d3ef8 *fade, const TreeNode013dfc20 &node,
                  float scale) /* derived name */
{
    Array01343a80<Record00fbd1d0> segments;
    FUN_00faab20(fade, segments, node, TreeNode013dfc20());
    for (unsigned i = 0; i < segments.size(); ++i) {
        Float4A from = scaled(segments.at(i).from, scale);
        Float4A to = scaled(segments.at(i).to, scale);
        flatten(from, VECTOR_Z);
        flatten(to, VECTOR_Z);
    }
}

/* FUN_013e30b0: the base's fields, the three arrays, the vectors and the
 * blend, the part at +0x1d0 with the model, the array at +0x220 with room
 * for four, then the pool made and its bit 1 of +0x100 cleared */
// NONMATCHING: 883 bytes against 883, 156/171 in a module with currentHeapIndex() (a call alone); the two lane copies of the part at +0x1d0: the base reads each half of VECTOR_W right before its two stores (`mov rax, [W]; mov [rbx+0x1e0], eax; shr rax, 0x20; mov [rbx+0x1e4], eax; mov rax, [W+8]; ...`, twice), the build reads both halves first; a copy lane by lane with no temporary gives four 32-bit loads
Object016ca568::Object016ca568(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                               void *unknown50)
    : Object016d3ef8(model, owner, name, unknown50), unknownd0(_mm_setzero_ps()),
      unknowne0(VECTOR_W.v), unknown1b0(_mm_setzero_ps()), part1d0(model), array220(4),
      unknown240(_mm_setzero_ps()), unknown250(_mm_setzero_ps())
{
    FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool), 0, 0);
    pool.get()->unknown100 &= ~2u;
}

/* FUN_013e34f0: the base's fields, the three arrays, the limits and the
 * blend, the part at +0x200 with the model, the array at +0x230 with room
 * for three, then the pool made and its bit 1 of +0x100 cleared */
Object016ca768::Object016ca768(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                               void *unknown50)
    : Object016d3ef8(model, owner, name, unknown50), part200(model), values230(3)
{
    FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool), 0, 0);
    pool.get()->unknown100 &= ~2u;
}

/* FUN_013e2990: the base's fields, the three arrays, the four elements,
 * the count, the owned object null, three arrays, the count, the part at
 * +0x4f8 with the model, the vector at +0x510 and two arrays */
Object016ca608::Object016ca608(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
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

/* derived names: what slot 3 of Object016bffb0 reads: its frames under
 * names and the name of the one it takes (+0x3b0), handed on with the point */
struct Source00fb33a0 : Frames00f3bf40 { /* derived name */
    u8 unknown20[0x390];
    Name name3b0; /* +0x3b0 */
};

/* derived name: a point of the source (FUN_00fb2500, not traced; the float
 * is 0 here) */
void FUN_00fb2500(Float4A *point, const Source00fb33a0 *source, float unknown);

/* derived name: the point turned by the rotation, in place (leaf_013cd810.cpp) */
const Float4A *FUN_0134b990(const Float4A *rotation, const Float4A *point);

/* the append, compiled once in leaf_00f51f20.cpp (the row FUN_00f51f20) */
extern template void Array05943280<Record00f51f20>::push(const Record00f51f20 &);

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
    Joint013eb0a0 *joint8; /* +0x8 */
};

/* derived names: FUN_00fb33a0, slot 3: the source's point (FUN_00fb2500)
 * taken relative to the frame of the name at +0x3b0, turned back by the
 * joint's rotation (FUN_0135b050), its x dropped, turned again
 * (FUN_0134b990) and put back at the frame's position; appended with the
 * name (FUN_00f3bf40's form) */
// NONMATCHING: 779 bytes for 769 single-unit (round 1540D, 3 compiles): every block is the base's
// (jointFrame, the shared search, the two turns). Left: one register spill more (the records
// pointer, `mov [rbp-0xa8], r14` around the search's guard) and the stack slots in another order
// (the base: the frame lowest at rbp-0x90, the point at -0x70, the relative point and the flat one
// sharing -0x60); the search's array loaded before its name as in FUN_00f3bf40. Writing
// `name == frames.at(i).name` reverses the compare instead (tried, reverted)
void Object016bffb0::slot3(Array05943280<Record00f51f20> *records, const Source00fb33a0 *source)
{
    JointFrame013eb0a0 frame = jointFrame(joint8);
    const Float4A position = source->frame(source->name3b0).position;
    Float4A point;
    FUN_00fb2500(&point, source, 0.0f);
    Float4A relative(point.x - position.x, point.y - position.y, point.z - position.z, point.w);
    const Float4 *back = FUN_0135b050(&frame.rotation, &relative);
    Float4A flat(0.0f, back->y, back->z, back->w);
    const Float4A *turned = FUN_0134b990(&frame.rotation, &flat);
    point.x = position.x + turned->x;
    point.y = position.y + turned->y;
    point.z = position.z + turned->z;
    point.w = position.w;
    Record00f51f20 record;
    record.unknown0 = source->name3b0.index;
    record.unknown10 = point;
    records->push(record);
}
