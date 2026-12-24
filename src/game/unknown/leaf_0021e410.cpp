/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"
#include "tlg_game_fieldtable.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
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
 * word's index and the mask the records make. The records are only read through (0x21e64c, 0x21e679) */
// NONMATCHING: 265 of 298 instructions aligned, 1,260 bytes for 1,281 (round 2414D). In order: (1) the base
// holds the corners' lanes as floats, the first eight from one 32-byte move, the third's x, y and z single
// and its w an int (0x21e521 to 0x21e53c); here all twelve are ints, moved to the float registers one by
// one, the third corner one 16-byte move. The view of the component is a cast still, and so is the object's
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
        const Vector01063ac0 a(triangle.corners[0]);
        const Vector01063ac0 b(triangle.corners[1]);
        const Vector01063ac0 c(triangle.corners[2]);
        const float ux = b.x - a.x, uy = b.y - a.y, uz = b.z - a.z;
        const float vx = c.x - a.x, vy = c.y - a.y, vz = c.z - a.z;
        const float nx = uy * vz - uz * vy;
        const float ny = uz * vx - ux * vz;
        const float nz = ux * vy - uy * vx;
        const float lengthSquared = nx * nx + ny * ny + nz * nz;
        const float scale =
            lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        const float x = nx * scale;
        const float y = ny * scale;
        const float z = nz * scale;
        if (x == 0.0f && y == 0.0f && z == 0.0f)
            continue;

        Record00220c10 found(a, b, c, Vector01063ac0(x, y, z, -(x * a.x + y * a.y + z * a.z)),
                             element, triangle.index);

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
                if (attributes && record.unknown20.contains(
                                      reinterpret_cast<Fields0057ca430 *>(attributes)
                                          ->held->value(record.attribute, triangle.index))) {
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
