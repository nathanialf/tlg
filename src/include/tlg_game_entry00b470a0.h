/* src/include/tlg_game_entry00b470a0.h: the requests of a locked list of
 * objects to add or remove (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_ENTRY00B470A0_H
#define TLG_GAME_ENTRY00B470A0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 16-byte entry, an int and a counted reference to an
 * object of the root class (copied `mov ecx, [r14]; mov [rax+r15], ecx`,
 * then the reference with its count raised unless released): the int is 1
 * for an object to add and 0 for one to remove (FUN_00b46d00, FUN_00b46ed0:
 * `mov dword [rbp-0x80], 1` / `0` before the reference) */
struct Entry00b470a0 {
    int value;                          /* +0x0 */
    Ref00503fb0<Object016b9108> object; /* +0x8 */
};

/* derived names: what the pointer at +0x48 of the record at +0x58 of the
 * object at 0x57c9390 points to: a locked list of requests at +0x28 (the
 * array, its lock at +0x3c: `lock cmpxchg [r15+0x3c]`, `add r15, 0x28`
 * before the append, 0xb46d31 and 0xb46de5) */
struct Member057c9390_58_48 { /* derived name */
    u8 unknown0[0x28];
    Array01343a80<Entry00b470a0> requests; /* +0x28 */
};

#endif
