/* src/include/tlg_game_object016d1b58.h: the class whose vtable is at
 * 0x16d1b58 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1B58_H
#define TLG_GAME_OBJECT016D1B58_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9330.h"

/* derived names: the class whose vtable is at 0x16d1b58
 * (config/vtables.derived.base.txt), over Object016b9330 ("ConstraintMotor"):
 * its creator FUN_00cd2c70 allocates 0x60 bytes, calls Object016b9330's
 * constructor with 3 (0xcd2d6e), then stores the vptr and zeroes +0x50 to
 * +0x5b (0xcd2d93, 0xcd2d9b).
 * Registered as "ConstraintMotorVelocity" (regs.txt: 0x60 bytes, parent
 * "ConstraintMotor", FUN_00cd2de0 0xcd3519: "tau" +0x50, "velocityTarget"
 * +0x54, "useVelocityTargetFromConstraintTargets" +0x58). */
class Object016d1b58 : public Object016b9330 /* derived name */
{
  public:
    /* inlined in the creator: the motor built with kind 3, then the three
     * zero */
    Object016d1b58(const Name &name)
        : Object016b9330(name, 3), tau(0.0f), velocityTarget(0.0f),
          useVelocityTargetFromConstraintTargets(0.0f)
    {
    }

    virtual ~Object016d1b58();

  private:
    float tau;                                    /* +0x50: "tau" */
    float velocityTarget;                         /* +0x54: "velocityTarget" */
    float useVelocityTargetFromConstraintTargets; /* +0x58 */
    u8 unknown5c[0x4];                            /* not traced: the registration's size is 0x60 */
};

extern Type00503fb0 *D_5945d48; /* derived name: the type of Object016d1b58 */

#endif
