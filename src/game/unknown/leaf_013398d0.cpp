/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <float.h>

#include "tlg_game_array01368c90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_renderable008f3650.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_game_vector.h"

void FUN_013439c0(Float4A *out, const Float4A *a, const Float4A *b); /* derived name */

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived name: the rotation of three angles in degrees, as leaf_003e8300.cpp has it: a value, whose
 * slot is its own and stands behind the products' it goes into (+0x200, 0x133cf6b). The base has the
 * three floats of a record, the call and the product also at 0x2b751a, 0x41c52d and 0x41f22e */
static inline Float4A rotationOf(const Float4Data &angles)
{
    Float4A rotation;
    FUN_0020c3b0(&rotation, angles.x, angles.y, angles.z);
    return rotation;
}

class Object013a6a50; /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern Type00503fb0 *D_59465f8;       /* derived name: PhysicsExt's type */

/* derived names: what the jobs below fill for the section, 0x1c bytes, all zero from its
 * constructor (0x133d0ff, 0x133d105); its members are not traced */
struct Record013398d0 { /* derived name */

    Record013398d0()
        : unknown0(0), unknown4(0), unknown8(0), unknownc(0), unknown10(0), unknown14(0),
          unknown18(0)
    {
    }

    int unknown0;
    int unknown4;
    int unknown8;
    int unknownc;
    int unknown10;
    int unknown14;
    int unknown18;
};

/* derived names: the task of the job for one record of a section's contacts (vtable 0x16a7790,
 * whose destructors stand in leaf_0020d890.cpp; its fields from 0x133d1f0 to 0x133d26c).
 * FUN_00208ba0 reads the records at +0x18, the index at +0x20, the triangles at +0x30, the
 * contact at +0x38 and the pointer at +0x68 (0x208bf3, 0x208c2f, 0x208c7a) */
class Object016a7790 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a7790(Array01343a80<u32> *unknown10_, Array01343a80<Record013398d0> *results_,
                   u32 index_, int *unknown28_, const Array01343a80<Record00220c10> *triangles_,
                   Record0020c3c0 *contact_, int groundMask_, int unknown44_, int unknown48_,
                   const Float4A &direction_, int triangle_, const void *unknown68_)
        : unknown10(unknown10_), results(results_), index(index_), unknown28(unknown28_),
          triangles(triangles_), contact(contact_), groundMask(groundMask_), unknown44(unknown44_),
          unknown48(unknown48_), direction(direction_), triangle(triangle_), unknown68(unknown68_)
    {
    }

    Array01343a80<u32> *unknown10;                  /* +0x10 */
    Array01343a80<Record013398d0> *results;         /* +0x18 */
    u32 index;                                      /* +0x20 */
    int *unknown28;                                 /* +0x28 */
    const Array01343a80<Record00220c10> *triangles; /* +0x30 */
    Record0020c3c0 *contact;                        /* +0x38 */
    int groundMask;                                 /* +0x40 */
    int unknown44;                                  /* +0x44 */
    int unknown48;                                  /* +0x48 */
    Float4A direction;                              /* +0x50 */
    int triangle;                                   /* +0x60 */
    const void *unknown68;                          /* +0x68 */
};

void FUN_00208ba0(Object016a7790 *task); /* derived name; not written */

/* derived names: a section of a mesh that looks for what is about it: entered in the list below by
 * FUN_002075e0 (0x207a0f), taken out by FUN_00206f70. The rest is not traced */
