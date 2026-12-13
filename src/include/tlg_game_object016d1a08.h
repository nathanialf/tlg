/* src/include/tlg_game_object016d1a08.h: the class whose vtable is at
 * 0x16d1a08 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1A08_H
#define TLG_GAME_OBJECT016D1A08_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_constraint.h"

/* derived names: the class whose vtable is at 0x16d1a08
 * (config/vtables.base.txt), over ConstraintPivot: its creator FUN_00ccd940
 * allocates 0x80 bytes, calls ConstraintData's constructor with 1
 * (0xccda54) and stores the vptr and the two points (0xccda7e). Its own
 * destructor is empty and the base's runs as a tail call (0x13af040,
 * leaf_013af040.cpp); the classes at 0x16d1a78, 0x16d1bc8 and 0x16d31a0
 * have the same two destructors in their slots 0 and 1.
 * Registered as "ConstraintBallSocket" (regs.txt: 0x80 bytes, parent
 * "ConstraintPivot", FUN_00ccdac0 0xccdd82; the type D_5945c58, which the
 * creator leaves for Object016b9108's constructor at 0xccda46). */
class Object016d1a08 : public ConstraintPivot /* derived name */
{
  public:
    /* inlined in the creator: the pivot built with type 1 */
    Object016d1a08(const Name &name) : ConstraintPivot(name, 1) {}

    virtual ~Object016d1a08();
};

extern Type00503fb0 *D_5945c58; /* derived name: the type of Object016d1a08 */

#endif
