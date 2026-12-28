/* src/include/tlg_game_array01368c90.h: two members the classes at
 * 0x16cb738 and 0x16cb788 share, known through their destructors (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ARRAY01368C90_H
#define TLG_GAME_ARRAY01368C90_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_counted00760920.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: one record of the array below, 0x48 bytes: an array of
 * names at +0x8 and an array of plain values at +0x20 (FUN_01368c90 gives
 * the second's block back first, then releases the names). A query's filter
 * (FUN_0021e410): it is for the nodes it names, or for every node when it
 * names none, and what it sets and clears in a triangle's mask goes by
 * whether the triangle's value of the attribute is listed (0x21e697 to
 * 0x21e770) */
struct Record01368c90 /* derived name */
{
    unsigned attribute; /* +0x0: which record of the table D_57ca430 (0x21e6e6) */
    u8 unknown4[0x4];
    Array05943280<Name> names8;   /* +0x8 */
    Array05943280<u32> unknown20; /* +0x20: the values listed */
    u32 setListed;                /* +0x38 */
    u32 setOther;                 /* +0x3c */
    u32 clearedListed;            /* +0x40 */
    u32 clearedOther;             /* +0x44 */
};

/* derived names: an array of those records whose elements are destroyed
 * out of line (FUN_01368c90: first to last, the block and the count read
 * again at each one; six callers), the block given back in line after it
 * (0x136a274: `lea rdi, [r15+0x70]; call 0x1368c90; mov rax, [r15+0x70]`
 * and the release). The block at +0x0, the count at +0x8; the rest as the
 * game's array (tlg_game_array.h), not traced. */
class Array01368c90 /* derived name */
{
  public:
    ~Array01368c90()
    {
        FUN_01368c90();
        releaseBlock(data);
    }

    void FUN_01368c90(); /* derived name: every record destroyed */

  private:
    Record01368c90 *data; /* +0x0 */
    u32 count;            /* +0x8 */
    u32 capacity;         /* +0xc */
    u32 allocator;        /* +0x10 */
};

/* derived names: a record of the filter FUN_0021e920 takes (0x133ad64), 12 bytes (0x21f033). It has no
 * destructor: an array of them ends without a walk (0x133b44a). What it gives to a triangle's mask goes
 * by whether the triangle's object is of one of its kinds (0x21f037 to 0x21f04d) */
struct Record0021e920 { /* derived name */
    u32 kinds;          /* +0x0 */
    u32 met;            /* +0x4 */
    u32 other;          /* +0x8 */
};

/* derived names: a cell of the grid below: the ids of what lies in it, an
 * array of 32-bit values (FUN_00220d00 reads the block at +0x0 and the
 * count at +0x8; the destructor gives the block back, FUN_0021f190) */
struct Cell0021f190 /* derived name */
{
    /* for `size` ids at once, on the grid's heap (0x133b1d4 to 0x133b1f0); no block yet */
    Cell0021f190(unsigned size, const Owner05943280 *heap) : ids(size, heap) {}

    static void *operator new(size_t size)
    {
        return ::operator new(size);
    }

    /* from the grid's heap (0x133b1bb to 0x133b1d1) */
    static void *operator new(size_t size, Owner05943280 *heap)
    {
        return heap->slot4(size, 32, 1);
    }

    Array01343a80<u32> ids; /* +0x0: with the lock at +0x14 (0x133b23a) */
};

/* derived names: the vector of a triangle: four floats, 16 bytes aligned,
 * copied through one register by its own constructor (a `vmovaps` load and
 * store each in FUN_01063ac0, 0x1063b5c to 0x1063b8c, where Float4A's copy
 * by lanes is four of each, 0xa6713c to 0xa6715a) and assigned as plain
 * data, 16 bytes at once (0x105382c to 0x1053862, 0x1053b90 to 0x1053bd3) */
struct alignas(16) Vector01063ac0 { /* derived name */
    float x;
    float y;
    float z;
    float w;

    Vector01063ac0() {}

