/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_request00912740.h"
#include "tlg_math.h"
#include "tlg_simd.h"

static const int kKind11 = 11; /* derived name */

/* derived names: the request of kind 11, the vtable at 0x16c7540
 * (config/vtables.derived.base.txt, stored by FUN_0033b1d0 and
 * FUN_003eadc0): a point, three ints the search fills (the id of what it
 * found at +0x28) and a box grown from empty, (1e9, 1e9, 1e9, 1) to
 * (-1e9, -1e9, -1e9, 1). Its destructor is empty and in line: nothing is
 * called after the search. */
class Object016c7540 : public Request00912740 /* derived name */
{
  public:
    explicit Object016c7540(const Float4 &point)
        : Request00912740(kKind11), point(point.x, point.y, point.z, point.w), unknown20(0),
          unknown24(0), id(0), low(1.0e9f, 1.0e9f, 1.0e9f, 1.0f),
          high(-1.0e9f, -1.0e9f, -1.0e9f, 1.0f)
    {
    }

    virtual ~Object016c7540() {}

    Float4A point; /* +0x10 */
    int unknown20; /* +0x20 */
    int unknown24; /* +0x24 */
    int id;        /* +0x28 */
    Float4A low;   /* +0x30 */
    Float4A high;  /* +0x40 */
};

/* derived names: what FUN_0033b1d0 is given: a point, the grid's size and
 * whether to build it when the id found is the same (its callers in
 * FUN_0033cb50 store an int at +0x18 too) */
struct Setup0033b1d0 { /* derived name */
    Float4 point;      /* +0x0 */
    int size;          /* +0x10 */
    int force;         /* +0x14 */
};

/* derived names: the object FUN_0033b1d0 reads: its position at +0x50 (the
 * height at +0x54) and the navigation mesh at +0x118 */
struct Owner0033b1d0 { /* derived name */
    u8 unknown0[0x50];
    Float4A position; /* +0x50 */
    u8 unknown60[0xb8];
    Mesh00912740 *mesh; /* +0x118 */
};

/* derived names: a cell of the grid, 64 bytes, made empty */
struct Cell0033b1d0 { /* derived name */

    Cell0033b1d0()
        : unknown0(0), unknown4(false), unknown10(0.0f, 0.0f, 0.0f, 0.0f), unknown20(false),
          unknown30(_mm_setzero_ps())
    {
    }

    int unknown0;      /* +0x0 */
    bool unknown4;     /* +0x4 */
    Float4A unknown10; /* +0x10 */
    bool unknown20;    /* +0x20 */
    Vec4 unknown30;    /* +0x30 */
};

/* derived names: a grid over the box of what the search found about a
 * point: whether it found one, the size of a side and the cells' count, the
 * box, the id and whether it changed, and the cells */
struct Grid0033b1d0 {                  /* derived name */
    int found;                         /* +0x0 */
    int size;                          /* +0x4 */
    unsigned count;                    /* +0x8 */
    Float4A low;                       /* +0x10 */
    Float4A high;                      /* +0x20 */
    int id;                            /* +0x30 */
    int changed;                       /* +0x34 */
    int unknown38;                     /* +0x38 */
    int unknown3c;                     /* +0x3c */
    int unknown40;                     /* +0x40 */
    int unknown44;                     /* +0x44 */
    Array05943280<Cell0033b1d0> cells; /* +0x48 */
    int unknown60;                     /* +0x60 */
    int unknown64;                     /* +0x64 */
    int unknown68;                     /* +0x68 */
};

/* derived names: without a mesh the grid is cleared. Else the search is
 * asked what lies at the point; when the id it found changed, or the
 * caller forces it, the grid takes the found box, recentred in height on
 * the owner's position, and its cells are made again when there is no room
 * for size * size of them. Called three times by FUN_0033cb50. */
// NONMATCHING: 128/129, 539 bytes for 539 (round 1531B, four compiles): the base adds the high
// end's y as `vaddss xmm1, xmm1(high), xmm2(offset)`, the build `xmm2, xmm1` (the low end's add is
// the base's). A fast-math fadd is ordered by Reassociate's ranks (docs/COOKBOOK.md 36945): the
// high y reloaded after the low y's store must outrank the offset, so one more load or call lies
// between the centre's loads and that reload in the base. Written `offset + high` it is unchanged.
// Round 1651E (one compile): the ranks in the block are low.y 1, high.y 2, position.y 3, the sum
// 3, the product 4, the offset 5, the high y's reload 4: ONE more load or call between
// position.y's load and the reload makes 5 against 5. Excluded by bytes: both ends moved by a
// vector (0, offset, 0) lane by lane: the x, z and w lanes are stored back (38/139, 571 bytes).
void FUN_0033b1d0(Grid0033b1d0 *self, Owner0033b1d0 *owner,
                  const Setup0033b1d0 *setup) /* derived name */
{
    Mesh00912740 *mesh = owner->mesh;
    if (!mesh) {
        self->found = 0;
        self->size = 0;
        self->count = 0;
        self->id = 0;
        self->changed = 0;
        self->unknown38 = 0;
        self->unknown3c = 0;
        self->unknown40 = 0;
        self->unknown44 = 0;
        self->unknown68 = 0;
        self->unknown60 = 0;
        return;
    }
    Object016c7540 request(setup->point);
    FUN_00912740(mesh, &request);
    const int id = request.id;
    const int changed = self->id != id;
    self->changed = changed;
    self->id = id;
    if (!changed && !setup->force)
        return;
    const int size = setup->size;
    self->size = size;
    self->low = request.low;
    self->high = request.high;
    const float offset = owner->position.y - (self->low.y + self->high.y) * 0.5f;
    self->low.y += offset;
    self->high.y += offset;
    self->unknown38 = 0;
    self->unknown40 = 0;
    self->unknown44 = 0;
    self->found = id != 0;
    const unsigned count = size * size;
    self->count = count;
    if (count > self->cells.reserved())
        self->cells.resize(count);
}
