/* src/include/tlg_game_object0098dc40.h: a query for the faces in a box
 * (game region; docs/TARGETS.md). Every name here is derived: no registration,
 * string or vtable names the class. */
#ifndef TLG_GAME_OBJECT0098DC40_H
#define TLG_GAME_OBJECT0098DC40_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: a face the query found, 0x60 bytes (0x10d4887): three
 * corners, a fourth for a quad (+0x40 not zero, 0x1382553), and a counted
 * reference its destructor lets go (0x11ed92e) */
struct Face0098dc40 { /* derived name */
    Float4A corner0;  /* +0x0 */
    Float4A corner1;  /* +0x10 */
    Float4A corner2;  /* +0x20 */
    Float4A corner3;  /* +0x30 */
    int quad;         /* +0x40 */
    u8 unknown44[0x14];
    Ref00503fb0<Object016b9108> held; /* +0x58 */
};

/* derived names: a face's box, its lowest and highest corners */
struct Box0098dc40 { /* derived name */
    Float4A low;     /* +0x0 */
    Float4A high;    /* +0x10 */
};

/* derived names: the query: the faces found, the references kept with them,
 * the box asked for by its center and half extents (FUN_0098de00 takes the
 * extents' magnitudes from and adds them to the center, 0x98de4c to
 * 0x98dec1), and one box per face, made on demand (FUN_01382430) */
struct Object0098dc40 { /* derived name */

    /* the center is read and stored before the half extents are read
     * (0x10d47a1 to 0x10d47b4) */
    void setBox(const Vec4 &center_, const Vec4 &halfExtents_) /* derived name */
    {
        center = center_;
        halfExtents = halfExtents_;
        hasBox = 1;
    }

    u8 unknown0[0x8];
    Array05943280<Face0098dc40> faces;                     /* +0x8 */
    Array05943280<Ref00503fb0<Object016b9108>> references; /* +0x20 */
    int hasBox;                                            /* +0x38 */
    int boxed;                                             /* +0x3c */
    Vec4 center;                                           /* +0x40 */
    Vec4 halfExtents;                                      /* +0x50 */
    Array05943280<Box0098dc40> boxes;                      /* +0x60 */
};

void FUN_0098dc40(Object0098dc40 *object, void *unknown1); /* derived name */
void FUN_0098de00(Object0098dc40 *object, void *unknown1); /* derived name; not traced */
void FUN_0098e470(Object0098dc40 *object, int unknown1);   /* derived name; not traced */
void FUN_01382430(Object0098dc40 *object);                 /* derived name */

#endif
