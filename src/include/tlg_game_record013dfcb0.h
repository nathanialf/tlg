/* src/include/tlg_game_record013dfcb0.h: a record of a solver's work for some
 * joints and the queues that keep them (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_RECORD013DFCB0_H
#define TLG_GAME_RECORD013DFCB0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: a 0x30-byte record made with operator new by FUN_00fb0cf0,
 * FUN_00fb1d70 and the other functions from 0xfb47e0 to 0x1246b00: a
 * pointer, a copy of an array of 32-bit values (with its lock: the values
 * copied whole, one memcpy), a second pointer and a copy of a name, in
 * member order (FUN_013dfcb0, its constructor). What the pointers and the
 * values are is not traced. */
struct Record013dfcb0 { /* derived name */
    Record013dfcb0(const Array01343a80<u32> &values, void *first, void *second, const Name &name);

    /* derived name: a record made with operator new. The name is made before
     * the memory is asked for and given up right after the constructor, at
     * every site read (0xfb9438 to 0xfb949d, 0xfb1832 to 0xfb189f, 0x1246df2
     * to 0x1246e5b): the caller's argument to a function that makes the
     * record, not an argument of the new-expression itself */
    static Record013dfcb0 *create(const Array01343a80<u32> &values, void *first, void *second,
                                  const Name &name)
    {
        return new Record013dfcb0(values, first, second, name);
    }

    void *unknown0;            /* +0x0 */
    Array01343a80<u32> values; /* +0x8 */
    void *unknown20;           /* +0x20 */
    Name name;                 /* +0x28 */
};

#endif
