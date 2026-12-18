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
#include "tlg_game_object016ba190.h"
#include "tlg_game_object016c79e0.h"
#include "tlg_game_object016ccdf0.h"
#include "tlg_game_ring016b0f48.h"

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
    u8 unknown28[0x18];
    /* +0x40, its lock at +0x54: the renderables of the class whose vtable
     * is at 0x16c7b78, a reference each, appended by its slot 7
     * (FUN_00958920, through FUN_009526a0) and taken out by its slot 8
     * (FUN_00958c20) */
    Array01343a80<Ref00503fb0<Object016ba190>> renderables40;
    u8 unknown58[0x18];
    /* +0x70, its lock at +0x84: the particle instance sets waiting to be
     * taken in, a reference each, appended once by a set's slot 7
     * (FUN_00968aa0) and moved to the array at +0x58 by FUN_0094cc40
     * (0x94d014 to 0x94d1dc) */
    Array01343a80<Ref00503fb0<Object016ccdf0>> pending70;
    u8 unknown88[0x8];
    NameTable<Entry0092a190, 1024> nodes; /* +0x90 */
    u8 unknown20b0[0x100];
    int unknown21b0; /* +0x21b0 */
    int unknown21b4; /* +0x21b4 */
    u8 unknown21b8[0x8];
    /* +0x21c0: the nodes entered (1) and taken out (0) waiting to be
     * handled, a reference each (FUN_009481a0, FUN_009483a0) */
    Ring016b0f48 ring;
};

static_assert(__builtin_offsetof(Member057c9390_a8, renderables40) == 0x40, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_a8, pending70) == 0x70, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_a8, nodes) == 0x90, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_a8, unknown21b0) == 0x21b0, "the field's offset");
static_assert(__builtin_offsetof(Member057c9390_a8, ring) == 0x21c0, "the field's offset");

#endif
