/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_libc.h"

/* a result for each triangle of the object that has an area: its corners and plane, its element, its
 * word's index and the mask the records make. The records are only read through (0x21e64c, 0x21e679).
 * The object is handed over as its base (seven callers, 0x20c8cd to 0x133a7d9); that it is of the class
 * above is inferred from what is read of it */
void Object0021e350::FUN_0021e410(const Counted00c14bc0 *object,
                                  const Array01343a80<Record01368c90> *records, const void *shown)
{
    debugDrawShown(shown);
    const Object0021e410 *source = static_cast<const Object0021e410 *>(object);
    if (source->triangles.size() == 0)
        return;
    unsigned next = results.size();
    results.addDefault(source->triangles.size());
    /* the result's place is counted beside the triangle's, for one that is left out too (0x21e8dd,
     * 0x21e8e0; the same two in FUN_0021e920, 0x21f0e0) */
    for (unsigned i = 0; i < source->triangles.size(); ++i, ++next) {
        const Triangle0021e410 &triangle = source->triangles.at(i);
        Element0021e410 *element = source->elements.at(triangle.element);
        Object016b85e0 *node = element->node;
        Object01343880 *attributes = node ? node->component(D_57ca3d0) : 0;

        /* its corners, lane by lane (the third's are four loads, 0x21e527 to 0x21e53c), and its
         * plane; a triangle without area is left out */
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

/* derived name: whether a body's shape is one of the two kinds made of faces: the bodies are taken by
 * it twice (0x21ea24 to 0x21ea3d, 0x21edb4 to 0x21edcd), as FUN_013398d0's query takes them */
static inline bool hasFaces(const Object01343880 *body)
{
    if (!body)
        return false;
    const PhysicsShape *shape = static_cast<const VolumeExt *>(body)->PhysicsShape.get();
    return shape && (shape->shapeType == 5 || shape->shapeType == 6);
}

/* derived name: a list of faces for each body, made and given back together. INFERRED from the
 * delete's test: the count itself is tested, ahead of its scaling by 24 (0x21f131 to 0x21f13a), as in
 * Object016c7770's destructor (0x3dec5b), where the block's making is not in sight */
class FaceLists0021e920 /* derived name */
{
  public:
    explicit FaceLists0021e920(unsigned count) : lists(new Array01343a80<Entry01347230>[count]) {}

    ~FaceLists0021e920()
    {
        delete[] lists;
    }

    Array01343a80<Entry01347230> &at(unsigned index) /* derived name */
    {
        return lists[index];
    }

  private:
    Array01343a80<Entry01347230> *lists; /* derived name */
};

/* the corners of a face's one triangle or two */
static const unsigned D_14efa20[2][3] = {{0, 1, 2}, {0, 2, 3}};

/* a result for each face the box meets of the bodies' shapes: first every body's faces are asked for
 * and kept, a list for each (0x21e9e5 to 0x21ed66), then the results made of them. A face of four
 * corners is two triangles and has one result: the second is put over the first (its place is counted
 * by the face, 0x21f0e2) */
// NONMATCHING: the query's destructor, in line in the base (0x21ec2b to 0x21ed55), is a call here: the array's
// destructor costs the unit's inliner 270 of 225 for a local; the base calls it for the lists (0x21f145).
void Object0021e350::FUN_0021e920(const Array01343a80<Object01343880 *> *bodies, int mask,
                                  const Array01343a80<Record0021e920> *records,
                                  const Box013398d0 *box, const void *shown)
{
    debugDrawShown(shown);
    if (bodies->size() == 0)
        return;
    FaceLists0021e920 lists(bodies->size());
    unsigned filled = 0;
    for (unsigned i = 0; i < bodies->size(); ++i) {
        Object01343880 *body = bodies->at(i);
        if (!hasFaces(body))
            continue;
        FaceQuery0021e920 query;
        query.box.low = box->low;
        query.box.high = box->high;
        query.body = body;
        query.mask = mask;

        CommandQueue05938c40 *queue = D_5938c40->queue;
        queue->lockRead();
        queue->query(&query);
        queue->unlockRead();

        lists.at(filled) = query.faces;
        ++filled;
    }

    unsigned next = results.size();
    unsigned list = 0;
    for (unsigned i = 0; i < bodies->size(); ++i) {
        Object01343880 *body = bodies->at(i);
        if (!hasFaces(body))
            continue;
        const Array01343a80<Entry01347230> &faces = lists.at(list);
        const unsigned count = faces.size();
        results.addDefault(count);
        for (unsigned j = 0; j < count; ++j, ++next) {
            const Entry01347230 &face = faces.at(j);
            const unsigned triangles = face.unknown40 == 0 ? 1 : 2;
            for (unsigned k = 0; k < triangles; ++k) {
                /* each corner is read behind its own place in the table (0x21eea8 to 0x21eed7) */
                const Float4A &p = face.points[D_14efa20[k][0]];
                const Vector01063ac0 a(p.x, p.y, p.z, p.w);
                const Float4A &q = face.points[D_14efa20[k][1]];
                const Vector01063ac0 b(q.x, q.y, q.z, q.w);
                const Float4A &r = face.points[D_14efa20[k][2]];
                const Vector01063ac0 c(r.x, r.y, r.z, r.w);
                const Vector01063ac0 plane =
                    trianglePlane(Float4Data{a.x, a.y, a.z, a.w}, Float4Data{b.x, b.y, b.z, b.w},
                                  Float4Data{c.x, c.y, c.z, c.w});
                if (plane.x == 0.0f && plane.y == 0.0f && plane.z == 0.0f)
                    continue;

                Record00220c10 found(a, b, c, plane, 0);
                found.unknown48 = body;
                found.unknown50.words = face.words;
                found.unknown50.index = face.unknown54;
                found.mark.index = face.index;

                /* every bit without a record; else what each record gives for the bits of the
                 * face's object, held to the face's own where it has a +0x54 (0x21effe to
                 * 0x21f04f) */
                u32 bits = 0xffffffff;
                if (records->size() != 0) {
                    u32 kinds = 0;
                    if (const Value01347370 *object = face.unknown58.get()) {
                        kinds = object->unknown5c;
                        if (face.unknown54 >= 0)
                            kinds &= face.words.kinds;
                    }
                    bits = 0;
                    for (unsigned n = 0; n < records->size(); ++n) {
                        const Record0021e920 &record = records->at(n);
                        bits |= record.kinds & kinds ? record.met : record.other;
                    }
                }
                found.mark.mask = bits;
                results.at(next) = found;
            }
        }
        ++list;
    }
}
