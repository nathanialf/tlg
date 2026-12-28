/* src/include/tlg_game_result013685a0.h: the result of one hit of a query
 * (game region; docs/TARGETS.md): FUN_013685a0 and FUN_013da830 make one, and
 * an Object00214e10 keeps three. Every name here is derived. */
#ifndef TLG_GAME_RESULT013685A0_H
#define TLG_GAME_RESULT013685A0_H

#include "tlg_game_object01343880.h"
#include "tlg_game_record00503860.h"
#include "tlg_math.h"

struct Hits013685a0; /* leaf_013685a0.cpp */

/* derived names: a triangle's word and a weight of a result, copied as one: FUN_007204d0 reads a
 * result's back as a quad and takes the upper half of it into a float's register (0x722b78 to
 * 0x722b89), and FUN_0021d210 makes the weight as a float (0x21d33b) */
struct Pair013685a0 { /* derived name */

    Pair013685a0() : unknown0(-1), unknown4(0.0f) {}

    /* derived name: an empty result's, handed back by value: one 64-bit word, stored as one
     * (0x13685bb, 0x13da897, 0x7aa9fa). That a function hands it back is INFERRED from that */
    static Pair013685a0 none()
    {
        return Pair013685a0();
    }

    int unknown0;   /* +0x0: the hit's int at +0x70 */
    float unknown4; /* +0x4: the hit's weight at +0x60 */
};

/* derived names: a vector of the record below, assigned whole by itself: the
 * record's copy is its first 0x28 bytes as one, each vector as one 16-byte
 * move, then the last twelve bytes as one (0x7aaf85 to 0x7aafed, 0x215721 to
 * 0x215777): the runs a defaulted assignment makes round members with their
 * own */
struct Vector013685a0 : Float4A { /* derived name */

    Vector013685a0() {}

    /* copied as the four floats it is, a float's alignment on the side it is read from
     * (`vmovups` at the aligned +0x310, 0x77a1dc) */
    Vector013685a0(const Vector013685a0 &other) : Float4A(other.unaligned()) {}

    Vector013685a0 &operator=(const Float4A &other)
    {
        Float4A::operator=(other);
        return *this;
    }

    Vector013685a0 &operator=(const Vector013685a0 &other)
    {
        Float4A::operator=(other);
        return *this;
    }
};

/* derived names: what FUN_013685a0 builds from a hit and FUN_013da830 from
 * its caller's description, 0x70 bytes: whether there is one, the object's
 * kind, the object and its node when it is a component, then the point, two vectors
 * and three values */
struct Result013685a0 { /* derived name */
    /* FUN_013685a0: the hit at `index` of the set, an empty result when
     * there are no hits; the object's kind and node only when it is of one
     * of the three classes */
    Result013685a0(const Hits013685a0 &hits, int index);

    /* empty, its values set one after the other: the pair is two dwords in
     * each of the three an Object00214e10 makes (0x21497e, 0x2149be,
     * 0x2149fe) */
    Result013685a0()
    {
        reset();
    }

    /* made empty again: the first 0x24 bytes cleared (one 32-byte store and
     * one of 4), -1 at +0x24, the pair an empty one's copy (one quad,
     * 0x13685bb, 0x13da897, 0x7aa9fa), the float zero */
    void clear() /* derived name */
    {
        found = 0;
        kind = 0;
        object = 0;
        node = 0;
        range18.words.kinds = 0;
        range18.words.unknown4 = 0;
        range18.words.surface = Surface00502600();
        range18.index = -1;
        pair60 = Pair013685a0::none();
        unknown68 = 0.0f;
    }

    /* put back where it stands, its values set one after the other: the pair
     * is two dwords whatever comes next (the next record at 0x214ff3, a
     * compare at 0x73b63a, a call at 0x7335ff, the end at 0x1362b37), where
     * clear()'s copy of an empty one is a quad */
    void reset() /* derived name */
    {
        found = 0;
        kind = 0;
        object = 0;
        node = 0;
        range18.words.kinds = 0;
        range18.words.unknown4 = 0;
        range18.words.surface = Surface00502600();
        range18.index = -1;
        pair60.unknown0 = -1;
        pair60.unknown4 = 0.0f;
        unknown68 = 0.0f;
    }

    /* derived name: the up a turn toward it is made with, read whole */
    Float4A up() const
    {
        Float4A axis;
        _mm_store_ps(&axis.x, unknown40.vector());
        return axis;
    }

    /* the kind and the node from the object's class (leaf_013685a0.cpp, the
     * unit of the constructor above: FUN_013da830 tests the object again
     * where its two arms meet, 0x13da942, so its own unit did not see this
     * body and only the link puts it in line; the executable keeps no copy) */
    void setKind(); /* derived name */

    int found; /* +0x0 */
    int kind;  /* +0x4: 1 a RigidBodyExt, 2 a RenderExt, 3 of D_5945e10's type */
    /* +0x8: of the root class: a component's pointer is converted where it is
     * stored (FUN_013da830's test at 0x13da942 does not know its two values
     * from the tests of the components, 0x13da8a7 and 0x13da8f7) */
    Object016b9108 *object;
    Object016b85e0 *node; /* +0x10 */
    /* +0x18: what the query's hit comes with; its surface is cleared as one dword (0x72255e) */
    Hit00503860 range18;
    Vector013685a0 point;     /* +0x30 */
    Vector013685a0 unknown40; /* +0x40: the up a turn is made with (queryFrame) */
    Vector013685a0 unknown50; /* +0x50: the direction it is turned toward */
    Pair013685a0 pair60;      /* +0x60 */
    float unknown68;          /* +0x68: FUN_007204d0 reads a float (0x722b6c) */
};

#endif
