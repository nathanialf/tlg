/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_plane_clip.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b2358 (config/vtables.derived.base.txt): it stores the vtable and releases
 * the block the pointer at +0x40 holds (tlg_game_block.h). The destructor is
 * the class's key function, so this file emits the vtable; the deleting one
 * is the compiler's. */
class Object00a66790 /* derived name */
{
  public:
    virtual int clip(Float4A *a, Float4A *b) const; /* derived name; FUN_00a66ab0 */
    virtual void slot1();                           /* derived name; FUN_00a66f50 */
    virtual ~Object00a66790();

    void set(const Float4A &size, const Float4A &rotation,
             const Float4A &position); /* derived name */

  private:
    /* whether a point in the box's own space lies within its bounds: asked of each
     * end (0xa66dd1 to 0xa66e13, 0xa66e15 to 0xa66e6c) */
    bool isInside(const Float4A &p) const /* derived name */
    {
        bool isWithin = false;
        if (boundsMin.x <= p.x && p.x <= boundsMax.x && boundsMin.y <= p.y && p.y <= boundsMax.y &&
            boundsMin.z <= p.z && p.z <= boundsMax.z)
            isWithin = true;
        return isWithin;
    }

    u8 unknown8[0x8];
    /* +0x10: half the box's size on each axis (slot 1 places the centres
     * of its faces with them), its w the size's */
    Float4A extent;    /* derived name */
    Float4A boundsMin; /* +0x20: derived name */
    Float4A boundsMax; /* +0x30: derived name */
    /* +0x40: the six planes of the faces (FUN_00a66840), an axis and a
     * distance each; slot 1 turns as many points as it holds */
    Array05943280<Float4A> planes; /* derived name */
    Float4A rotation;              /* +0x60: the box's rotation (slot 0 takes its conjugate) */
    Float4A position;              /* +0x70: derived name */
};

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: the point mirrored through the origin, its w kept */
static inline Float4A operator-(const Float4A &point)
{
    return Float4A(-point.x, -point.y, -point.z, point.w);
}

// NONMATCHING: 304 bytes for 336 single-unit, every instruction equal but two runs of four constant stores
// (+0x7c to +0x70 and +0x58 to +0x4c below the frame, each spanning two faces) that the build merges into
// one `vmovups` each; the base keeps eight `mov dword` (0xa66fc0, 0xa66fff). Copying named Float4A locals
// instead loads the extents as integers (`xor esi, 0x80000000`) (round 1136C, 3 compiles)
/* derived name: slot 1, FUN_00a66f50: the centres of the six faces, each
 * axis's negative side first, turned by the rotation in turn for the first
 * +0x48 of them; the turned point is not kept */
void Object00a66790::slot1()
{
    const float x = extent.x;
    const float y = extent.y;
    const float z = extent.z;
    const Float4A faces[6] = {-Float4A(x, 0.0f, 0.0f, 1.0f), Float4A(x, 0.0f, 0.0f, 1.0f),
                              -Float4A(0.0f, y, 0.0f, 1.0f), Float4A(0.0f, y, 0.0f, 1.0f),
                              -Float4A(0.0f, 0.0f, z, 1.0f), Float4A(0.0f, 0.0f, z, 1.0f)};
    Float4A turned;
    for (unsigned i = 0; i < planes.size(); ++i)
        FUN_01343bb0(&turned, faces[i], rotation);
}

Object00a66790::~Object00a66790() {}

/* derived names: the difference of two points and a point moved by an offset, the
 * point's w kept */
