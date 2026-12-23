/* src/include/tlg_game_enumeration00e78f90.h: what a property of a registered
 * type refers to for its values' names or its records' size, the base of
 * every such table (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ENUMERATION00E78F90_H
#define TLG_GAME_ENUMERATION00E78F90_H

#include "tlg_types.h"

/* derived names: the base of the tables a property points at (+0x20). Its
 * one virtual function is the destructor: the table of flags, whose vtable
 * is at 0x16c7020, has two slots. The three ints are set before the vptr of
 * the class made (0x7b0871 to 0x7b088d, 0xc18b80 to 0xc18caf).
 *   kind 0: the names of values (ValueNames00c8c570)
 *   kind 1: the names of flags (Object016c7020)
 *   kind 2: records, `size` bytes each (Source00d0cf80; 0xc7821b, 0xc6ee60)
 *   kind 3: named "shifted" by the script's tables (FUN_00c8af90) */
class Enumeration00e78f90 /* derived name */
{
  public:
    Enumeration00e78f90(int kind_, unsigned size_) : kind(kind_), size(size_), count(0) {}

    virtual ~Enumeration00e78f90() {}

    int kind; /* +0x8 */
    /* +0xc: of a value, in bytes: 4 for the flags and the value names.
     * Unsigned: handed to memset and memcpy by a 32-bit load (0xd0d821,
     * 0xc7862e, 0xc6ef73) */
    unsigned size;
    /* +0x10: the entries in use. Signed: FUN_00490100 guards its loop over
     * them with `test r13d, r13d; jle` (0x4a0240) */
    int count;
};

#endif
