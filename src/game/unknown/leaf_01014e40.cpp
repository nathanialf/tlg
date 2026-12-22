/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d51e0.h"
#include "tlg_game_placeframe.h"

Float4A *FUN_0135b050(const Rotation *rotation, Float4A *point); /* derived name */

/* derived names: the class whose vtable is at 0x16c0c98
 * (config/vtables.derived.base.txt; made by FUN_01006780), derived from
 * Object016d51e0: slot 2 is its own (below), slot 4 FUN_01015050 (not
 * traced), the rest the base's. Slot 2 is the key function, so this file
 * emits the vtable. */
class Object016c0c98 : public Object016d51e0 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */

  private:
    Float4 offset70; /* +0x70: where the fade began, in the node's frame */
    int unknown80;   /* +0x80 */
};

/* derived name: the target entry's frame, its position and rotation computed
 * from the model's pose on first use (tlg_game_fadeslot00ff5c30.h's form) */
static inline const Frame016c1128 &entryFrame(const Object016d51e0 *fade,
                                              int entry) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &pose = target->entries[entry];
    if (!pose.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[entry];
        FUN_013ce2d0(&skeleton, &pose.unknown50.unknown0, index, skeleton.poses);
        FUN_013ce660(&skeleton, &pose.unknown50.unknown10, index, skeleton.poses);
        pose.unknown90 = 1;
    }
    return pose.unknown50;
}

/* derived name: the base's slot 2, then the model's frame under the pose of
 * the target's entry 15, its position kept as an offset in the node's frame
 * (the difference turned back by the node's rotation, FUN_0135b050); the
 * three differences are computed before the first is stored (0x1014fdc to
 * 0x1014ff5) */
void Object016c0c98::slot2()
{
    Object016d51e0::slot2();
    Frame016c1128 placed;
    const Frame016c1128 entry = entryFrame(this, 15);
    place(placed, entry, model->frame2e0);
    const Frame016c1128 world(model->node->position, model->node->rotation);
    Float4A offset(placed.unknown0);
    const float x = offset.x - world.unknown0.x;
    const float y = offset.y - world.unknown0.y;
    const float z = offset.z - world.unknown0.z;
    offset.x = x;
    offset.y = y;
    offset.z = z;
    FUN_0135b050(&world.unknown10, &offset);
    offset70 = Float4(offset);
    unknown80 = 0;
}
