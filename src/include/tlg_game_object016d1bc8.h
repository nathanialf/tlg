/* src/include/tlg_game_object016d1bc8.h: the class whose vtable is at
 * 0x16d1bc8 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1BC8_H
#define TLG_GAME_OBJECT016D1BC8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_constraint.h"

/* derived names: the class whose vtable is at 0x16d1bc8
 * (config/vtables.derived.base.txt), over ConstraintPivot: its creator
 * FUN_00cd5380 allocates 0x90 bytes, calls ConstraintData's constructor
 * with 2 (0xcd547e), then stores the vptr, the two points (0xcd54a8) and a
 * zero at +0x80 (0xcd54b1). Its destructors are 0x16d1a08's (0x13af040).
 * Registered as "ConstraintStiffSpring" (regs.txt: 0x90 bytes, parent
 * "ConstraintPivot", FUN_00cd54f0 0xcd5939: "restLength" +0x80, a float). */
class Object016d1bc8 : public ConstraintPivot /* derived name */
{
  public:
    /* inlined in the creator: the pivot built with type 2, then the length */
    Object016d1bc8(const Name &name) : ConstraintPivot(name, 2), restLength(0.0f) {}

    virtual ~Object016d1bc8();

  private:
    float restLength;  /* +0x80: "restLength" */
    u8 unknown84[0xc]; /* not traced: the registration's size is 0x90 */
};

extern Type00503fb0 *D_5945de8; /* derived name: the type of Object016d1bc8 */

#endif
