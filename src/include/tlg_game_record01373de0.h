/* src/include/tlg_game_record01373de0.h: a named record of named lists of
 * names, the elements of the array at +0x68 of Object016b0448
 * (tlg_game_object016b0448.h; game region, docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_RECORD01373DE0_H
#define TLG_GAME_RECORD01373DE0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: one name of a named list: a Name of its own type, made
 * from a Name by assignment (FUN_008ed120 makes one to append: the Name's
 * index tested before its `lock inc`, ahead of the append's growth, its
 * release after the copy's), so the list's copy is its own instance,
 * FUN_008edca0 (leaf_008edca0.cpp), not the Names' FUN_004cdb70 */
struct Entry008edca0 { /* derived name */

    Entry008edca0(const Name &name_)
    {
        name = name_;
    }

    Name name; /* +0x0 */
};

/* derived names: a named list of names, 0x20 bytes (FUN_008ed120 makes one
 * with its name, the int at +0x4 zero, and appends it to a record) */
struct Element01373de0 {                /* derived name */
    Name name;                          /* +0x0 */
    int unknown4;                       /* +0x4 */
    Array01343a80<Entry008edca0> names; /* +0x8 */
};

/* derived names: a record of FUN_008e4880's and FUN_008e6d10's: a name and
 * an array of named lists at +0x10, destroyed by its own destructor,
 * FUN_01373de0 (leaf_01373de0.cpp: the lists first to last, each one's
 * names, its block, its name; then the array's block; the record's name
 * last). 0x28 bytes */
struct Record01373de0 { /* derived name */
    ~Record01373de0();

    Name name; /* +0x0 */
    u8 unknown4[0xc];
    Array05943280<Element01373de0> elements; /* +0x10 */
};

#endif
