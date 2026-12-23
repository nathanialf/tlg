/* src/include/tlg_game_group0132a670.h: the groups of shader resource slots
 * the constant engine keeps (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_GROUP0132A670_H
#define TLG_GAME_GROUP0132A670_H

#include <x86intrin.h>

#include "tlg_types.h"

/* 16 bytes of a resource descriptor, copied as one 128-bit value (`mov rax,
 * [src]; mov rdx, [src+8]`, the high half stored first) */
typedef unsigned __int128 Descriptor0132a670; /* derived name */

/* a texture's 32 bytes, or a buffer's 16 and 16 zero bytes */
struct Resource0132a670 { /* derived name */
    Descriptor0132a670 first;
    Descriptor0132a670 second;
};

template <class T> struct Group0132a670 { /* derived name */
    u16 bits;                             /* +0x0: the slots set, bit 15 the group's first */
    u16 previousBits;                     /* +0x2 */
    u8 pad4[4];
    T *current;  /* +0x8 */
    T *previous; /* +0x10 */

    /* copies the retired slots that were not set again into the new block,
     * the highest bit's first (the slot is the count of leading zeros), gives
     * up the retired block and takes its bits (FUN_0132b6d0, FUN_0132b780) */
    void carry(); /* derived name */
};

template <> inline void Group0132a670<Descriptor0132a670>::carry()
{
    u16 left = previousBits & ~bits;
    while (left) {
        const u16 slot = __lzcnt16(left);
        const u16 others = ~(1 << (15 - slot));
        current[slot] = previous[slot];
        left &= others;
    }
    if (current)
        previous = 0;
    bits |= previousBits;
}

/* a resource's halves one after the other, the blocks read again for the
 * second (0x132b80a, 0x132b80d) */
template <> inline void Group0132a670<Resource0132a670>::carry()
{
    u16 left = previousBits & ~bits;
    while (left) {
        const u16 slot = __lzcnt16(left);
        const u16 others = ~(1 << (15 - slot));
        current[slot].first = previous[slot].first;
        current[slot].second = previous[slot].second;
        left &= others;
    }
    if (current)
        previous = 0;
    bits |= previousBits;
}

/* the slot operations on a group of an array, by the group's index (the
 * library's FUN_0132b6d0 likewise takes the array) */

/* marks a slot set */
template <class T>
inline void setSlot(Group0132a670<T> *groups, u32 group, u16 bit) /* derived name */
{
    groups[group].bits |= bit;
}

/* keeps the slots of the mask; whether retired slots remain */
template <class T>
inline bool keepSlots(Group0132a670<T> *groups, u32 group, u16 mask) /* derived name */
{
    Group0132a670<T> &block = groups[group];
    block.bits &= mask;
    block.previousBits &= mask;
    return block.previousBits != 0;
}

/* a slot written again after its group's words were handed out: the group
 * is retired to `previous` with its bits and starts a new block */
template <class T>
inline void retireGroup(Group0132a670<T> *groups, u32 group, u16 bit) /* derived name */
{
    Group0132a670<T> &block = groups[group];
    if (!block.previous && (block.bits & bit)) {
        block.previousBits = block.bits;
        block.previous = block.current;
        block.current = 0;
        block.bits = 0;
    }
}

/* the groups of an array brought forward (leaf_0132b6d0.cpp) */
void FUN_0132b6d0(Group0132a670<Descriptor0132a670> *groups, u32 count); /* derived name */
void FUN_0132b780(Group0132a670<Resource0132a670> *groups, u32 count);   /* derived name */

#endif
