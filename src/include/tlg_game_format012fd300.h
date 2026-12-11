/* src/include/tlg_game_format012fd300.h: a 32-bit format word whose low eight
 * bits are a kind (game region; docs/TARGETS.md). Every name here is derived.
 * The callers build the word in a 32-bit local and pass its address
 * (0x1a68db: `mov dword [rbp - 0x40], eax; lea rdi, [rbp - 0x40]; call
 * 0x12fd300`), and the kind is compared as a 32-bit value after a one-byte
 * load (0x12fd303: `movzx ecx, byte [rdi]; cmp ecx, 0x3c`): a bit-field of the
 * word, not a byte of its own. The fields above
 * the kind are FUN_00d6ef10's, which builds the word from a texture's registers. */
#ifndef TLG_GAME_FORMAT012FD300_H
#define TLG_GAME_FORMAT012FD300_H

#include "tlg_types.h"

struct Format012fd300 /* derived name */
{
    union {
        struct {
            u32 kind : 8;        /* derived name */
            u32 channelType : 4; /* derived name: bits 26 to 29 of a texture's second register */
            u32 channelX : 3;    /* derived names: the four channels, three bits each of a
                                  * texture's fourth register (FUN_00d6ef10) */
            u32 channelY : 3;
            u32 channelZ : 3;
            u32 channelW : 3;
            u32 unknown24 : 8;
        };

        u32 asInt; /* derived name: the whole word, as FUN_012fd1f0 builds it */
    };
};

/* derived name: the kind's width in bits, from the table at 0x15253d0, 0 for
 * a kind above 60 (leaf_012fd300.cpp) */
unsigned FUN_012fd300(const Format012fd300 *format);

/* derived name: the kind's width in bytes, from the table at 0x15253d0, 0
 * for a kind above 60 (leaf_012fd390.cpp) */
unsigned FUN_012fd390(const Format012fd300 *format);

/* derived name: 16 for the kinds 0x23 to 0x29, 8 for 0x3b and 0x3c, else 1
 * (leaf_012fd360.cpp) */
unsigned FUN_012fd360(const Format012fd300 *format);

/* derived name: the bits of an element (leaf_012fd320.cpp) */
unsigned FUN_012fd320(const Format012fd300 *format);

/* derived names: the format of a depth target's depth format (bits 0 and 1 of
 * its first word) and of its stencil format (leaf_012fd1f0.cpp,
 * leaf_012fd220.cpp) */
Format012fd300 FUN_012fd1f0(unsigned index);
Format012fd300 FUN_012fd220(int a, u32 b);

#endif
