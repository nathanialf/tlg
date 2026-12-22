/* src/include/tlg_game_tracking00830610.h: the counted object at +0x138 of
 * the game's record (Object016a7650), its components and its lock (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRACKING00830610_H
#define TLG_GAME_TRACKING00830610_H

#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_view01336680.h"

/* derived names: the object at +0x138 of the game's record, released by
 * its destructor with the other references (FUN_001bbc30). FUN_008302e0
 * adds to its components and FUN_00830610 takes one out, each under the
 * lock at +0x30 (`lock cmpxchg dword [rdi+0x30], r12d` at 0x830645 and
 * 0x8303ad); FUN_013403e0 hands its record to the view in use. */
class Tracking00830610 : public Counted00c14bc0 /* derived name */
{
  public:
    /* +0x10: its reference at +0x10 is the shape component found under the
     * "Condor" (FUN_013403e0); the record is read whole, not traced further */
    Object016c70d0 *record;
    /* +0x18: the components (the count at +0x20; FUN_00830610 looks a
     * component up in them, `cmp [rdx+rcx*8], r12` at 0x830740), held by
     * the reference class whose destructor the base keeps out of line
     * (0x1346b00, leaf_01346b00.cpp; declared below) */
    Array05943280<AtomicRef0045c470<Object016b9108>> components;
    Lock059458a4 lock; /* +0x30 */
};

static_assert(offsetof(Tracking00830610, record) == 0x10 &&
                  offsetof(Tracking00830610, components) == 0x18 &&
                  offsetof(Tracking00830610, lock) == 0x30,
              "Tracking00830610: the record, the components and the lock");

/* takes the component out of the tracking's components under its lock
 * (not written) */
void FUN_00830610(Tracking00830610 *tracking, Object016b9108 *component); /* derived name */

/* the references' destructor is instantiated once (leaf_01346b00.cpp): a
 * call when a unit is optimised, so a local array of them is destroyed in
 * line there (FUN_013403e0's: the array's fields in registers across the
 * gather loop) and the link inlines each release (docs/DECISIONS-2.md
 * D103's source form) */
extern template AtomicRef0045c470<Object016b9108>::~AtomicRef0045c470();

#endif