struct Section013398d0 : Counted00c14bc0 { /* derived name */
    Object00214e10 *body;                  /* +0x10 */
    float unknown18;                       /* +0x18 */
    float unknown1c;                       /* +0x1c */
    u8 unknown20[0x8];
    Array01343a80<Float4Data> angles; /* +0x28: the turn of each of its points, in degrees */
    int groundMask; /* +0x40: handed on with the search for the ground (0x133cb5e, 0x133cc02) */
    int unknown44;  /* +0x44: goes to the jobs as the other two do (0x133d18e, 0x133d183) */
    int unknown48;  /* +0x48 */
    int only;       /* +0x4c: the one point to do, negative for all */
    int mask;       /* +0x50: the search's */
    u8 unknown54[0x1c];
    Array01343a80<Name> names;                /* +0x70: the nodes it is for; none names them all */
    int filtered;                             /* +0x88: whether the two filters below are used */
    Array01343a80<Record01368c90> meshFilter; /* +0x90 */
    Array01343a80<Record0021e920> bodyFilter; /* +0xa8 */
    int following;                            /* +0xc0 */
    int held;                                 /* +0xc4 */
    int unknownc8;                            /* +0xc8 */
    int unknowncc;                            /* +0xcc */
    int turned;                               /* +0xd0: whether it is turned to the direction */
    u8 unknownd4[0xc];
    Float4A direction;     /* +0xe0: all zero for none */
    const void *unknownf0; /* +0xf0: whether the cells are walked (0x133b3ca) */
    const void *unknownf8; /* +0xf8 */
    u8 unknown100[0x8];
    const void
        *unknown108; /* +0x108: tested beside each triangle that carries the point (0x133bc88) */
    const void *unknown110; /* +0x110: goes to the jobs (0x133d187) */
    u8 unknown118[0x8];
    int unknown120; /* +0x120 */
    u8 unknown124[0x3c];
    Float4A heldPosition; /* +0x160 */
    u8 unknown170[0x10];
    Float4A heldRotation; /* +0x180 */
    Place00214e10 place;  /* +0x190 */
    int triangleChanged;  /* +0x1b0 */
    int triangle;         /* +0x1b4: the one it stands on, an index of the grid's results */
    Array05943280<Record0020c3c0> contacts; /* +0x1b8 */
    Object0021e350 grid;                    /* +0x1d0 */
    Array01343a80<u32>
        unknown230; /* +0x230: emptied ahead of the jobs (0x133d01a); its elements are
                                    * not traced */
    Array01343a80<Record013398d0> results; /* +0x248: two for each record of contacts */
    const Object0021e410 *source;          /* +0x260 */
    u8 unknown268[0x28];
    int unknown290; /* +0x290: its address goes to the jobs (0x133d14e); the class is not traced */
};

/* derived name: the sections entered (the block at 0x57c9f70, the count at 0x57c9f78, the lock at
 * 0x57c9f84): this file has it, as its initialiser shows (FUN_00208600, 0x208812 to 0x208850),
 * which makes it beside the constants of tlg_game_vector.h that the function below reads (W at
 * 0x57c9f10, Y at 0x57c9f30) */
Array01343a80<Ref00503fb0<Section013398d0>> D_57c9f70;

/* derived name: a rotation made unit length, or this file's VECTOR_W when it is too short to scale
 * (0x1339a1e to 0x1339ae3), as func_00f909f0.cpp has it: the lanes of either arm are moved as four
 * 32-bit values and stored once behind the join (0x1339ae3 to 0x1339af8) */
static inline Float4A normalized(const Float4A &q)
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
    }
    return Float4A(VECTOR_W);
}

/* derived name: the rigid bodies the physics find in the box, each once, on the heap
 * "mesh_section_before"; when the section names nodes, those of these nodes alone (0x1339f8c to
 * 0x133a63b). That it is a function is inferred: its query is destroyed at its end (0x133a5eb),
 * ahead of what comes next */
