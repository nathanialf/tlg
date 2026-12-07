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

/* derived names: the 0x40-byte element of the array at +0x80 below: an
 * array of values with no destructor and a name at +0x34; the rest not
 * traced */
struct Entry0134e060 /* derived name */
{
    Array05943280<u32> unknown0; /* +0x0 */
    u8 unknown18[0x1c];
    Name name34; /* +0x34 */
    u8 unknown38[0x8];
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
