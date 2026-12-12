/* src/include/tlg_game_entry00588100.h: the entries FUN_00588100 appends
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ENTRY00588100_H
#define TLG_GAME_ENTRY00588100_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 16-byte entry of an array: a pointer, then a counted
 * reference to an object (the count raised behind the null test and the
 * released mark, `cmp dword [rcx+8], 0xdeadc0de`). FUN_00586470 makes one
 * of a clip's value in the owner's list and the clip. */
struct Entry00588100 {                  /* derived name */
    void *key;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

#endif
