/* src/include/tlg_game_propertyrecord00e78f90.h: a property of a registered
 * type: what a registration hands the registry for each field and what the
 * type's table keeps (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_PROPERTYRECORD00E78F90_H
#define TLG_GAME_PROPERTYRECORD00E78F90_H

#include "tlg_game_enumeration00e78f90.h"
#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived names: a property's word of flags by its bits */
struct PropertyFlags00e78f90 { /* derived name */
    unsigned unknown4 : 9;
    unsigned unknown9 : 1; /* bit 9 */
    unsigned unknown10 : 6;
    unsigned isArray : 1; /* bit 16 */
    unsigned unknown17 : 15;
};

/* 0x28 bytes: the value of an entry of a type's table of properties
 * (FUN_00cb7e20 copies it out: the first 0x14 bytes, the two names, the
 * enumeration). A local one has only its names made (`mov qword
 * [rbp-0x9c], 0` at 0xe66ecf) */
struct Property00e78f90 { /* derived name */
    int kind;             /* +0x0 */

    /* +0x4: one word of flags: bit 16 the array flag ("isArray", read as
     * the word at +0x6: `movzx eax, word [r14+6]` at 0xe7908a), bit 9 and
     * bit 16 tested in one `test dword [rdi+0xc], 0x10200` (0xe7760e). A
     * registration sets it whole (FUN_002033c0's records) */
    union {
        PropertyFlags00e78f90 bits;
        int flags; /* derived name */
    };

    u32 unknown8; /* +0x8 */
    int index;    /* +0xc: the property's place in the type's list (FUN_00cb89b0, 0xcb8a93) */
    /* +0x10: the field's offset in the object (FUN_013ca090: `mov r10d,
     * [r14+0x10]; add r10, r8`) */
    unsigned offset;
    Name name14;                      /* +0x14 */
    Name className;                   /* +0x18 */
    Enumeration00e78f90 *enumeration; /* +0x20 */
};

#endif
