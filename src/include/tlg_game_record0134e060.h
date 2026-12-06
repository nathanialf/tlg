/* src/include/tlg_game_record0134e060.h: the record whose destructor is
 * FUN_0134e060 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0134E060_H
#define TLG_GAME_RECORD0134E060_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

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
 * member at +0x170 of Object016a8dd8, tlg_game_object016a8dd8.h): an array
 * of values with no destructor at +0x38, three counted references and the
 * array of entries above; the words before +0x38 not traced. 0x98 bytes.
 * Its destructor FUN_0134e060 is out of line (leaf_0134e060.cpp). */
struct Record0134e060 /* derived name */
{
    ~Record0134e060();

    u8 unknown0[0x38];
    Array05943280<u32> unknown38; /* +0x38 */
    u8 unknown50[0x10];
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    u8 unknown78[0x8];
    Array05943280<Entry0134e060> entries80; /* +0x80 */
};

#endif
