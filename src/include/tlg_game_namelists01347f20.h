/* src/include/tlg_game_namelists01347f20.h: the tables of lists of names by
 * name that the script functions "Ai2RegisterPlayerGazeLocators"
 * (FUN_00295d50, the table at +0x2a40 of Object016a79b0) and
 * "Ai2AddInterest" (FUN_00aaba60, the table at +0x940 of Links00aabe40)
 * fill: both call the one insert, FUN_01349280 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NAMELISTS01347F20_H
#define TLG_GAME_NAMELISTS01347F20_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_types.h"

/* derived names: an entry of the table of 256 buckets at +0x2a40 of
 * Object016a79b0 and of the one at +0x940 of Links00aabe40: the hash, the name, a list of names of its own it deletes
 * (the names released, the block given back, then operator delete), the
 * next. The list is deleted before the name is released. */
struct Entry01347f20 /* derived name */
{
    ~Entry01347f20()
    {
        delete value;
    }

    u32 hash;                   /* +0x0 */
    Name name;                  /* +0x4 */
    Array01343a80<Name> *value; /* +0x8 */
    Entry01347f20 *next;        /* +0x10 */
};

/* the emptying of the lists' table is compiled once, in its own unit
 * (leaf_01347f20.cpp), and called by its users: its three sites in the
 * executable are calls (0x293c1f, 0xaa4081, 0xaa51d4). INFERRED: the
 * declaration, from the calls, as for Entry0134b7a0's table */
extern template void NameTable<Entry01347f20, 256>::clear();

/* the insert of the lists' table is compiled once, in its own unit
 * (leaf_01349280.cpp), and called by both its users (FUN_00295d50,
 * FUN_00aaba60) */
extern template Array01343a80<Name> **NameTable<Entry01347f20, 256>::insert(const Name &, unsigned);

/* the list of names of a name, a new empty one made for a name not there:
 * the entry's place filled after the insert (0x295e37 to 0x295ec2 in
 * FUN_00295d50, 0xaabd5e to 0xaabddd in FUN_00aaba60: the walk, the call of
 * FUN_01349280, then the allocation) */
inline Array01343a80<Name> *listOf(NameTable<Entry01347f20, 256> &lists,
                                   const Name &name) /* derived name */
{
    if (Entry01347f20 *entry = lists.find(name.index))
        return entry->value;
    Array01343a80<Name> **place = lists.insert(name, name.index);
    *place = new Array01343a80<Name>;
    return *place;
}

#endif
