/* src/include/tlg_game_object016be818.h: the class whose vtable is at
 * 0x16be818 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE818_H
#define TLG_GAME_OBJECT016BE818_H

#include "tlg_types.h"
#include "tlg_game_object00cef280.h"
#include "tlg_game_referenced.h"
#include "tlg_lib_unknown.h"

/* derived names: the class of the vtable at 0x16be818
 * (config/vtables.derived.base.txt), over Object00cef280: its constructor
 * FUN_00eb1170 links it to a target (the base's constructor: the target at
 * +0x20, the object at the target's +0x48, the target's kind at +0x18) and
 * makes the Havok constraint motor of that kind at +0x28, its parameters
 * taken from the target. The complete destructor, FUN_00eb13f0, clears
 * the kind 0 object's link back and drops the reference; FUN_00eb1470, slot
 * 1, is the deleting one. Slots 2 and 3 are not traced. */
class Object016be818 : public Object00cef280 /* derived name */
{
  public:
    explicit Object016be818(Target00ea8480 *target); /* FUN_00eb1170 */
    virtual ~Object016be818();
    virtual void slot2();
    virtual int slot3();

    /* +0x28: null from the constructor, then the motor of the target's
     * kind: 0 a callback motor that points back at this object from its
     * first user value, 1 position, 2 spring damper, 3 velocity */
    hkpConstraintMotor *motor;
};

#endif
