/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_kindcollect.h"

/* derived names: a component of the type D_5948180, as far as the counted
 * reference at +0x88; not traced past it */
class Object00ca4360 : public Object01343880 /* derived name */
{
  public:
    u8 unknown38[0x88 - 0x38];
    AtomicRef0045c470<Object016b9108> unknown88; /* +0x88 */
};

/* the object set: a class of its own over the counted one (the pointer is
 * converted before the exchange: AtomicRef0045c470's set) */
class Value00ca4360 : public Object016b9108 /* derived name */
{
};

/* derived name: a callback FUN_00caf450 and FUN_008f5570 hand to
 * FUN_01370670 with the object to set: the component's reference at +0x88 set
 * to it, by compare-and-swap */
void FUN_00ca4360(Object01343880 *component, void *context)
{
    static_cast<Object00ca4360 *>(component)->unknown88.set(static_cast<Value00ca4360 *>(context));
}