static inline void findBodies(HeapArray0029ce80<Object01343880 *> &bodies,
                              const Section013398d0 &section, const Box013398d0 &box)
{
    BoxQuery013398d0 query;
    /* the two corners one behind the other, 16 bytes each (0x133a0e4 to 0x133a107), as makeCells()
     * takes them */
    query.box.low = box.low;
    query.box.high = box.high;
    query.mask = section.mask;
    query.found.setHeap(D_57c9f20.get());

    CommandQueue05938c40 *queue = D_5938c40->queue;
    queue->lockRead();
    queue->query(&query);
    queue->unlockRead();

    const u32 number = query.found.size();
    for (u32 i = 0; i < number; ++i) {
        Object01343880 *component = query.found.at(i);
        const int type = static_cast<const VolumeExt *>(component)->PhysicsShape.get()->shapeType;
        if (type != 5 && type != 6)
            continue;
        if (!component->isKindOf(D_5946a58))
            continue;
        if (!bodies.contains(component))
            bodies.pushOwned(component);
    }

    if (section.names.size() != 0) {
        HeapArray0029ce80<Object01343880 *> named(D_57c9f20.get());
        for (u32 i = 0; i < bodies.size(); ++i) {
            Object01343880 *component = bodies.at(i);
            const Object016b85e0 *node = component->node;
            if (node && section.names.contains(node->name210))
                named.pushOwned(component);
        }
        bodies.assignOwned(named);
    }
}

/* a result for each triangle of what the body draws that has an area, as FUN_0021e410 makes them
 * from its own source (leaf_0021e410.cpp): the statements are its own where the instructions are
 * (0x133a949 to 0x133ad43 beside 0x21e4f0 to 0x21e8e6); the triangle's element is the object's
 * lookup (0x133a88b) */
inline void Object0021e350::addDrawn(const Object016c70d0 *source,
                                     const Array01343a80<Record01368c90> *records, const void *)
{
    if (source->triangles.size() == 0)
        return;
    unsigned next = results.size();
    results.addDefault(source->triangles.size());
    for (unsigned i = 0; i < source->triangles.size(); ++i, ++next) {
        const Triangle016c70d0 &triangle = source->triangles.at(i);
        Object01343880 *element =
            static_cast<Object01343880 *>(source->reference(triangle.reference));
        Object016b85e0 *node = element->node;
        Object01343880 *attributes = node ? node->component(D_57ca3d0) : 0;

        const Float4Data &p = triangle.corners[0];
        const Float4Data &q = triangle.corners[1];
        const Float4Data &r = triangle.corners[2];
        const Vector01063ac0 a(p.x, p.y, p.z, p.w);
        const Vector01063ac0 b(q.x, q.y, q.z, q.w);
        const Vector01063ac0 c(r.x, r.y, r.z, r.w);
        const Vector01063ac0 plane =
            trianglePlane(Float4Data{a.x, a.y, a.z, a.w}, Float4Data{b.x, b.y, b.z, b.w},
                          Float4Data{c.x, c.y, c.z, c.w});
        if (plane.x == 0.0f && plane.y == 0.0f && plane.z == 0.0f)
            continue;

        Record00220c10 found(a, b, c, plane, element);
        found.mark.index = triangle.index;

        /* every bit without a record; else those the records set and none clears */
        u32 mask = 0xffffffff;
        if (records->size() != 0) {
            u32 set = 0;
            u32 cleared = 0;
            for (unsigned j = 0; j < records->size(); ++j) {
                const Record01368c90 &record = records->at(j);
                if (record.names8.size() != 0 && !(node && record.names8.contains(node->name210)))
                    continue;
                if (record.unknown20.size() == 0)
                    continue;
                if (attributes &&
                    record.unknown20.contains(
                        wordsOf(attributes)->value(record.attribute, triangle.index))) {
                    set |= record.setListed;
                    cleared |= record.clearedListed;
                    continue;
                }
                set |= record.setOther;
                cleared |= record.clearedOther;
            }
            mask = set & ~cleared;
        }
        found.mark.mask = mask;
        results.at(next) = found;
    }
}

/* derived names: a triangle and its plane */
struct Facet013398d0 { /* derived name */

