/* src/include/tlg_game_object016d1ab0.h: the class whose vtable is at
 * 0x16d1ab0 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D1AB0_H
#define TLG_GAME_OBJECT016D1AB0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9330.h"

/* derived names: the class whose vtable is at 0x16d1ab0
 * (config/vtables.base.txt), over Object016b9330 ("ConstraintMotor"): its
 * creator FUN_00cd1220 allocates 0x50 bytes, calls Object016b9330's
 * constructor with 0 (0xcd1334) and stores only the vptr (0xcd1353).
 * Registered as "ConstraintMotorCallback" (regs.txt: 0x50 bytes, parent
 * "ConstraintMotor", FUN_00cd1390 0xcd1652, no field). */
class Object016d1ab0 : public Object016b9330 /* derived name */
{
  public:
    /* inlined in the creator: the motor built with kind 0 */
    Object016d1ab0(const Name &name) : Object016b9330(name, 0) {}

    virtual ~Object016d1ab0();
};

extern Type00503fb0 *D_5945d30; /* derived name: the type of Object016d1ab0 */

#endif
