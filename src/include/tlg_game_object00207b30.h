/* src/include/tlg_game_object00207b30.h: the object FUN_00207b30 enters and the list they are
 * entered in (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00207B30_H
#define TLG_GAME_OBJECT00207B30_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a counted object (its +0x10 a pointer, 0x207608) with three
 * locked arrays from +0x100, their capacities at +0x10c, +0x124 and +0x13c;
 * their elements and the rest are not traced */
struct Object00207b30 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0xf4];
    HeapArray0029ce80<void *> array100; /* +0x100 */
    HeapArray0029ce80<void *> array118; /* +0x118 */
    HeapArray0029ce80<void *> array130; /* +0x130 */
};

/* derived name: the objects entered (the block at 0x57c9f88, the count and the capacity at
 * 0x57c9f90, the lock at 0x57c9f9c). The object is leaf_00208ba0.cpp's: that file's initialiser
 * makes it (FUN_00208600, 0x208865), the third of its four arrays; FUN_00207b30 enters into it */
extern Array01343a80<Ref00503fb0<Object00207b30>> D_57c9f88;

#endif
