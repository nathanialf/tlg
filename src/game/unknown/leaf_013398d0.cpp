/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array01368c90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_game_vector.h"

void FUN_013439c0(Float4A *out, const Float4A *a, const Float4A *b); /* derived name */

class Object013a6a50; /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived names: a section of a mesh that looks for what is about it: entered in the list below by
 * FUN_002075e0 (0x207a0f), taken out by FUN_00206f70. The rest is not traced */
struct Section013398d0 : Counted00c14bc0 { /* derived name */
    Object00214e10 *body;                  /* +0x10 */
    float unknown18;                       /* +0x18 */
    float unknown1c;                       /* +0x1c */
    u8 unknown20[0x30];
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
    u8 unknownd0[0x28];
    const void *unknownf8; /* +0xf8 */
    u8 unknown100[0x20];
    int unknown120; /* +0x120 */
    u8 unknown124[0x3c];
    Float4A heldPosition; /* +0x160 */
    u8 unknown170[0x10];
    Float4A heldRotation; /* +0x180 */
    Place00214e10 place;  /* +0x190 */
    u8 unknown1b0[0x20];
    Object0021e350 grid; /* +0x1d0 */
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

/* derived name: slot 5 of Object016c66e8 (its table's word at 0x16c6720): each section entered is
 * moved to its body and gathers the triangles about it. The task itself is not read */
// NONMATCHING: 4,755 B of 15,022: written to 0x133ada2 (the triangles gathered) and from 0x133d2e5:
// 886 of that part's 1,095 instructions stand, registers aside; the two casts and the up vector
// (0x1339b1b to 0x1339c5a), the y axis (0x1339e47), the grid's cells, the pairs of triangles, the
// contacts and their jobs are not written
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
        Float4A turn(unitRotation());
        Float4A offset;
        if (section->held && section->unknown120) {
            Float4A product;
            FUN_013439c0(&product, &turn, &section->heldRotation);
            turn = product;
            offset = section->heldPosition;
        } else if (section->following) {
            Float4A product;
            FUN_013439c0(&product, &turn, &carried.xyzw);
            turn = product;
            offset = body->unknown290;
        } else {
            offset.set(0.0f, 0.0f, 0.0f, 0.0f);
        }
        Float4A rotation;
        FUN_013439c0(&rotation, &body->frame10.rotation, &turn);
        section->place.rotation = rotation;
        section->place.position.set(offset.x + position.x, offset.y + position.y,
                                    offset.z + position.z, position.w);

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
    }
    D_57c9f70.lock.unlock();
}