    explicit Facet013398d0(const Float4Data *from)
    {
        const Float4Data &p = from[0];
        const Float4Data &q = from[1];
        const Float4Data &r = from[2];
        /* each lane read once, for the plane and for the copy (0x133b71d to 0x133b73a, 0x133b81a to
         * 0x133b832), as addDrawn() reads them (0x133a949) */
        const Vector01063ac0 a(p.x, p.y, p.z, p.w);
        const Vector01063ac0 b(q.x, q.y, q.z, q.w);
        const Vector01063ac0 c(r.x, r.y, r.z, r.w);
        const Vector01063ac0 made =
            trianglePlane(Float4Data{a.x, a.y, a.z, a.w}, Float4Data{b.x, b.y, b.z, b.w},
                          Float4Data{c.x, c.y, c.z, c.w});
        corners[0] = a;
        corners[1] = b;
        corners[2] = c;
        plane = made;
    }

    /* derived name: whether it has no area, so no normal (0x133b90c to 0x133b91e, 0x133b93c to
     * 0x133b94c) */
    bool isFlat() const
    {
        return plane.x == 0.0f && plane.y == 0.0f && plane.z == 0.0f;
    }

    /* the types of a result's first 0x40 bytes (Record00220c10) */
    Vector01063ac0 corners[3]; /* +0x0 */
    Vector01063ac0 plane;      /* +0x30 */
};

/* derived names: a triangle of the body now and as it was in the frame before, 0x80 bytes
 * (0x133bbee), aligned to 16 (0x133ba72) */
struct Pair013398d0 { /* derived name */

    explicit Pair013398d0(const Triangle016c70d0 &triangle)
        : now(triangle.corners), before(triangle.before)
    {
    }

    Facet013398d0 now;    /* +0x0 */
    Facet013398d0 before; /* +0x40 */
};

/* derived name: the axes a triangle carries: across its first edge, its normal, the edge made of
 * length one, and its middle with the first corner's last lane. In line at 0x133bcd7 to 0x133bfaf
 * and at 0x133c116 to 0x133c2ff, the second without the last lane, which its reader does not take */
static inline Matrix01343890 axesOf(const Facet013398d0 &facet)
{
    const Vector01063ac0 &p = facet.corners[0];
    const Vector01063ac0 &q = facet.corners[1];
    const Vector01063ac0 &r = facet.corners[2];
    /* read by its lanes, as a corner is in the facet itself, ahead of the length and its test
     * (0x133bcf2 to 0x133bd01; 0x133c13a, 0x133c172, 0x133c17e) */
    const Vector01063ac0 n(facet.plane.x, facet.plane.y, facet.plane.z, facet.plane.w);
    Vector01063ac0 e(q.x - p.x, q.y - p.y, q.z - p.z, 0.0f);
    e.normalize();
    return Matrix01343890(n.y * e.z - n.z * e.y, n.z * e.x - n.x * e.z, n.x * e.y - n.y * e.x, 0.0f,
                          n.x, n.y, n.z, 0.0f, e.x, e.y, e.z, 0.0f, (p.x + q.x + r.x) / 3.0f,
                          (p.y + q.y + r.y) / 3.0f, (p.z + q.z + r.z) / 3.0f, p.w);
}

/* derived name: a point through a matrix, its last lane one (0x133c108 to 0x133c1f7, 0x133c2b7 to
 * 0x133c37a) */
static inline Float4A pointThrough(const Matrix01343890 &matrix, const Float4A &point)
{
    const Float4A *m = matrix.rows;
    return Float4A(point.x * m[0].x + point.y * m[1].x + point.z * m[2].x + m[3].x,
                   point.x * m[0].y + point.y * m[1].y + point.z * m[2].y + m[3].y,
                   point.x * m[0].z + point.y * m[1].z + point.z * m[2].z + m[3].z, 1.0f);
}

/* derived name: what is up for a rotation, its y axis. In line at 0x1339e47 to 0x1339eec and at
 * 0x133c3ca to 0x133c47e; FUN_013533f0's formula is another, without the division */
