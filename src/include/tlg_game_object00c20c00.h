/* src/include/tlg_game_object00c20c00.h: the holder FUN_00c20c00 appends a
 * counted object to, and the object's class (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C20C00_H
#define TLG_GAME_OBJECT00C20C00_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* an object counted by the references an array holds (the count at +0x8,
 * tlg_game_node.h's Ref00503fb0): its last reference destroys it through
 * slot 2 (`call [rax+0x10]` at 0xc20d65) */
struct Counted00c238c0 : Counted00c14bc0 { /* derived name */
};

/* the holder: its array of references at +0x18 under the array's lock (the
 * member at +0x31e30 of a view, leaf_01336680.cpp and leaf_00a00010.cpp) */
struct Object00c20c00 { /* derived name */
    u8 unknown0[0x18];
    Array01343a80<Ref00503fb0<Counted00c238c0>> array18; /* +0x18 */
};

/* appends a reference to the array (leaf_00c238c0.cpp) */
void FUN_00c238c0(Array05943280<Ref00503fb0<Counted00c238c0>> *array,
                  const Ref00503fb0<Counted00c238c0> &value); /* derived name */

/* appends a reference to the object to the holder's array under its lock
 * (leaf_00c20c00.cpp) */
void FUN_00c20c00(Object00c20c00 *holder, Counted00c238c0 *object); /* derived name */

#endif