static inline Float4A operator-(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

static inline Float4A moved(const Float4A &point, const Float4A &offset) /* derived name */
{
    return Float4A(offset.x + point.x, offset.y + point.y, offset.z + point.z, point.w);
}

/* derived name: slot 0, FUN_00a66ab0: the segment from a to b cut by the box:
 * its ends taken into the box's space, 0 when a face has both of them behind
 * it, then cut by each face in turn; 0 when an end is still outside the
 * bounds, else 1, the ends taken back and written */
int Object00a66790::clip(Float4A *a, Float4A *b) const
{
    Float4A start;
    FUN_01343bb0(&start, *a - position, -rotation);
    Float4A end;
    FUN_01343bb0(&end, *b - position, -rotation);
    for (unsigned i = 0; i < planes.size(); ++i) {
        const Float4A &plane = planes.at(i);
        if (along(plane, start) - plane.w < 0.0f && beyond(plane, end, plane.w) < 0.0f)
            return 0;
    }
    for (unsigned i = 0; i < planes.size(); ++i) {
        const Float4A &plane = planes.at(i);
        const float alongStart = along(plane, start);
        const float startDistance = alongStart - plane.w;
        if (beyond(plane, end, plane.w) * startDistance > 0.0f)
            continue;
        const float denominator = beyond(plane, end, alongStart);
        if (fabsf(denominator) > 1e-5f) {
            const float ratio = -startDistance / denominator;
            const float t = ratio < 0.0f ? 0.0f : (ratio < 1.0f ? ratio : 1.0f);
            const Float4A point(start.x + t * (end.x - start.x), start.y + t * (end.y - start.y),
                                start.z + t * (end.z - start.z), start.w);
            if (startDistance >= 0.0f)
                end = point;
            else
                start = point;
        }
    }
    const bool isStartInside = isInside(start);
    const bool isEndInside = isInside(end);
    if (!isStartInside || !isEndInside)
        return 0;
    Float4A turnedStart;
    FUN_01343bb0(&turnedStart, start, rotation);
    *a = moved(turnedStart, position);
    Float4A turnedEnd;
    FUN_01343bb0(&turnedEnd, end, rotation);
    *b = moved(turnedEnd, position);
    return 1;
}

/* the append is FUN_00a670a0, instantiated in its own unit (leaf_00a670a0.cpp) */
extern template void Array05943280<Float4A>::push(const Float4A &);

/* derived name: grows the box's bounds over a point, its w left */
static inline void include(Float4A &low, Float4A &high, float x, float y, float z)
{
    low.x = low.x < x ? low.x : x;
    low.y = low.y < y ? low.y : y;
    low.z = low.z < z ? low.z : z;
    high.x = high.x > x ? high.x : x;
    high.y = high.y > y ? high.y : y;
    high.z = high.z > z ? high.z : z;
}

/* derived names: FUN_00a66840, called by FUN_00733dc0: the box made from a
 * size (its absolute value on each axis), its bounds from minus to plus the
 * extent grown by 1e-5 each way, the six planes of its faces appended (the
 * positive side of each axis first, the distance minus the extent), then the
 * rotation and the position */
void Object00a66790::set(const Float4A &size, const Float4A &rotation_, const Float4A &position_)
{
    const float x = fabsf(size.x);
    const float y = fabsf(size.y);
    const float z = fabsf(size.z);
    const float w = size.w;
    extent.set(x, y, z, w);
    boundsMin.set(-x, -y, -z, w);
    boundsMax.set(x, y, z, w);
    include(boundsMin, boundsMax, boundsMax.x + 1e-5f, boundsMax.y + 1e-5f, boundsMax.z + 1e-5f);
    include(boundsMin, boundsMax, boundsMin.x - 1e-5f, boundsMin.y - 1e-5f, boundsMin.z - 1e-5f);
    planes.push(Float4A(1.0f, 0.0f, 0.0f, -x));
    planes.push(-Float4A(1.0f, 0.0f, 0.0f, -x));
    planes.push(Float4A(0.0f, 1.0f, 0.0f, -y));
    planes.push(-Float4A(0.0f, 1.0f, 0.0f, -y));
    planes.push(Float4A(0.0f, 0.0f, 1.0f, -z));
    planes.push(-Float4A(0.0f, 0.0f, 1.0f, -z));
    rotation = rotation_;
    position = position_;
}
