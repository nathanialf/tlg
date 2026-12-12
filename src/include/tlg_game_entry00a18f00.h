/* src/include/tlg_game_entry00a18f00.h: the entries of the two tables of
 * 64 buckets FUN_00a18f00 sets a value in (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_ENTRY00A18F00_H
#define TLG_GAME_ENTRY00A18F00_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: an entry of the table of names by name that the two save
 * records hold (PerpetualData's at +0x118, tlg_game_object016ce308.h;
 * GameProgress's at +0xa8, tlg_game_object016ce240.h), 0x18 bytes: the
 * hash, the key, the value (released before the key when the table is
 * emptied) and the next entry. One type: the base sets a value in either
 * table with the one function FUN_00a18f00 (`add r12, 0x118; mov rdi, r12`
 * at 0xa1c54b; `add r12, 0xa8` at 0xa187c4; `lea rax, [r12+0xa8]` at
 * 0x138a1b6 and `lea rax, [r12+0x118]` at 0x138b346 for the two calls
 * each of FUN_01389fd0 and FUN_0138b160). */
struct Entry00a18f00 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    Name value;          /* +0x8 */
    Entry00a18f00 *next; /* +0x10 */
};

/* FUN_00a18f00 (leaf_00a18f00.cpp), called by its four users: the value
 * by reference (`mov r13, rcx` at 0xa18f1a, read at 0xa1905d) */
extern template void NameTable<Entry00a18f00, 64>::setCopy<const Name &>(const Name &name,
                                                                         unsigned hash,
                                                                         const Name &value);

#endif
