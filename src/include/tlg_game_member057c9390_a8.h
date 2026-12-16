/* src/include/tlg_game_member057c9390_a8.h: the registry of the particle
 * entities at +0xa8 of the object the pointer at 0x57c9390 holds (game
 * region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_MEMBER057C9390_A8_H
#define TLG_GAME_MEMBER057C9390_A8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c79e0.h"

/* derived names: the key of an entry of the registry below, a name's index
 * held without a reference of its own (the entry's removal releases none) */
struct NameIndex0092a190 { /* derived name */
    unsigned index;        /* +0x0 */
};

/* derived names: an entry of the registry's table of 1024 buckets: the
 * hash, the name's index, the list of the nodes of that name (deleted with
 * the entry), the next entry */
struct Entry0092a190 { /* derived name */

    ~Entry0092a190()
    {
        delete nodes;
    }

    u32 hash;                               /* +0x0 */
    NameIndex0092a190 name;                 /* +0x4 */
    Array05943280<Object016c79e0 *> *nodes; /* +0x8 */
    Entry0092a190 *next;                    /* +0x10 */
};

/* derived names: the registry: every particle entity, a reference each,
 * appended by the entity's constructor under the array's lock (0x924838 to
 * 0x9249b5, FUN_00951e70 the append), the nodes by the name at their +0x270
 * in a table at +0x90 (FUN_009481a0 and FUN_009483a0 take the node; the
 * destructor FUN_0092a190 takes it out), and two flags FUN_0092ac70 sets;
 * the rest is not traced */
struct Member057c9390_a8 { /* derived name */
    u8 unknown0[0x10];
    Array01343a80<Ref00503fb0<Object016c79e0>> entities10; /* +0x10, its lock at +0x24 */
    u8 unknown28[0x68];
    NameTable<Entry0092a190, 1024> nodes; /* +0x90 */
    u8 unknown20b0[0x100];
    int unknown21b0; /* +0x21b0 */
    int unknown21b4; /* +0x21b4 */
};

static_assert(__builtin_offsetof(Member057c9390_a8, nodes) == 0x90, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_a8, unknown21b0) == 0x21b0, "the field's offset");

#endif
