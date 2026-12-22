/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016d6730.h"
#include "tlg_game_placeframe.h"

/* derived name: tlg_game_placeframe.h's place with the local position read
 * whole, one unaligned vector (`vmovups xmm0, [r13+r12]` at 0x1471fab, where
 * FUN_01404b20, the same slot of Object016d57d0, copies four lanes) */
static inline void placeRoot(Frame016c1128 &frame, const Frame016c1128 &under,
                             const Frame016c1128 &root) /* derived name */
{
    Float4A offset;
    const Frame016c1128 parent(static_cast<const Float4Data &>(under.unknown0),
                               static_cast<const Float4Data &>(under.unknown10.xyzw));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    _mm_store_ps(&offset.x, static_cast<const Float4Data &>(root.unknown0).vector());
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &root.unknown10.xyzw);
    frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                          static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

/* derived name: slot 0 of the class whose vtable is at 0x16d6730, its key
 * function: the frame kept at +0x60 (as slot 0 of its base does), then the
 * first list's element `root114` placed on the frame, kept at +0x160, and the
 * x axis of its rotation at +0x180. The body is what the link needs: it
 * defines the class's vtable, so the member at +0x4a0 of FUN_011cf340 stores
 * one vtable address for both classes. */
void Object016d6730::slot0(const Frame016c1128 *frame)
{
    frame60 = *frame;
    placeRoot(frame160, *frame, lists28.at(0).at(root114));
    const AxisValue01353470 axis = axisX(frame160.unknown10.xyzw);
    axis180.set(axis.x, axis.y, axis.z, axis.w);
}