    /* a face's point, lane by lane (0x1053790 to 0x1053805) */
    explicit Vector01063ac0(const Float4Data &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    Vector01063ac0(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    Vector01063ac0(const Vector01063ac0 &o)
    {
        _mm_store_ps(&x, _mm_load_ps(&o.x));
    }

    /* derived name: the first three lanes made of length one, or zero where they have none. In line
     * at 0x21e5a2 to 0x21e5f0, 0x133a9cc to 0x133aa1a, 0x133b7cc to 0x133b816 and 0x133b8bd to
     * 0x133b8fc; that it is a member which reads its lanes in place is inferred, from the order
     * the squares are added in (y and z first: 0x21e5ae, 0x133a9d8, 0x133b7db, 0x133b8c5) */
    void normalize()
    {
        const float lengthSquared = x * x + y * y + z * z;
        const float scale =
            lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        x *= scale;
        y *= scale;
        z *= scale;
    }

    /* lane `index` of the four, read with a float's alignment: a cut's normal is three 4-byte
     * loads (0x1055006, 0x105502e, 0x1055033), where x and y named as members of this aligned
     * class are joined into one of eight */
    float operator[](int index) const
    {
        return (&x)[index];
    }
};

/* derived names: the last two words of a query's triangle, one value: a new record's are made
 * whole, by one 64-bit store (0x220ce2; docs/COOKBOOK.md 2141), and a found one's set one by one */
struct Mark00220c10 { /* derived name */

    Mark00220c10() {}

    Mark00220c10(int index_, u32 mask_) : index(index_), mask(mask_) {}

    int index; /* +0x0: the triangle's word among its node's attributes (0x21e8d5) */
    u32 mask;  /* +0x4: made from the filter records above (0x21e8d9) */
};

/* derived names: one triangle a query found (FUN_0021e410, FUN_0021e920 and
 * FUN_013398d0 extend an array of them, FUN_00220c10): its corners and its
 * plane as FUN_0021e410 stores them (0x21e87b to 0x21e8ac), the object it
 * belongs to and two values of it; the rest is not traced */
struct Record00220c10 { /* derived name */

    Record00220c10() : unknown40(0), unknown48(0), unknown50{Words01347230(), -1}
    {
        mark = Mark00220c10(-1, 0);
    }

    /* a triangle found, made of its parts, its last two words left to the query: the zeros go to the
     * record ahead of the index's read (0x21e630, 0x21e63c; 0x133aa5a, 0x133aa6e), and the two words
     * are two stores (0x21e8d5, 0x21e8d9; 0x133ad32, 0x133ad36). That it is a constructor is inferred */
    Record00220c10(const Vector01063ac0 &a, const Vector01063ac0 &b, const Vector01063ac0 &c,
                   const Vector01063ac0 &plane_, void *element)
        : unknown40(element), unknown48(0), unknown50{Words01347230(), -1}
    {
        corners[0] = a;
        corners[1] = b;
        corners[2] = c;
        plane = plane_;
    }

    Vector01063ac0 corners[3]; /* +0x0 */
    Vector01063ac0 plane;      /* +0x30 */
    void *unknown40;           /* +0x40: an element of the query's object's +0x28 (0x21e8b2) */
    /* +0x48: an object too, stored and compared whole (0x21f09d, 0x20d183, 0x78707b, 0x133c5e8,
     * 0x133c677); of the two one is set and the other null (0x21f094, 0x133ad24) */
    void *unknown48;
    /* +0x50: a face's words, one value: stored as eight bytes and four (0x21f0b5, 0x21f0a9), and its
     * +0x54 (0x21f0ba), -1 without one (0x21e8cd); handed on by the address of the two (0x20d191) */
    Hit00503860 unknown50;
    Mark00220c10 mark; /* +0x60 */
};

/* derived names: what a line or a turned shape meets among a grid's triangles (FUN_0021f8b0,
 * FUN_0021f350): FLT_MAX as the distance is none (0x133ca7b, 0x133cb79, 0x133cc40) */
struct Hit0021f8b0 { /* derived name */
    float distance;  /* +0x0 */
    int index; /* +0x4: the triangle's word among its node's attributes, -1 for none (0x21f832) */
    u8 unknown8[0x8];
    Float4A point;  /* +0x10 */
    Float4A normal; /* +0x20 */
    int triangle;   /* +0x30: its index among the results */
    u8 unknown34[0xc];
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

/* derived names: the references to the components whose triangles the object
 * below keeps (the pointer goes to a result's +0x40), a component's node null
 * for one without (0x21e4ad). They are of the class FUN_00215f30 takes: a
 * section hands it its own (0x20762e). The assignment is
 * FUN_00208a00 (leaf_00208a00.cpp), out of line: its four callers call it
 * (0x206eea in FUN_00206df0), and it alone holds the array's clear() in line */
class Elements0021e410 : public RefArray0134f620<Counted00760920> /* derived name */
{
  public:
    void operator=(const Elements0021e410 &other);
};

/* derived names: the object a query reads its triangles from: the boxes
 * asked for (FUN_00206df0 appends one, 0x206ed0), the components the
 * triangles are of (their references copied at 0x206eea) and the triangles.
 * The view's holder takes it with a box in it (0x206f2d) */
class Object0021e410 : public Counted00c23980 /* derived name */
{
  public:
    /* +0x10: FUN_013398d0 takes the triangles when there is one (0x133a7ac) */
    Array01343a80<Box013398d0> boxes;
    Elements0021e410 elements;                 /* +0x28 */
    void *unknown40;                           /* +0x40: cleared by FUN_01343a80 */
    Array01343a80<Triangle0021e410> triangles; /* +0x48 */
};

/* derived name: the three arrays emptied under their locks (leaf_01343a80.cpp) */
void FUN_01343a80(Object0021e410 *self);

/* derived names: a member whose destructor is out of line (0x21e350, its
 * row named for it, D15; six callers; leaf_0021e350.cpp): it empties
 * itself (FUN_0021f190), then empties its array at +0x8 and gives the block
 * back (clear(), then the array's destructor). 0x60 bytes are its room in
 * both classes. */
class Object0021e350 /* derived name */
{
  public:
    /* in line at 0x1053a75 to 0x1053b2b and 0xf48a60 to 0xf48aba: no results, no
     * cells, an empty box; then no heap (stored behind the box: 0x1053ae6, 0xf48a87) and the
     * results' heap asked for again */
    Object0021e350() : cells(0), low(1e9f, 1e9f, 1e9f, 1.0f), high(-1e9f, -1e9f, -1e9f, 1.0f)
    {
        heap0 = 0;
        results.useThreadHeap();
        size[0] = 0;
        size[1] = 0;
        size[2] = 0;
    }

    ~Object0021e350();

    /* the object's triangles gathered into the results, each with a mask
     * from the records that name its object and its value (0x21e690 to
     * 0x21e861); the last argument, 0 at 0x1053b47 and a pointer at 0x20c8c2, is not
     * read (its register is written over at 0x21e42c) */
    void FUN_0021e410(const Counted00c14bc0 *object, const Array01343a80<Record01368c90> *records,
                      const void *unknown); /* derived name */

    /* the same from what a body draws (0x133a7f0 to 0x133ad43, its one site) */
    void addDrawn(const Object016c70d0 *source, const Array01343a80<Record01368c90> *records,
                  const void *unknown); /* derived name */

    /* the triangles of the bodies near the box. Its three callers (0x20c907, 0x747d59, 0x133ad9a)
     * hand over the same six; the last is not read (r9 is written over at 0x21efe9) */
    void FUN_0021e920(const Array01343a80<Object01343880 *> *bodies, int mask,
                      const Array01343a80<Record0021e920> *records, const Box013398d0 *box,
                      const void *unknown); /* derived name */

    /* derived name: the heap the cells and the results come from. In line at 0x207818 to 0x207850
     * and 0x20830a to 0x208347 */
    void setHeap(Owner05943280 *heap)
    {
        heap0 = heap;
        results.setHeap(heap);
    }

    /* derived name: the grid emptied, then the results and their block (0x133a656 to 0x133a6eb) */
    void clear()
    {
        FUN_0021f190();
        results.clearOwned();
    }

    /* derived name: the grid laid over a box in cells of 0.2, each result put in every cell its own box
     * overlaps, a thousandth more on each side (0x133ada2 to 0x133b3ca). That it is a member is
     * inferred */
    void makeCells(const Box013398d0 &box);

    /* derived name: the grid's cells drawn, for a debug build. In line at 0x133b3ca to 0x133b448 and at
     * 0x20c90c to 0x20c988: nothing without what it is shown with (+0xf0 and +0xa0 of the two callers)
     * or without cells (+0x20), then the sizes z, y and x (+0x58, +0x54, +0x50) and a number that runs
     * over all three and that nothing reads (0x133b426, 0x20c966). INFERRED: the draw that took the
     * number, the point draw of a series (leaf_0069af80.cpp), the point it was handed, and the cell's
     * own test: the table is asked for ahead of the loops (0x133b3d4, 0x20c917) and the number is a
     * cell's place in it, but no byte of the loops reads it */
    void drawCells(const void *shown) const
    {
        if (!shown || !cells)
            return;
        unsigned number = 0;
        for (unsigned z = 0; z < size[2]; ++z) {
            for (unsigned y = 0; y < size[1]; ++y) {
                for (unsigned x = 0; x < size[0]; ++x) {
                    if (cells[number]) {
                        debugDrawPoint(
                            Float4A(low.x + x * 0.2f, low.y + y * 0.2f, low.z + z * 0.2f, 1.0f),
                            number);
                    }
                    ++number;
                }
            }
        }
    }

    /* the first triangle on the way from one point to another, met from the side its plane faces
     * (0x21fa39); three callers: 0x7d8138, 0x133ca38, 0x133cb62 */
    void FUN_0021f8b0(Hit0021f8b0 *hit, const Float4A *from, const Float4A *to,
                      int mask) const; /* derived name */

    /* the triangle nearest to a place (three callers: 0x747e18, 0x747ea3, 0x133cc2f), no farther
     * than the first float (0x21f67b); the other two are angles in degrees, seen from the rotation:
     * from its upward axis and, in the level plane, from its forward one (0x21f6d7, 0x21f6f1).
     * `shown` is a counted object's address at 0x747e15 (loaded from +0xadd0 of the caller's own
     * where two of its flags are set, 0x747dc2 to 0x747dce) and null at 0x747ea0 and 0x133cc0e. The
     * body does not read it; INFERRED: it went to a debug draw, for the callers still set it. The
     * floats stand ahead of the mask: the entry stores the last parameter first, the mask ahead of
     * the three floats and these ahead of the pointers (0x21f36b to 0x21f398) */
    void FUN_0021f350(Hit0021f8b0 *hit, const Float4A *rotation, const Float4A *position,
                      float farthest, float fromUp, float fromForward, int mask,
                      const void *shown) const; /* derived name */

    const Array01343a80<Record00220c10> &found() const /* derived name */
    {
        return results;
    }

    /* derived name: the grid emptied (leaf_0021f190.cpp): each cell
     * destroyed and its block given back, then the grid's; with a heap at
     * +0x0 both go to the heap that owns them, else the cells are deleted
     * and the grid released */
    void FUN_0021f190();

  private:
    Owner05943280 *heap0; /* +0x0: the cells' heap, when they come from one (0x133b1bb) */
    HeapArray0029ce80<Record00220c10> results; /* +0x8 (FUN_00220c10 on it, 0x21e445) */
    Cell0021f190 **cells;                      /* +0x20: size[0] * size[1] * size[2] of them */
    u8 unknown28[0x8];
    Float4A low;  /* +0x30 (derived name) */
    Float4A high; /* +0x40 (derived name) */
    u32 size[3];  /* +0x50: the cells along x, y and z */
    u8 unknown5c[0x4];
};

/* derived name: a block from a heap, or from the calling thread's for null; null for a size of 0,
 * asked behind the heap (0x133ae5d to 0x133aee2) */
static inline void *allocateOn(Owner05943280 *heap, unsigned size, unsigned alignment)
{
    if (heap)
        return size ? heap->slot4(size, alignment, 1) : 0;
    return allocateBlock(size, alignment);
}

/* the cell of a coordinate along one axis of `size` cells of 0.2, held to
 * the grid (the index compared with the last before its sign): FUN_00220d00 and makeCells()
 * (0x133b03d to 0x133b055) */
static inline int cellOf(float coordinate, u32 size) /* derived name */
{
    const int index = int(coordinate * 5.0f);
    const int last = int(size) - 1;
    return index < 0 ? 0 : (index <= last ? index : last);
}

inline void Object0021e350::makeCells(const Box013398d0 &box)
{
    if (results.size() == 0)
        return;
    low = box.low;
    high = box.high;
    /* a vector's difference, then its product, then the three counts: the three loads stand together,
     * then the three subtractions, the three products, the three conversions (0x133ade3 to 0x133ae35).
     * cells of 0.2 */
    const Float4A extent(high.x - low.x, high.y - low.y, high.z - low.z, 0.0f);
    const Float4A along(extent.x * 5.0f, extent.y * 5.0f, extent.z * 5.0f, 0.0f);
    size[0] = u32(along.x) + 1;
    size[1] = u32(along.y) + 1;
    size[2] = u32(along.z) + 1;
    const unsigned bytes = size[0] * size[1] * size[2] * unsigned(sizeof(Cell0021f190 *));
    cells = static_cast<Cell0021f190 **>(allocateOn(heap0, bytes, 32));
    memset(cells, 0, sizeof(Cell0021f190 *) * size[0] * size[1] * size[2]);

    /* read once, ahead of the walk (0x133af2b, 0x133af32) */
    Owner05943280 *const heap = heap0;
    Cell0021f190 **const table = cells;
    for (u32 i = 0; i < results.size(); ++i) {
        const Record00220c10 &record = results.at(i);
        Box013398d0 bounds;
        for (int k = 0; k < 3; ++k)
            bounds.extend(record.corners[k].x, record.corners[k].y, record.corners[k].z);
        const unsigned fromX = cellOf(bounds.low.x - 0.001f - low.x, size[0]);
        const unsigned fromY = cellOf(bounds.low.y - 0.001f - low.y, size[1]);
        const unsigned fromZ = cellOf(bounds.low.z - 0.001f - low.z, size[2]);
        const unsigned toX = cellOf(bounds.high.x + 0.001f - low.x, size[0]);
        const unsigned toY = cellOf(bounds.high.y + 0.001f - low.y, size[1]);
        const unsigned toZ = cellOf(bounds.high.z + 0.001f - low.z, size[2]);
        for (unsigned z = fromZ; z <= toZ; ++z) {
            for (unsigned y = fromY; y <= toY; ++y) {
                for (unsigned x = fromX; x <= toX; ++x) {
                    Cell0021f190 *&cell = table[(size[1] * z + y) * size[0] + x];
                    if (!cell) {
                        Cell0021f190 *const made = heap ? new (heap)
                                                              Cell0021f190(results.size(), heap)
                                                        : new Cell0021f190(results.size(), 0);
                        /* once, behind both ways of making the cell (0x133b1f3 to 0x133b237), and
                         * ahead of the grid's entry (0x133b2a3, then 0x133b2b1) */
                        made->ids.makeBlock();
                        cell = made;
                    }
                    cell->ids.pushOwned(i);
                }
            }
        }
    }
}

/* derived name: the ids of the cells a box overlaps (its corners measured
 * from the grid's origin, cells of 0.2), each id added once
 * (leaf_00220d00.cpp; FUN_0021f8b0 and FUN_0021ffe0 pass the grid's size
 * and cells) */
void FUN_00220d00(Array05943280<u32> *ids, const u32 size[3], Cell0021f190 **cells, float x0,
                  float y0, float z0, float x1, float y1, float z1);

#endif
