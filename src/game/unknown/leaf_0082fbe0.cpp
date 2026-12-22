/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: when the int at +0x30 is set, calls slot 9 of the object's
 * vtable with the float its argument points to; returns 1 either way. Its
 * address is taken by FUN_0133f330. The slots before 9 and the return types
 * are not traced. Class and method unknown. */
class Object0082fbe0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();            /* derived name; not traced */
    virtual void slot6();            /* derived name; not traced */
    virtual void slot7();            /* derived name; not traced */
    virtual void slot8();            /* derived name; not traced */
    virtual void slot9(float value); /* derived name */

    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
};

/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: not measured;
 * the declared parameters cannot be cast to the definition's, so the link's call stays indirect) */
int FUN_0082fbe0(Object016b9108 *object, void *argument) /* derived name */
{
    Object0082fbe0 *self = static_cast<Object0082fbe0 *>(object);
    if (self->unknown30) {
        self->slot9(*static_cast<const float *>(argument));
    }
    return 1;
}
