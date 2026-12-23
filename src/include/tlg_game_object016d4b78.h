/* src/include/tlg_game_object016d4b78.h: the class whose vtable is at
 * 0x16d4b78 (game region; docs/TARGETS.md), a member of the objects whose
 * destructors are 0x13eb8e0 and 0x1481660 (at +0x238, its destructor in
 * line there). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D4B78_H
#define TLG_GAME_OBJECT016D4B78_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_object013d6840.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16d4b78 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00f96270): it stores the vtable and destroys its members in reverse
 * order, the Object016d4348 at +0x30 (tlg_game_object013d6840.h; its
 * destructor 0x13e4510, the row named for it, D15) and then the heap block it owns at +0x18 (tlg_game_block.h).
 * It has no polymorphic base. FUN_013e4bb0, slot 1, is the deleting one. The destructor
 * is the class's key function, so leaf_013e4b40.cpp emits the vtable. The block at
 * +0x18 is an array's (slot 2, FUN_013dc9a0, resizes it to 184 cleared
 * words). The other members are not traced. */

/* derived name: an element of the array at +0x18: a word its constructor
 * clears (FUN_013dc9a0's loop: `mov dword [rdx+rcx*4], 0`); not traced
 * further */
struct Word013dc9a0 {
    Word013dc9a0() : value(0) {}

    u32 value;
};

class Object016d4b78 : public Head013d6840<Word013dc9a0> /* derived name */
{
  public:
    /* inlined into the constructors of its holders (FUN_01227740 at
     * 0x1227a1b: the head, the vptr, the words, then the member's
     * constructor FUN_013dfef0) */
    Object016d4b78() : Head013d6840(&words18) {}

    virtual ~Object016d4b78();

    /* slot 2 (its pointer at 0x16d4b98): the array made 184 cleared words,
     * then the member at +0x30 reset (its slot 2, 0x13dca50), as a tail call */
    void FUN_013dc9a0(); /* derived name */

  private:
    Array01343a80<Word013dc9a0> words18; /* +0x18: its lock word made free by the constructor */

  public:
    Object016d4348 pairs; /* +0x30: two floats for each of the words */
};

#endif