static inline Float4A upOf(const Float4A &q)
{
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float zz = q.z * q.z;
    const float ww = q.w * q.w;
    const float inverse = 1.0f / (xx + yy + zz + ww);
    return Float4A(2.0f * (q.x * q.y - q.z * q.w) * inverse, (yy - xx - zz + ww) * inverse,
                   2.0f * (q.y * q.z + q.x * q.w) * inverse, 1.0f);
}

/* derived name: where the way from one point to another meets a triangle; not written (0x133c382,
 * its one call here). What the last argument is, 1 here, is not traced */
int FUN_0021e060(const Vector01063ac0 *a, const Vector01063ac0 *b, const Vector01063ac0 *c,
                 const Vector01063ac0 *plane, const Float4A *from, const Float4A *to, Float4A *met,
                 int unknown);

/* derived name: the way the section faces: its own direction, or the opposite of what is up where
 * it has none. In line at 0x133c6b4 to 0x133c745 and at 0x133ccc7 to 0x133cd93; that it is a
 * function is inferred: the copied lanes are integers where the tests read floats (0x133c730) */
static inline Float4A directionOf(const Section013398d0 &section, const Float4A &up)
{
    if (section.direction.x == 0.0f && section.direction.y == 0.0f && section.direction.z == 0.0f)
        return Float4A(-up.x, -up.y, -up.z, up.w);
    /* copied as four plain floats: three loads of 4 bytes (0x133c730, 0x133c737, 0x133c73e), where an
     * aligned vector copied by its lanes has one of 8 for the last two */
    return Float4A(static_cast<const Float4Data &>(section.direction));
}

/* derived name: a job for one contact: the values are read ahead of the job's making (0x133d183 to
 * 0x133d1a6, the call at 0x133d1bc), as startSlot6() of leaf_00ce5af0.cpp has them */
static inline void startContact(const JobDescriptor00d680b0 &descriptor,
                                Array01343a80<u32> *unknown10,
                                Array01343a80<Record013398d0> *results, u32 index, int *unknown28,
                                const Array01343a80<Record00220c10> *triangles,
                                Record0020c3c0 *contact, int groundMask, int unknown44,
                                int unknown48, const Float4A &direction, int triangle,
                                const void *unknown68)
{
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object016a7790 *task = new (job->space())
        Object016a7790(unknown10, results, index, unknown28, triangles, contact, groundMask,
                       unknown44, unknown48, direction, triangle, unknown68);
    job->attach(task);
    job->release();
}

/* derived name: slot 5 of Object016c66e8 (its table's word at 0x16c6720): each section entered is
 * moved to its body and gathers the triangles about it. The task itself is not read */
