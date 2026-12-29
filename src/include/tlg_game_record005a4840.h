/* src/include/tlg_game_record005a4840.h: a record of two exchanged references
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD005A4840_H
#define TLG_GAME_RECORD005A4840_H

#include "tlg_game_node.h"

/* derived names: the copy of a record of two exchanged references, written
 * member by member: the references at +0x0 and +0x8 assigned, then the int
 * at +0x18 and the eight bytes at +0x10, in that order (`mov eax, [r14+0x18];
 * mov [r15+0x18], eax; mov rax, [r14+0x10]; mov [r15+0x10], rax` at
 * 0x5a49b6). The record's class is not traced: Record5a00c0 holds two of them
 * (leaf_005a00c0.cpp). */
struct Record005a4840 { /* derived name */

    Record005a4840() : unknown10(0), unknown18(0) {}

    void operator=(const Record005a4840 &other); /* leaf_005a4840.cpp */

    AtomicRef0045c470<Object016b9108> first;  /* +0x0 */
    AtomicRef0045c470<Object016b9108> second; /* +0x8 */
    u64 unknown10;                            /* +0x10 */
    int unknown18;                            /* +0x18 */
};

#endif
