/* src/include/tlg_game_object016a7790.h: the task of the job for one record of a mesh section's
 * contacts (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7790_H
#define TLG_GAME_OBJECT016A7790_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_creation.h"
#include "tlg_game_job00d680b0.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what the jobs below fill for the section, 0x1c bytes, all zero from its
 * constructor (0x133d0ff, 0x133d105); its members are not traced */
struct Record013398d0 { /* derived name */

    Record013398d0()
        : unknown0(0), unknown4(0), unknown8(0), unknownc(0.0f), unknown10(0.0f), unknown14(0),
          unknown18(0)
    {
    }

    int unknown0;
    int unknown4;
    int unknown8;
    /* +0xc, +0x10: two floats (0xa6f15d, 0xa6f163): how long its records are together, and the
     * same, or the contact's length where the last one is drawn out to it */
    float unknownc;
    float unknown10;
    int unknown14;
    int unknown18;
};

/* derived names: what the task's +0x68 points at, null for none. FUN_00208ba0 reads six 8-byte
 * words of it (0x208c5b to 0x208c76) where its index at +0x5c is negative or the task's own
 * (0x208c28 to 0x208c59). What the words are is not traced: the third and the sixth go to
 * FUN_00a67170 as they are (0x208e69, 0x208e76). Inferred: whether main holds this record under
 * another name (the section's member at +0x110 is handed over, 0x133d1a6) is not read */
struct Extra016a7790 { /* derived name */ /* field names derived */
    const void *unknown0;                 /* +0x0 */
    const void *unknown8;                 /* +0x8 */
    const void *unknown10;                /* +0x10 */
    const void *unknown18;                /* +0x18 */
    const void *unknown20;                /* +0x20 */
    u8 pad28[0x20];
    const void *unknown48; /* +0x48 */
    /* +0x50, +0x54, +0x58, +0x60 and +0x64: five words of 4 bytes each that FUN_00208ba0 reads
     * where the task's +0x68 is not null (0x209a2a to 0x209ab9; -1, -1, -1, -1 and 0 stand in for
     * them where it is). Inferred: that they are signed (the -1) and that the record ends behind
     * +0x64; it is only pointed at */
    int unknown50;
    int unknown54;
    int unknown58;
    int unknown5c; /* +0x5c: the record of the section it is for, negative for every one */
    int unknown60;
    int unknown64;
};

/* derived names: the task of the job for one record of a section's contacts (vtable 0x16a7790,
 * whose destructors stand in leaf_0020d890.cpp; its fields from 0x133d1f0 to 0x133d26c).
 * FUN_00208ba0 reads the records at +0x18, the index at +0x20, the triangles at +0x30, the
 * contact at +0x38 and the pointer at +0x68 (0x208bf3, 0x208c2f, 0x208c7a) */
class Object016a7790 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a7790(Array01343a80<Record01344560> *unknown10_,
                   Array01343a80<Record013398d0> *results_, u32 index_, Lock059458a4 *unknown28_,
                   const Array01343a80<Record00220c10> *triangles_, Record0020c3c0 *contact_,
                   int groundMask_, float unknown44_, int unknown48_, const Float4A &direction_,
                   int triangle_, const Extra016a7790 *unknown68_)
        : unknown10(unknown10_), results(results_), index(index_), unknown28(unknown28_),
          triangles(triangles_), contact(contact_), groundMask(groundMask_), unknown44(unknown44_),
          unknown48(unknown48_), direction(direction_), triangle(triangle_), unknown68(unknown68_)
    {
    }

    /* +0x10: the records of every job of the section: each job adds its own (0x20c1ac, 0x20c1d3) */
    Array01343a80<Record01344560> *unknown10;
    Array01343a80<Record013398d0> *results; /* +0x18 */
    u32 index;                              /* +0x20 */
    /* +0x28: held while a job puts its records and results in the section's (0x20c0b5, 0x20c261) */
    Lock059458a4 *unknown28;
    const Array01343a80<Record00220c10> *triangles; /* +0x30 */
    Record0020c3c0 *contact;                        /* +0x38 */
    int groundMask;                                 /* +0x40 */
    float unknown44;   /* +0x44: a float (loaded by `vmovss` at 0x209a18, compared at 0x20a091) */
    int unknown48;     /* +0x48 */
    Float4A direction; /* +0x50 */
    int triangle;      /* +0x60 */
    const Extra016a7790 *unknown68; /* +0x68 */
};

#endif
