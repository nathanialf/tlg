/* src/include/tlg_game_object016d31a0.h: the class whose vtable is at
 * 0x16d31a0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D31A0_H
#define TLG_GAME_OBJECT016D31A0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_constraint.h"

/* derived names: the class whose vtable is at 0x16d31a0
 * (config/vtables.derived.base.txt), over ConstraintPivot: its creator
 * FUN_00e903d0 allocates 0xa0 bytes, calls ConstraintData's constructor
 * with 3 (0xe904ce), then stores the vptr, the two points (0xe904f8) and
 * the two axes as one 32-byte copy of (1, 0, 0, 0, 1, 0, 0, 0) (0x14e8f60;
 * 0xe90509). Its destructors are 0x16d1a08's (0x13af040).
 * Registered as "ConstraintHinge" (regs.txt: 0xa0 bytes, parent
 * "ConstraintPivot", FUN_00e90550 0xe90b07: "axis0" +0x80, "axis1"
 * +0x90). */
class Object016d31a0 : public ConstraintPivot /* derived name */
{
  public:
    /* inlined in the creator: the pivot built with type 3, then each axis
     * the x axis */
    Object016d31a0(const Name &name)
        : ConstraintPivot(name, 3), axis0(1.0f, 0.0f, 0.0f, 0.0f), axis1(1.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    virtual ~Object016d31a0();

  private:
    Float4 axis0; /* +0x80: "axis0" */
    Float4 axis1; /* +0x90: "axis1" */
};

extern Type00503fb0 *D_5a8d768; /* derived name: the type of Object016d31a0 */

#endif
