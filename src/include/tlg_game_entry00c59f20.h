/* src/include/tlg_game_entry00c59f20.h: a node's child held while the node's
 * children are walked (game region; docs/TARGETS.md). derived names
 * throughout. */
#ifndef TLG_GAME_ENTRY00C59F20_H
#define TLG_GAME_ENTRY00C59F20_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the element of the locked array FUN_00c56590 and
 * FUN_00c56780 copy a node's children into: one counted reference. A class
 * of its own beside the children's reference: the copy is a function of its
 * own (FUN_00c59f20, called by those two alone) beside FUN_008e3910, the
 * same over the reference itself, and the array's end is in line in both
 * (0xc5667d, 0xc56843), where an array of the reference ends in a call of
 * 0x134f620. */
struct Entry00c59f20 { /* derived name */

    Entry00c59f20(const Ref00503fb0<Object016b9108> &child) : object(child) {}

    ~Entry00c59f20(); /* leaf_00c59f20.cpp */

    Ref00503fb0<Object016b9108> object; /* +0x0 */
};

#endif