// NONMATCHING: 14,856 B of 15,022; 2,656 of 2,851 instructions in common with the registers and the
// frame's offsets masked. Not written: the three loops over the grid's sizes (0x133b3ca, 122 B). Left, by
// address: which registers hold the body and its rotation's address from 0x1339a1e to 0x1339dc5, the second
// tests the base makes at 0x133c6a7 and 0x133ccb0 where ours goes past them, the products' order from
// 0x133bdaf to 0x133c37a, which of the two selects at 0x133c39b and 0x133c3a0 is the outer one, the bodies'
// heap index read ahead of their loop (0x133a192; FUN_0021e920, which is handed them, is not written)
void FUN_013398d0(Object013a6a50 *) /* derived name */
{
    D_57c9f70.lock.lock();
    for (u32 i = 0; i < D_57c9f70.size(); ++i) {
        Section013398d0 *section = D_57c9f70.at(i).get();
        section->body->FUN_00216780();
        Object00214e10 *body = section->body;

        /* where the section is held, or moved with what the body stands on, or the body alone */
        const Quaternion carried(
            normalized(body->unknown280)); /* copied by its lanes behind the join, 0x1339ae3 */
        const Float4A position = body->frame10.position;
        /* what the body stands on: drawn, or of the physics, and which of its triangles */
        const Result013685a0 &ground = body->records130[1];
        const Object016b9108 *object = ground.object;
        const Float4A carriedOffset = body->unknown290; /* read ahead of the casts, 0x1339b22 */
        const Object016b9108 *drawn = object && object->isKindOf(D_5948180) ? object : 0;
        const Object016b9108 *physics = object && object->isKindOf(D_59465f8) ? object : 0;
        /* read as four plain floats: four loads of 4 bytes (0x1339c05, 0x1339c26, 0x1339c35,
         * 0x1339c44), where an aligned vector copied by its lanes is two of 8 (0x133cb89) */
        Float4A up(static_cast<const Float4Data &>(ground.unknown40));
        const int groundTriangle = ground.pair60.unknown0;
        int atHeld = 0;
        Float4A turn(unitRotation());
        Float4A offset;
        if (section->held && section->unknown120) {
            atHeld = 1;
            Float4A product;
            FUN_013439c0(&product, &turn, &section->heldRotation);
            turn = product;
            offset = section->heldPosition;
        } else if (section->following) {
            Float4A product;
            FUN_013439c0(&product, &turn, &carried.xyzw);
            turn = product;
            offset = carriedOffset;
        } else {
            offset.set(0.0f, 0.0f, 0.0f, 0.0f);
        }
        Float4A rotation;
        FUN_013439c0(&rotation, &body->frame10.rotation, &turn);
        section->place.rotation = rotation;
        section->place.position.set(offset.x + position.x, offset.y + position.y,
                                    offset.z + position.z, position.w);
        if (atHeld)
            up = upOf(body->frame10.rotation);

        /* the place is read once, ahead of the box: its lanes stay in registers over the box's stores
         * (xmm9 to xmm11, 0x1339f2f to 0x1339f62) */
        const Float4A center = section->place.position;
        const float reach = fabsf(std::max(section->unknown18, section->unknown1c));
        Box013398d0 box; /* of the empty one the last lanes are left (0x1339f0e, 0x1339f19) */
        box.low.x = center.x - reach;
        box.low.y = center.y - reach;
        box.low.z = center.z - reach;
        box.high.x = center.x + reach;
        box.high.y = center.y + reach;
        box.high.z = center.z + reach;
        HeapArray0029ce80<Object01343880 *> bodies(D_57c9f20.get());
        findBodies(bodies, *section, box);

        if (section->unknowncc) {
            section->grid.clear();
            HeapArray0029ce80<Record01368c90> noMeshFilter(D_57c9f20.get());
            HeapArray0029ce80<Record0021e920> noBodyFilter(D_57c9f20.get());
            if (section->source->unknown18)
                section->grid.FUN_0021e410(section->source,
                                           section->filtered ? &section->meshFilter : &noMeshFilter,
                                           section->unknownf8);
            else
                section->grid.addDrawn(section->body->held120.get(),
                                       section->filtered ? &section->meshFilter : &noMeshFilter,
                                       section->unknownf8);
            section->grid.FUN_0021e920(&bodies, section->mask,
                                       section->filtered ? &section->bodyFilter : &noBodyFilter,
                                       &box, section->unknownf8);
            section->grid.makeCells(box);
            /* 0x133b3ca to 0x133b448, with +0xf0 set and cells made: three loops over the grid's size
             * that count and do nothing else, and no count is read on either way out of them
             * (0x133b457, 0x133b49b): what stood in them is not known, and not written */
        }
        Float4A point;
        /* read whole into a vector register by one unaligned load, straight from the section
         * (0x133b65b), where the vector's own copy is an aligned one (0x133bc8f) */
        _mm_store_ps(&point.x, static_cast<const Float4Data &>(section->place.position).vector());
        int carriedAlong = 0; /* 0x133b663, 0x133c3cf */

        if (section->unknownc8) {
            Array01343a80<Pair013398d0> pairs;
            const Object016c70d0 *source = section->body->held120.get();
            for (u32 j = 0; j < source->triangles.size(); ++j) {
                const Pair013398d0 pair(source->triangles.at(j));
                if (pair.now.isFlat())
                    continue;
                if (pair.before.isFlat())
                    continue;
                /* copied by lanes, the third corner's in four stores (0x133bbfc to 0x133bc1a), as
                 * addDrawn() assigns a result, not by the vector's copy constructor, one move each */
                *pairs.appendOwned() = pair;
            }

            /* the body's place taken along by each triangle that moved: from the axes it had to
             * those it has. Where the way from there to the point meets the triangle, the point is
             * put (the same vector is handed over as the way's end and for the answer, 0x133c287,
             * 0x133c34d) */
            const void *shown = section->unknown108;
            Float4A met;
            met = point; /* whole, 0x133bc8f and 0x133bca6 */
            int any = 0;
            for (u32 j = 0; j < pairs.size(); ++j) {
                const Pair013398d0 &pair = pairs.at(j);
                const Matrix01343890 before = axesOf(pair.before);
                const Matrix01343890 back = inverse(before);
                /* seen from the triangle as it was (0x133c14b to 0x133c1f7), ahead of the axes it has
                 * now (their length is tested at 0x133c22d) */
                const Float4A local = pointThrough(back, position);
                const Matrix01343890 now = axesOf(pair.now);
                const Float4A from = pointThrough(now, local);
                const int found =
                    FUN_0021e060(&pair.now.corners[0], &pair.now.corners[1], &pair.now.corners[2],
                                 &pair.now.plane, &from, &met, &met, 1);
                if (found)
                    any = 1;
                /* the base writes the one a second time (0x133c390 beside 0x133c38b), for an answer
                 * with +0x108 set (tested at 0x133c398, the answer again at 0x133c39e): an arm of its
                 * own. That a drawing stood in it, empty in this build, is inferred */
                if (found && shown) {
                    debugDrawVector(met);
                    any = 1;
                }
            }
            if (any) {
                carriedAlong = any;
                point = met;
                up = upOf(body->frame10.rotation);
            }
            pairs.clearOwned();
        }

        /* the triangle the section stood on, then the one it stands on now */
        int stood = -1;
        /* both flags are ints to the end: joined by an `or` (0x133c573), the first tested again as
         * four bytes (0x133cbd5) */
        if (atHeld == 0 && carriedAlong == 0 && section->following) {
            /* the last of several: the walk goes on behind a match (0x133c5fc), and a triangle of
             * the drawn object under another number is still held against the physics object
             * (0x133c5e2, 0x133c5e8) */
            const Array01343a80<Record00220c10> &found = section->grid.found();
            for (u32 j = 0; j < found.size(); ++j) {
                const Record00220c10 &record = found.at(j);
                if (drawn && drawn == record.unknown40 && groundTriangle == record.mark.index)
                    stood = j;
                else if (physics && physics == record.unknown48 &&
                         groundTriangle == record.mark.index)
                    stood = j;
            }
        }
        int triangle = stood;
        const Float4A &placed = section->place.rotation; /* one address for all, 0x133c6a0 */
        if (section->following) {
            /* the turn from this file's VECTOR_Y to the way the section faces, seen from its place.
             * The same statements stand behind the search (0x133ccc0 to 0x133cf0e). The axis is
             * copied ahead of the call (0x133c7af, 0x133cde3) */
            const Float4A direction = directionOf(*section, up);
            Quaternion facing(VECTOR_W);
            if (section->turned) {
                const Float4A axis(VECTOR_Y);
                const Float4A &rotation = section->place.rotation;
                /* the way seen from the place is handed back by value: a slot of its own that
                 * nothing shares (+0x310, 0x133c798), ahead of its two arguments' */
                facing =
                    Object0020d4b0(
                        axis,
                        turnedPoint(Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                                    Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w)))
                        .rotation;
            }

            /* each result's slot stands ahead of its arguments' (+0x2e0, +0x2d0, +0x2c0 at 0x133c8ae
             * to 0x133c8f7; +0x2b0, +0x2a0, +0x290 at 0x133c90d to 0x133c95d) */
            Float4A start = turnedPoint(Float4A(0.0f, section->unknown18, 0.0f, 1.0f),
                                        product(placed, facing.xyzw));
            const Float4A end = turnedPoint(Float4A(0.0f, -section->unknown18, 0.0f, 1.0f),
                                            product(placed, facing.xyzw));

            /* up to what is over the point, then down from there */
            /* the point as it is ahead of both: read once (0x133c97a, 0x133c991, 0x133c99a, 0x133c9ed)
             * and used behind the first as well (0x133caa8 to 0x133cab0, 0x133cad6 to 0x133cb56),
             * though the first is handed the point's address (0x133c9b7) */
            const Float4A at = point; /* derived name */
            const Float4A top(at.x + start.x, at.y + start.y, at.z + start.z, at.w);
            Hit0021f8b0 over;
            section->grid.FUN_0021f8b0(&over, &point, &top, -1);
            if (over.distance < FLT_MAX)
                start.set(over.point.x - at.x, over.point.y - at.y, over.point.z - at.z,
                          over.point.w);
            const Float4A from(at.x + start.x, at.y + start.y, at.z + start.z, at.w);
            const Float4A to(at.x + end.x, at.y + end.y, at.z + end.z, at.w);
            Hit0021f8b0 under;
            section->grid.FUN_0021f8b0(&under, &from, &to, section->groundMask);
            if (under.distance < FLT_MAX) {
                point = under.point;
                up = under.normal;
                triangle = under.triangle;
            }
            if (under.distance >= FLT_MAX && atHeld) { /* 0x133cbd5 */
                Hit0021f8b0 nearest;
                section->grid.FUN_0021f350(&nearest, &placed, &point, section->groundMask, 0,
                                           FLT_MAX, FLT_MAX, FLT_MAX);
                if (nearest.distance < FLT_MAX) {
                    point = nearest.point;
                    up = nearest.normal;
                    triangle = nearest.triangle;
                }
            }
        }
        if (stood != triangle)
            section->triangleChanged = 1;
        section->triangle = triangle;

        /* a record for each of its points, turned to where the section faces now */
        const Float4A direction = directionOf(*section, up);
        Quaternion faced(VECTOR_W);
        if (section->turned) {
            const Float4A axis(VECTOR_Y);
            const Float4A &rotation = section->place.rotation;
            faced = Object0020d4b0(
                        axis,
                        turnedPoint(Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                                    Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w)))
                        .rotation;
        }
        section->contacts.removeAll(); /* the block kept, 0x133cf11 */
        for (u32 j = 0; j < section->angles.size(); ++j) {
            /* the product, its first factor and the angles' rotation: three values, each in a slot
             * of its own in that order (+0x220, +0x210, +0x200; 0x133cf90, 0x133cf48, 0x133cf6b) */
            Record0020c3c0 contact;
            FUN_01343ce0(&contact, point,
                         product(product(placed, faced.xyzw), rotationOf(section->angles.at(j))),
                         section->unknown18, 0.0f);
            /* two pushes, one for all points and one for the one asked for: each has its arguments
             * made (0x133cfdc to 0x133cfe4, 0x133cff0 to 0x133cff8), the call alone is shared */
            if (section->only < 0)
                section->contacts.push(contact);
            else if (section->only == static_cast<int>(j))
                section->contacts.push(contact);
        }

        /* a job for each record, with the way the section faces and the triangle it stands on */
        section->unknown230.removeAll();
        section->results.setSizeOwned(2 * section->contacts.size());
        JobDescriptor00d680b0 descriptor(FUN_00208ba0);
        descriptor.flags = 0x50;
        for (u32 j = 0; j < section->contacts.size(); ++j)
            startContact(descriptor, &section->unknown230, &section->results, j,
                         &section->unknown290, &section->grid.found(), &section->contacts.at(j),
                         section->groundMask, section->unknown44, section->unknown48, direction,
                         triangle, section->unknown110);
    }
    D_57c9f70.lock.unlock();
}
