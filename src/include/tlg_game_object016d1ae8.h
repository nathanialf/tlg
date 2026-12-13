/* src/include/tlg_game_object016d1ae8.h: the class whose vtable is at
 * 0x16d1ae8 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1AE8_H
#define TLG_GAME_OBJECT016D1AE8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9330.h"

/* derived names: the class whose vtable is at 0x16d1ae8
 * (config/vtables.base.txt), over Object016b9330 ("ConstraintMotor"): its
 * creator FUN_00cd1790 allocates 0x60 bytes, calls Object016b9330's
 * constructor with 1 (0xcd18a4), then stores the vptr and zeroes +0x50 to
 * +0x5f (one 16-byte store, 0xcd18cd).
 * Registered as "ConstraintMotorPosition" (regs.txt: 0x60 bytes, parent
 * "ConstraintMotor", FUN_00cd1910 0xcd21e3: "tau" +0x50, "damping" +0x54,
 * "proportionalRecoveryVelocity" +0x58, "constantRecoveryVelocity"
 * +0x5c). */
class Object016d1ae8 : public Object016b9330 /* derived name */
{
  public:
    /* inlined in the creator: the motor built with kind 1, then the four
     * zero */
    Object016d1ae8(const Name &name)
        : Object016b9330(name, 1), tau(0.0f), damping(0.0f), proportionalRecoveryVelocity(0.0f),
          constantRecoveryVelocity(0.0f)
    {
    }

    virtual ~Object016d1ae8();

  private:
    float tau;                          /* +0x50: "tau" */
    float damping;                      /* +0x54: "damping" */
    float proportionalRecoveryVelocity; /* +0x58: "proportionalRecoveryVelocity" */
    float constantRecoveryVelocity;     /* +0x5c: "constantRecoveryVelocity" */
};

extern Type00503fb0 *D_5945d38; /* derived name: the type of Object016d1ae8 */

#endif
