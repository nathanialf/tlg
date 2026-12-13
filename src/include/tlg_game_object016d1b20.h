/* src/include/tlg_game_object016d1b20.h: the class whose vtable is at
 * 0x16d1b20 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1B20_H
#define TLG_GAME_OBJECT016D1B20_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9330.h"

/* derived names: the class whose vtable is at 0x16d1b20
 * (config/vtables.base.txt), over Object016b9330 ("ConstraintMotor"): its
 * creator FUN_00cd2390 allocates 0x58 bytes, calls Object016b9330's
 * constructor with 2 (0xcd24a4), then stores the vptr and zeroes +0x50 and
 * +0x54 (one qword, 0xcd24c9).
 * Registered as "ConstraintMotorSpringDamper" (regs.txt: 0x58 bytes, parent
 * "ConstraintMotor", FUN_00cd2510 0xcd2ac7: "springConstant" +0x50,
 * "springDamping" +0x54). */
class Object016d1b20 : public Object016b9330 /* derived name */
{
  public:
    /* inlined in the creator: the motor built with kind 2, then both zero */
    Object016d1b20(const Name &name)
        : Object016b9330(name, 2), springConstant(0.0f), springDamping(0.0f)
    {
    }

    virtual ~Object016d1b20();

  private:
    float springConstant; /* +0x50: "springConstant" */
    float springDamping;  /* +0x54: "springDamping" */
};

extern Type00503fb0 *D_5945d40; /* derived name: the type of Object016d1b20 */

#endif
