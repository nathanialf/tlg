/* src/include/tlg_game_element01063ac0.h: the triangle FUN_010532f0 gathers
 * from a record and from a query (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_ELEMENT01063AC0_H
#define TLG_GAME_ELEMENT01063AC0_H

#include "tlg_game_array01368c90.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the 0x60-byte element FUN_01063ac0 appends (two sites of
 * FUN_010532f0, 0x10539e7 and 0x1053bf2): three corners, their plane and
 * what the triangle came from. Its implicit copy constructor copies the four
 * vectors one by one and the last three members as one 0x14-byte block. */
struct Element01063ac0 { /* derived name */

    /* a record's face fills one member after the other (0x105382c to 0x10539db) */
    Element01063ac0() {}

    /* made of its parts, in the query's loop alone (0x1053b90 to 0x1053beb): what it came from is
     * handed by value, both words read ahead of the first vector's store (0x1053b95, 0x1053b99);
     * the vectors are assigned whole, each to an address of its own (0x1053b9c, 0x1053bbc) */
    Element01063ac0(const Vector01063ac0 &a, const Vector01063ac0 &b, const Vector01063ac0 &c,
                    const Vector01063ac0 &plane_, Object016b9108 *object_, void *unknown48_,
                    int unknown50_)
    {
        corners[0] = a;
        corners[1] = b;
        corners[2] = c;
        plane = plane_;
        object = object_;
        unknown48 = unknown48_;
        unknown50 = unknown50_;
    }

    Vector01063ac0 corners[3];
    Vector01063ac0 plane;   /* +0x30: the unit normal, the distance in w */
    Object016b9108 *object; /* +0x40: an entry's (0x10539c8); 0 from the query (0x1053bd7) */
    void *unknown48;        /* +0x48: the query result's +0x40 (0x1053b95, 0x1053be3) */
    int unknown50;          /* +0x50: the query result's +0x60 (0x1053b99, 0x1053beb) */
};

/* derived names: where a plane cuts a triangle: the two points, the triangle's
 * normal and its place in the list (64 bytes, 0x1055254 to 0x10552a7) */
struct Cut010532f0 { /* derived name */

    Cut010532f0(const Vector01063ac0 &from_, const Vector01063ac0 &to_, const Vector01063ac0 &plane,
                int triangle_)
        : from(from_.x, from_.y, from_.z, from_.w), to(to_.x, to_.y, to_.z, to_.w),
          normal(plane[0], plane[1], plane[2], 0.0f), triangle(triangle_)
    {
    }

    Float4A from;
    Float4A to;
    Float4A normal; /* +0x20 */
    int triangle;   /* +0x30 */
};

/* derived name: where the line between two points crosses the plane through
 * (px, py, pz) across (nx, ny, nz); 0 when both lie on one side (leaf_01063fa0.cpp) */
int FUN_01063fa0(Vector01063ac0 *hit, const Vector01063ac0 &to, float px, float py, float pz,
                 float nx, float ny, float nz, float x, float y, float z);

/* a copy of a triangle appended to the array (leaf_01063ac0.cpp) */
void FUN_01063ac0(Array05943280<Element01063ac0> *array,
                  const Element01063ac0 &triangle); /* derived name */

#endif
