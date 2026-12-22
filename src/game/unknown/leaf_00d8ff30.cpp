/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: a callback (its address taken by FUN_00d8f280): calls its own
 * slot 9 when the int at +0x30 is set, and returns 1. The slot's return type
 * is not traced. */
class Object00d8ff30 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */
    virtual void slot8(); /* derived name; not traced */
    virtual void slot9(); /* derived name; not traced */
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
};

int FUN_00d8ff30(Object016b9108 *object, void *) /* derived name */
{
    Object00d8ff30 *self = static_cast<Object00d8ff30 *>(object);
    if (self->unknown30) {
        self->slot9();
    }
    return 1;
}
