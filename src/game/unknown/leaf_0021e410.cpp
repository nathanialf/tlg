/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_libc.h"

/* derived names: what the object below keeps of each node it was made from
 * (the pointer goes to a result's +0x40); the rest is not traced */
struct Element0021e410 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28: null for one without a node (0x21e4ad) */
};

/* derived names: a triangle of the object below, 0xc0 bytes */
struct Triangle0021e410 {  /* derived name */
    Float4Data corners[3]; /* +0x0 */
    u8 unknown30[0x70];
    int element; /* +0xa0: which of the object's elements it is of (0x21e499) */
    u8 unknowna4[0x4];
    unsigned index; /* +0xa8: its word among its node's attributes (0x21e63c) */
    u8 unknownac[0x14];
};

/* derived names: the object a query reads its triangles from */
class Object0021e410 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknown10[0x18];
    Array01343a80<Element0021e410 *> elements; /* +0x28 */
    u8 unknown40[0x8];
    Array01343a80<Triangle0021e410> triangles; /* +0x48 */
};

/* a result for each triangle of the object that has an area: its corners and plane, its element, its
 * word's index and the mask the records make. The records are only read through (0x21e64c, 0x21e679).
 * The object is handed over as its base (seven callers, 0x20c8cd to 0x133a7d9); that it is of the class
 * above is inferred from what is read of it */
void Object0021e350::FUN_0021e410(const Counted00c14bc0 *object,
                                  const Array01343a80<Record01368c90> *records, const void *)
{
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
