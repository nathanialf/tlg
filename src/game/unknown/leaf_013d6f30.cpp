/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d3d88.h"

/* derived names: the class whose vtable is at 0x16bfcb8
 * (config/vtables.derived.base.txt), derived from Object016d3d88, 0x80
 * bytes: slot 2 the body of Object016bfc28's (FUN_013d9130, folded by the
 * link: the base's slot 2, then +0x70 cleared), slot 4 FUN_00f83550 (not
 * written), the rest the base's. */
class Object016bfcb8 : public Object016d3d88 /* derived name */
{
  public:
    Object016bfcb8(FadeModel013d4610 *model, FadeOwner013d2490 *owner)
        : Object016d3d88(model, owner, Name("UpdateRootStage"), &model->unknown1e4[0]),
          unknown70(0), unknown74(0)
    {
    }

    virtual void slot2(); /* derived name */
    virtual void slot4(); /* derived name: FUN_00f83550 */

  private:
    float unknown70; /* +0x70: read and written as a float by slot 4 (0xf8364a, 0xf83660) */
    int unknown74;   /* +0x74: tested against 0 by slot 4 (0xf83622) */
    u8 unknown78[0x8];
};

/* derived name: the owner's "UpdateRootStage" fading state made with its
 * model and appended to the states it made (+0x28), then returned */
Object016d3d88 *FUN_013d6f30(FadeOwner013d2490 *owner)
{
    Object016bfcb8 *state = new Object016bfcb8(owner->model, owner);
    owner->made28.push(state);
    return state;
}
