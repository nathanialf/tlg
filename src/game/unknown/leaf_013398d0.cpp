/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <float.h>

#include "tlg_game_array01368c90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_renderable008f3650.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_game_vector.h"

void FUN_013439c0(Float4A *out, const Float4A *a, const Float4A *b); /* derived name */

void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

class Object013a6a50; /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern Type00503fb0 *D_59465f8;       /* derived name: PhysicsExt's type */

/* derived names: a section of a mesh that looks for what is about it: entered in the list below by
 * FUN_002075e0 (0x207a0f), taken out by FUN_00206f70. The rest is not traced */
struct Section013398d0 : Counted00c14bc0 { /* derived name */
    Object00214e10 *body;                  /* +0x10 */
    float unknown18;                       /* +0x18 */
    float unknown1c;                       /* +0x1c */
    u8 unknown20[0x8];
    Array01343a80<Float4Data> angles; /* +0x28: the turn of each of its points, in degrees */
    int groundMask; /* +0x40: handed on with the search for the ground (0x133cb5e, 0x133cc02) */
    u8 unknown44[0x8];
    int only; /* +0x4c: the one point to do, negative for all */
    int mask; /* +0x50: the search's */
    u8 unknown54[0x1c];
    Array01343a80<Name> names;                /* +0x70: the nodes it is for; none names them all */
    int filtered;                             /* +0x88: whether the two filters below are used */
    Array01343a80<Record01368c90> meshFilter; /* +0x90 */
    Array01343a80<Record01368c90> bodyFilter; /* +0xa8 */
    int following;                            /* +0xc0 */
    int held;                                 /* +0xc4 */
    int unknownc8;                            /* +0xc8 */
    int unknowncc;                            /* +0xcc */
    int turned;                               /* +0xd0: whether it is turned to the direction */
    u8 unknownd4[0xc];
    Float4A direction; /* +0xe0: all zero for none */
    u8 unknownf0[0x8];
    const void *unknownf8; /* +0xf8 */
    u8 unknown100[0x20];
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
    u8 unknown230[0x30];
    const Object0021e410 *source; /* +0x260 */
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
    query.box = box;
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
        HeapArray0029ce80<Object01343880 *> named;
        named.setHeap(D_57c9f20.get());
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

/* derived name: the way the section faces: its own direction, or the opposite of what is up where
 * it has none. In line at 0x133c6b4 to 0x133c745 and at 0x133ccc7 to 0x133cd93; that it is a
 * function is inferred: the copied lanes are integers where the tests read floats (0x133c730) */
static inline Float4A directionOf(const Section013398d0 &section, const Float4A &up)
{
    if (section.direction.x == 0.0f && section.direction.y == 0.0f && section.direction.z == 0.0f)
        return Float4A(-up.x, -up.y, -up.z, up.w);
    return section.direction;
}

/* derived name: slot 5 of Object016c66e8 (its table's word at 0x16c6720): each section entered is
 * moved to its body and gathers the triangles about it. The task itself is not read */
// NONMATCHING: written to 0x133ada2 (the triangles gathered), from 0x133c55f to 0x133d01a (the
// triangle it stands on, a record for each of its points) and from 0x133d2e5. The grid's cells, the
// pairs of triangles and the points carried with them (0x133ada2 to 0x133c55f) and the contacts' jobs
// (0x133d01a to 0x133d2e5) are not written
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
        Float4A up = ground.unknown40;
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
        if (atHeld) {
            /* the y axis of the body's rotation */
            const Float4A &q = body->frame10.rotation;
            const float xx = q.x * q.x;
            const float yy = q.y * q.y;
            const float zz = q.z * q.z;
            const float ww = q.w * q.w;
            const float inverse = 1.0f / (xx + yy + zz + ww);
            up.set(2.0f * (q.x * q.y - q.z * q.w) * inverse, (yy - xx - zz + ww) * inverse,
                   2.0f * (q.y * q.z + q.x * q.w) * inverse, 1.0f);
        }

        const Float4A &center = section->place.position;
        const float reach = fabsf(std::max(section->unknown18, section->unknown1c));
        const Box013398d0 box(Float4A(center.x - reach, center.y - reach, center.z - reach, 1.0f),
                              Float4A(center.x + reach, center.y + reach, center.z + reach, 1.0f));
        HeapArray0029ce80<Object01343880 *> bodies;
        bodies.setHeap(D_57c9f20.get());
        findBodies(bodies, *section, box);

        if (section->unknowncc) {
            section->grid.clear();
            HeapArray0029ce80<Record01368c90> noMeshFilter;
            noMeshFilter.setHeap(D_57c9f20.get());
            HeapArray0029ce80<Record01368c90> noBodyFilter;
            noBodyFilter.setHeap(D_57c9f20.get());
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
        }

        /* the triangle the section stood on, then the one it stands on now */
        int stood = -1;
        if (!atHeld && section->following) {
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
        Float4A point; /* set whole ahead of the pairs of triangles, which are not written */
        point = section->place.position;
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
                Float4A local;
                FUN_01343bb0(&local, Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                             Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
                facing = Object0020d4b0(axis, local).rotation;
            }

            const Float4A above(0.0f, section->unknown18, 0.0f, 1.0f);
            Float4A turnAbove;
            FUN_013439c0(&turnAbove, &placed, &facing.xyzw);
            Float4A start;
            FUN_01343bb0(&start, above, turnAbove);
            const Float4A below(0.0f, -section->unknown18, 0.0f, 1.0f);
            Float4A turnBelow;
            FUN_013439c0(&turnBelow, &placed, &facing.xyzw);
            Float4A end;
            FUN_01343bb0(&end, below, turnBelow);

            /* up to what is over the point, then down from there */
            const Float4A top(point.x + start.x, point.y + start.y, point.z + start.z, point.w);
            Hit0021f8b0 over;
            section->grid.FUN_0021f8b0(&over, &point, &top, -1);
            if (over.distance < FLT_MAX)
                start.set(over.point.x - point.x, over.point.y - point.y, over.point.z - point.z,
                          over.point.w);
            const Float4A from(point.x + start.x, point.y + start.y, point.z + start.z, point.w);
            const Float4A to(point.x + end.x, point.y + end.y, point.z + end.z, point.w);
            Hit0021f8b0 under;
            section->grid.FUN_0021f8b0(&under, &from, &to, section->groundMask);
            if (under.distance < FLT_MAX) {
                point = under.point;
                up = under.normal;
                triangle = under.triangle;
            }
            if (atHeld && under.distance >= FLT_MAX) {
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
            Float4A local;
            FUN_01343bb0(&local, Float4A(-direction.x, -direction.y, -direction.z, direction.w),
                         Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
            faced = Object0020d4b0(axis, local).rotation;
        }
        section->contacts.clear();
        for (u32 j = 0; j < section->angles.size(); ++j) {
            Float4A whole;
            FUN_013439c0(&whole, &placed, &faced.xyzw);
            const Float4Data &angle = section->angles.at(j);
            Float4A own;
            FUN_0020c3b0(&own, angle.x, angle.y, angle.z);
            Float4A pose;
            FUN_013439c0(&pose, &whole, &own);
            Record0020c3c0 contact;
            FUN_01343ce0(&contact, &point, &pose, section->unknown18, 0.0f);
            if (section->only < 0 || section->only == static_cast<int>(j))
                section->contacts.push(contact);
        }
    }
    D_57c9f70.lock.unlock();
}
