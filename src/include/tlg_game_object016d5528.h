/* src/include/tlg_game_object016d5528.h: the class whose vtable is at
 * 0x16d5528 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D5528_H
#define TLG_GAME_OBJECT016D5528_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_frame.h"

class Object013f9340; /* func_01061fe0.cpp */

/* derived names: the class whose vtable is at 0x16d5528
 * (config/vtables.derived.base.txt, stored by its constructor FUN_01051e50).
 * Its complete destructor (FUN_013f92d0, leaf_013f92d0.cpp) runs the class's
 * FUN_013f7290 on the object, then its list's block is released
 * (tlg_game_array.h). It has no base. The destructor is the class's key
 * function. The other members are not traced. */
class Object016d5528 /* derived name */
{
  public:
    virtual ~Object016d5528();

    /* every entry of the list deleted and its slot cleared, then the list
     * emptied and its block given back (func_01061fe0.cpp) */
    void FUN_013f7290(); /* derived name */

    /* a new entry made and added at the end of the list, and returned
     * (func_01061fe0.cpp) */
    Object013f9340 *FUN_013f7910(); /* derived name */

    /* derived name: the frame found from one along the list (rdi the frame, rsi the
     * list, rdx the one given: 0x105642c, 0x105878f; func_01061fe0.cpp) */
    Frame016c1128 FUN_013f7a70(const Frame016c1128 &from) const;

    /* derived name: the last entry, none of an empty list (FUN_010532f0: 0x10563c8,
     * 0x105643e, 0x1056638, 0x1055918) */
    Object013f9340 *last() const
    {
        return entries.size() ? entries.at(entries.size() - 1) : 0;
    }

    /* derived name: the list's step: its last entry, while it holds, moved on from a
     * frame, then the entries let go counted down and deleted when their time is over
     * (func_01061fe0.cpp) */
    inline void step(const Frame016c1128 &from, float value, float period);

  private:
    Array05943280<Object013f9340 *> entries; /* +0x8: FUN_013f7910 adds to it */
};

static_assert(sizeof(Object016d5528) == 0x20, "Object016d5528");

#endif
