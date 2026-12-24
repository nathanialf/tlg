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
struct Triangle0021e410 {      /* derived name */
    Vector01063ac0 corners[3]; /* +0x0 */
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

/* derived name: the value of a table's field in a word (the shift and the width each read from the
 * table, 0x21e727 and 0x21e72e) */
static inline u32 fieldValue(u32 word, const BitField0057ca430 &field)
{
    return (word >> field.shift) & ((1u << field.width) - 1);
}

/* a result for each triangle of the object that has an area: its corners and plane, its element, its
 * word's index and the mask the records make. The records are only read through (0x21e64c, 0x21e679) */
// NONMATCHING: 253 of 298 instructions aligned, 1,355 bytes for 1,281 (round 2412D). In order: (1) the base
// holds the corners as floats, the first eight in one 32-byte move, the third's w as an int (0x21e521 to
// 0x21e53c), here they are copied through the frame; (2) first + i is a counter of its own there (0x21e8e0);
// (3) the attribute is read ahead of the word (0x21e6e6). The view of the component is a cast still;
// (4) the mark is stored as one 64-bit word, there as two of 32 bits (0x21e8d5, 0x21e8d9)
void Object0021e350::FUN_0021e410(const Counted00c14bc0 *object,
                                  const Array01343a80<Record01368c90> *records, const void *)
{
    const Object0021e410 *source = static_cast<const Object0021e410 *>(object);
    if (source->triangles.size() == 0)
        return;
    const unsigned first = results.size();
    results.addDefault(source->triangles.size());
    for (unsigned i = 0; i < source->triangles.size(); ++i) {
        const Triangle0021e410 &triangle = source->triangles.at(i);
        Element0021e410 *element = source->elements.at(triangle.element);
        Object016b85e0 *node = element->node;
        Object01343880 *attributes = node ? node->component(D_57ca3d0) : 0;

        /* its plane; a triangle without area is left out */
        const Vector01063ac0 &a = triangle.corners[0];
        const Vector01063ac0 &b = triangle.corners[1];
        const Vector01063ac0 &c = triangle.corners[2];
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

        Record00220c10 found;
        found.corners[0] = a;
        found.corners[1] = b;
        found.corners[2] = c;
        found.plane = Vector01063ac0(x, y, z, -(x * a.x + y * a.y + z * a.z));
        found.unknown40 = element;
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
                    record.unknown20.contains(fieldValue(
                        reinterpret_cast<Fields0057ca430 *>(attributes)->held->word(triangle.index),
                        D_57ca430[record.attribute].field))) {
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
        results.at(first + i) = found;
    }
}
