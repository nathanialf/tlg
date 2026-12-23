/* src/include/tlg_game_stepper00fb5c50.h: the state objects with a step
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_STEPPER00FB5C50_H
#define TLG_GAME_STEPPER00FB5C50_H

#include "tlg_types.h"
#include "tlg_game_object016bfea0.h"
#include "tlg_game_object016c23e0.h"
#include "tlg_game_object016ca608.h"
#include "tlg_game_step00fb5c50.h"

/* derived names: the state whose vtables are at 0x16ca660, 0x16ca6b8 and
 * 0x16ca710 (the base's slots 2 to 6; slot 7 FUN_00fb5c50, FUN_00fb5cf0 and
 * FUN_00fb5d90): its step over the context at +0x2f0 of its model, and the
 * level the step keeps at +0x60 */
class Stepper00fb5c50 : public Object016ca608 /* derived name */
{
  public:
    virtual int step(Object016d4b58 *context);    /* derived name; slot 7 */
    virtual float level(Object016d4b58 *context); /* derived name; slot 8: FUN_013e2080 */
};

/* derived names: the same form over the copy's classes, its vtable at
 * 0x16caaf0 (slot 7 FUN_01246fd0): the context at +0x2d0 of its model */
class Stepper01246fd0 : public Object016caa98 /* derived name */
{
  public:
    virtual int step(Object016d7498 *context);    /* derived name; slot 7 */
    virtual float level(Object016d7498 *context); /* derived name; slot 8: FUN_0147d7f0 */
};

#endif
