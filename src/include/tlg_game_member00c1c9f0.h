/* src/include/tlg_game_member00c1c9f0.h: the registry of 128 buckets
 * FUN_00c1c9f0 walks and the counted members its arrays hold, with the
 * link of FUN_00c1a320 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_MEMBER00C1C9F0_H
#define TLG_GAME_MEMBER00C1C9F0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"

struct Registry00c1c9f0;

/* derived names: an object a registry's arrays hold by counted reference,
 * which keeps the registry at +0x10 (FUN_00c1a320 and FUN_00c1a850 pass it
 * with the pointer they read there, `mov rdi, [rsi+0x10]` at 0xc1a46b); its
 * other fields are not traced */
struct Member00c1c9f0 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x4];
    Registry00c1c9f0 *registry; /* +0x10 */
};

/* derived names: an entry of the registry's buckets: the hash and the name
 * of NameTable's entries (tlg_game_nametable.h), the array of the members
 * filed under the name at +0x10 (held by pointer) and the next at +0x18 */
struct Entry00c1c9f0 { /* derived name */
    u32 hash;
    Name name;
    u8 unknown8[0x8];
    Array05943280<Ref00503fb0<Member00c1c9f0>> *members; /* +0x10 */
    Entry00c1c9f0 *next;                                 /* +0x18 */
};

/* derived names: 128 buckets from +0x8 (`mov r13, [rax+rcx*8+8]`, the
 * index up to 0x80 at 0xc1cbd7); what is at +0x0 is not traced */
struct Registry00c1c9f0 { /* derived name */
    u8 unknown0[0x8];
    Entry00c1c9f0 *buckets[0x80]; /* +0x8 */
};

void FUN_00c1c9f0(Registry00c1c9f0 *self, Member00c1c9f0 *member); /* derived name */

/* derived names: a link of a counted owner to the members it filed under a
 * name of the table at 0x5937ec8 (tlg_game_entry013a2360.h), 0x20 bytes:
 * the owner at +0x0 (compared with FUN_00c1a320's argument) and the members
 * at +0x8 as the array of counted references 0x134f620 tears down (`lea
 * rdi, [r13+8]; call 0x134f620` before the link's delete at 0xc1a564) */
struct Link00c1a320 {             /* derived name */
    const Counted00c14bc0 *owner; /* +0x0 */
    Object0134f620 members;       /* +0x8 */
};

#endif
