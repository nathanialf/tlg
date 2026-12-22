/* src/include/tlg_game_entry013ceda0.h: the 32-byte entries of the array
 * 0x13ceda0 destroys (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ENTRY013CEDA0_H
#define TLG_GAME_ENTRY013CEDA0_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"

/* derived names: one 32-byte entry of the array at +0x118 of
 * Object016bf260 (0xf3de60, 0x13d2331): a counted reference to a node and
 * an array of such references. Its destructor tears the array down first
 * (`lea rdi, [r12+rbx+8]; call 0x134f620`), then releases the reference at
 * +0x0. */
struct Entry013ceda0 {                /* derived name */
    Ref00503fb0<Object016b9108> node; /* +0x0 */
    Object0134f620 nodes;             /* +0x8 */
};

/* The destruction of the entries is compiled once, in its own unit
 * (FUN_013ceda0, leaf_013ceda0.cpp), and called by the two members below. */
extern template void Array05943280<Entry013ceda0>::destroyElements();

/* Over these entries the array's destructor and its clear() run the
 * elements out through destroyElements(), a function of its own in the
 * executable (`call 0x13ceda0` at 0x13d2338 before the block's release, and
 * at 0xf3de6b before the count is cleared), where over every other element
 * the loop is in line. PROVISIONAL: written as the two members'
 * specialisations for this element; the general members (tlg_game_array.h)
 * hold the loop itself, and whether they are a call of destroyElements()
 * everywhere is to be measured over the whole module. */
template <> inline Array05943280<Entry013ceda0>::~Array05943280()
{
    destroyElements();
    releaseBlock(data);
}

template <> inline void Array05943280<Entry013ceda0>::clear()
{
    destroyElements();
    count = 0;
    if (capacity != 0) {
        capacity = 0;
        data = static_cast<Entry013ceda0 *>(
            reallocateBlock(data, 0, alignof(Entry013ceda0), D_5943280[allocator].get()));
    }
}

#endif
