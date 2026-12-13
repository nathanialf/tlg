/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b79a8.h"

/* derived names: calls slot 7 of the object its argument points to, as a
 * tail call; slot 1 of the vtable at 0x16b79a8 (its pointer at 0x16b79c0),
 * the class of D_17ac748 (tlg_game_object016b79a8.h). The object itself is
 * not used; the target's class and the slot's signature are not traced. */
class Target00be1970 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name */
};

void Object016b79a8::FUN_00be1970(Target00be1970 *target)
{
    target->slot7();
}
