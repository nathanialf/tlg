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

inline void copy(Descriptor0132a670 &to, const Descriptor0132a670 &from) /* derived name */
{
    to = from;
}

/* the halves one after the other, the blocks read again for the second
 * (FUN_0132b780: `mov rax, [r11]; mov rbx, [r14]` between them) */
inline void copy(Resource0132a670 &to, const Resource0132a670 &from) /* derived name */
{
    to.first = from.first;
    to.second = from.second;
}

template <class T> struct Group0132a670 { /* derived name */
    u16 bits;                             /* +0x0: the slots set, bit 15 the group's first */
    u16 previousBits;                     /* +0x2 */
    u8 pad4[4];
    T *current;  /* +0x8 */
    T *previous; /* +0x10 */

    void set(u16 bit)
    {
        bits |= bit;
    }

    /* keeps the slots of the mask; whether retired slots remain */
    bool keep(u16 mask)
    {
        bits &= mask;
        previousBits &= mask;
        return previousBits != 0;
    }

    /* copies the retired slots that were not set again into the new block,
     * the highest bit's first (the slot is the count of leading zeros), gives
     * up the retired block and takes its bits (FUN_0132b6d0, FUN_0132b780) */
    void carry() /* derived name */
    {
        u16 left = ~bits & previousBits;
        while (left) {
            u16 slot = __lzcnt16(left);
            left &= ~(1 << (15 - slot));
            copy(current[slot], previous[slot]);
        }
        if (current)
            previous = 0;
        bits |= previousBits;
    }

    void retire(u16 bit)
    {
        if (!previous && (bits & bit)) {
            previousBits = bits;
            previous = current;
            current = 0;
            bits = 0;
        }
    }
};

/* the groups of an array brought forward, one after the other
 * (leaf_0132b6d0.cpp) */
void FUN_0132b6d0(Group0132a670<Descriptor0132a670> *groups, u32 count); /* derived name */
void FUN_0132b780(Group0132a670<Resource0132a670> *groups, u32 count);   /* derived name */

#endif
