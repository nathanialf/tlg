/* src/include/tlg_game_record0134e060.h: the record whose destructor is
 * FUN_0134e060 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0134E060_H
#define TLG_GAME_RECORD0134E060_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

struct Record00385d30; /* tlg_game_record00385d30.h */

/* derived names: the 0x40-byte element of the array at +0x80 below: an
 * array of vectors with its lock, a position, an int, a name, an int and a
 * float, all but the position cleared (0x3870d1); add() fills it
 * (FUN_00387060) */
struct Entry0134e060 /* derived name */
{
    /* an int and a float, copied as one (0x3873b8) */
    struct Values { /* derived name */
        int unknown0;
        float unknown4;
    };

    Entry0134e060() : unknown30(0), values38() {}

    Entry0134e060(const Entry0134e060 &other)
        : vectors(other.vectors, Array01343a80<Vec4>::Owned()), position20(other.position20),
          unknown30(other.unknown30), name34(other.name34), values38(other.values38)
    {
    }

    Array01343a80<Vec4> vectors; /* +0x0, copied whole (0x387370) */
    Float4A position20;          /* +0x20 */
    int unknown30;               /* +0x30 */
    Name name34;                 /* +0x34 */
    Values values38;             /* +0x38 */
};

/* derived names: a record FUN_0037e960 and FUN_003806f0 destroy (the
 * member at +0x170 of Object016a8dd8, tlg_game_object016a8dd8.h) and
 * FUN_0037e6a0 and FUN_003806f0 build: an int, an array of 16-byte vectors
 * with its lock, three counted references and an int (their stores made
 * one 28-byte clear, two overlapping 16-byte stores at +0x60 and +0x6c,
 * placed after the second array's fields) and the array of entries above
 * with its lock; the words before +0x30 not traced. 0x98 bytes. Its
 * constructor FUN_00385b30 empties the first array with room for 16
 * vectors (leaf_00385b30.cpp); its destructor FUN_0134e060 is out of line
 * (leaf_0134e060.cpp). */
struct Record0134e060 /* derived name */
{
    Record0134e060();
    ~Record0134e060();

    void add(const Record00385d30 &record, int isKept); /* FUN_00387060, derived name */

    u8 unknown0[0x30];                      /* not traced */
    int unknown30;                          /* +0x30 */
    Array01343a80<Float4A> vectors;         /* +0x38 */
    u8 unknown50[0x10];                     /* not traced */
    Ref00503fb0<Object016b9108> held60;     /* +0x60 */
    Ref00503fb0<Object016b9108> held68;     /* +0x68 */
    Ref00503fb0<Object016b9108> held70;     /* +0x70 */
    int unknown78;                          /* +0x78 */
    Array01343a80<Entry0134e060> entries80; /* +0x80 */
};

#endif
