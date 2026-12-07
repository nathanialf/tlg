/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_types.h"

/* derived names: eight bytes copied whole (`mov rsi, [rbx+0x34]; mov
 * [rax+rcx+0x10], rsi`), their own use not traced */
struct Pair01354d90 { /* derived name */
    u32 first;        /* +0x0 */
    u32 second;       /* +0x4 */
};

/* derived names: a node of the list at +0x280 of its owner, linked through
 * its first word; only the words copied below are traced */
struct Node01354d90 {   /* derived name */
    Node01354d90 *next; /* +0x0 */
    u8 unknown8[0x10 - 0x8];
    u32 unknown10; /* +0x10 */
    u8 unknown14[0x20 - 0x14];
    u32 unknown20; /* +0x20 */
    u32 unknown24; /* +0x24 */
    u32 unknown28; /* +0x28 */
    u8 unknown2c[0x30 - 0x2c];
    u32 unknown30;       /* +0x30 */
    Pair01354d90 pair34; /* +0x34 */
};

/* derived names: the array's 0x1c-byte element, a node's words in order */
struct Record01354d90 {  /* derived name */
    u32 unknown0;        /* +0x0 */
    u32 unknown4;        /* +0x4 */
    u32 unknown8;        /* +0x8 */
    u32 unknownc;        /* +0xc */
    Pair01354d90 pair10; /* +0x10 */
    u32 unknown18;       /* +0x18 */
};

/* derived names: the owner of the list and the array; the rest is not
 * traced */
struct Owner01354d90 { /* derived name */
    u8 unknown0[0x270];
    Node01354d90 *current; /* +0x270 */
    u8 unknown278[0x280 - 0x278];
    Node01354d90 *first; /* +0x280 */
    u8 unknown288[0x408 - 0x288];
    Array05943280<Record01354d90> records; /* +0x408 */
    unsigned currentIndex;                 /* +0x420 */
};

/* derived names: every node of the list appended to the array as a record,
 * the index of the current node kept; the first argument is not used */
// NONMATCHING: 74/87, same size (2 compiles). The base copies the node's words in three groups,
// each read whole before it is stored: the three at +0x20, then +0x30 with the eight bytes at
// +0x34, then +0x10 (`mov edx, [rbx+0x20]; mov esi, [rbx+0x24]; mov edi, [rbx+0x28]` before the
// first store); field by field each word is read after the store before it. A record built in a
// local and copied reads all six first. The groups are sub-objects copied through values (a
// three-word type whose copy is not a memcpy, 12 bytes lowering to a qword and a dword). Round
// 1566D (2 compiles, reverted; scratch d1566/leaf_01354d90.probe2.cpp): each group assigned from a
// temporary made by a value constructor (Triple(a, b, c), Group(word, pair)) gives the base's second
// group exactly (`mov edx, [+0x30]; mov rsi, [+0x34]` then both stores: SROA slices the temporary at
// its fields); the first group's two leading words are then merged into one qword load and store
// (327 bytes): the base keeps three dwords. A by-value getter returning the group gives {i64, i32}
// slices (the return's coercion) instead.
void FUN_01354d90(void *, Owner01354d90 *owner) /* derived name */
{
    unsigned index = 0;
    for (Node01354d90 *node = owner->first; node; node = node->next, ++index) {
        Record01354d90 *record = owner->records.appendOwned();
        record->unknown0 = node->unknown20;
        record->unknown4 = node->unknown24;
        record->unknown8 = node->unknown28;
        record->unknownc = node->unknown30;
        record->pair10 = node->pair34;
        record->unknown18 = node->unknown10;
        if (node == owner->current)
            owner->currentIndex = index;
    }
}
