/* src/include/tlg_game_object00c20c00.h: what a frame draws: the three
 * locked arrays of counted objects other threads append to (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C20C00_H
#define TLG_GAME_OBJECT00C20C00_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* the objects of the three arrays, each counted by the references the array
 * holds (the count at +0x8, tlg_game_node.h's Ref00503fb0): the last
 * reference destroys an object through slot 2 (`call [rax+0x10]` at
 * 0xc20ba5, 0xc20d65 and 0xc20f25). Object013544e0 is one of the first
 * (0x13cdde6), Object016c70d0 one of the second */
struct Counted00c23800 : Counted00c14bc0 { /* derived name */
};

struct Counted00c238c0 : Counted00c14bc0 { /* derived name */
};

struct Counted00c23980 : Counted00c14bc0 { /* derived name */
};

/* the member at +0x31e30 of a frame (tlg_game_object00d25a10.h): its three
 * members below are handed its address (`add r12, 0x31e30`, then `mov rdi,
 * r12` before both calls, 0xd4148e, 0xd414b3 and 0xd414e3; `mov edi,
 * 0x31e30; add rdi, [rax]` before the third, 0x206f1e) and lock it at
 * +0x14, +0x2c and +0x44 */
struct Object00c20c00 {                                  /* derived name */
    Array01343a80<Ref00503fb0<Counted00c23800>> array0;  /* +0x0 */
    Array01343a80<Ref00503fb0<Counted00c238c0>> array18; /* +0x18 */
    Array01343a80<Ref00503fb0<Counted00c23980>> array30; /* +0x30 */
};

/* each appends a reference to the object to one of the holder's arrays under
 * the array's lock (leaf_00c20a30.cpp, leaf_00c20c00.cpp, leaf_00c20dc0.cpp) */
void FUN_00c20a30(Object00c20c00 *holder, Counted00c23800 *object); /* derived name */
void FUN_00c20c00(Object00c20c00 *holder, Counted00c238c0 *object); /* derived name */
void FUN_00c20dc0(Object00c20c00 *holder, Counted00c23980 *object); /* derived name */

#endif
