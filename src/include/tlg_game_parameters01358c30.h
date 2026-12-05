/* src/include/tlg_game_parameters01358c30.h: the tables of named parameters
 * the classes over Object016cb108 keep at +0x38 of their objects (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PARAMETERS01358C30_H
#define TLG_GAME_PARAMETERS01358C30_H

#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: a name given as a string in a static table and made once
 * at run time, on the heap: the slot holds the made name and the string
 * (the constructors' 0x70-byte entries hold one at +0x10, `mov [r15-0x8],
 * r14` at 0xad8e2a; FUN_01358c30's 0x58-byte entries three) */
struct NameSlot01358c30 { /* derived name */

    /* the name made new from the string (leaf_01358c30.cpp) */
    void bind(); /* derived name */

    Name *name;         /* +0x0 */
    const char *string; /* +0x8 */
};

/* derived names: one entry of the table at +0x30, 0x58 bytes (`add r12,
 * 0x58` at 0x1358d4e), its three names at +0x8, +0x20 and +0x30 */
struct Parameter01358c30 { /* derived name */
    u8 unknown0[0x8];
    NameSlot01358c30 first; /* +0x8 */
    u8 unknown18[0x8];
    NameSlot01358c30 second; /* +0x20 */
    NameSlot01358c30 third;  /* +0x30 */
    u8 unknown40[0x18];
};

/* derived names: one entry of a name table, 0x70 bytes (`add r15, 0x70`
 * at 0xad8e2e), its name at +0x10 */
struct NameEntry016cb108 { /* derived name */
    u8 unknown0[0x10];
    NameSlot01358c30 slot; /* +0x10 */
    u8 unknown20[0x50];
};

/* derived names: a name table and its count, 0x10 bytes (`add r15, 0x10`
 * at 0x135940e) */
struct NameTable016cb108 {      /* derived name */
    NameEntry016cb108 *entries; /* +0x0 */
    int count;                  /* +0x8 */
};

/* derived names: the tables an object over Object016cb108 keeps at +0x38 of
 * it: FUN_00ad8d30 stores the kind 5 at +0x18, the two name tables at
 * 0x17ac700 with their count at +0x20 and +0x28, the table at 0x582d4c0 at
 * +0x30 with the count 1 at +0x38 (`mov [rbx+0x68], rdx; mov dword
 * [rbx+0x70], 1`), FUN_0057c270 3, seven tables at 0x17a82b0 and the table
 * at 0x57fb6f0. The base's constructor zeroes only +0x0..+0x14. */
struct Parameters01358c30 { /* derived name */

    Parameters01358c30() : unknown0(), unknown10(0) {}

    void bindNames(); /* FUN_01358c30 */

    u64 unknown0[0x2]; /* +0x0: zero */
    int unknown10;     /* +0x10: zero */
    u8 unknown14[0x4];
    int kind18;                   /* +0x18 */
    NameTable016cb108 *tables;    /* +0x20 */
    int tableCount;               /* +0x28 */
    Parameter01358c30 *entries30; /* +0x30 */
    int count38;                  /* +0x38 */
};

#endif
