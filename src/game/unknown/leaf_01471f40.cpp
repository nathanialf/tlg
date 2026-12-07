/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016d6730.h"

/* derived names: the point turned by a rotation in place (leaf_0134b990.cpp)
 * and the rotation multiplied on the right by another (leaf_00616e70.cpp) */
struct Quaternion;                                             /* derived name */
Float4A *FUN_0134b990(const Float4 *rotation, Float4A *point); /* derived name */
void FUN_00616e70(Quaternion *q, const Quaternion *r);         /* derived name */

/* derived name: slot 0 of the class whose vtable is at 0x16d6730, its key
 * function: the frame kept at +0x60 (as slot 0 of its base does), then the
 * first list's element `root114` placed on the frame: its position turned by
 * the frame's rotation and moved by the frame's position, its rotation
 * multiplied onto the frame's; the result kept at +0x160 lane by lane and
 * the rotation's x axis at +0x180 */
// NONMATCHING: 352 bytes for 388 (round 1252S, one compile). The base keeps the frame's 32 bytes as one
// value across the first call (`vmovups ymm0, [rsi]` stored to the copy and spilled to a 32-byte aligned
// slot, hence the realigned frame) and takes the position's lanes from it (`vmovd`, `vpextrd`), where this
// build reads them back from the copy: GVN forwards the copy's lanes over FUN_0134b990 only where the call
// is known not to write the copy (its rotation argument readonly and nocapture, its body seen by the link
// without being inlined: the FUN_0134b990 signature OPEN in leaf_0134b990.cpp). Module: FUN_01353470 is
// inlined there (class K). The body is what the link needs: it defines the class's vtable, so the member
// at +0x4a0 of FUN_011cf340 stores one vtable address for both classes (equal in a module of the two).
void Object016d6730::slot0(const Pair014715d0 *frame)
{
    frame60 = *frame;
    Pair014715d0 placed = *frame;
    const Pair014715d0 &root = lists28[0].at(root114);
    Float4A point = reinterpret_cast<const Float4Data &>(root.first);
    FUN_0134b990(reinterpret_cast<const Float4 *>(&placed.second), &point);
    Float4Data &position = reinterpret_cast<Float4Data &>(placed.first);
    position.x += point.x;
    position.y += point.y;
    position.z += point.z;
    FUN_00616e70(reinterpret_cast<Quaternion *>(&placed.second),
                 reinterpret_cast<const Quaternion *>(&root.second));
    setAxis(position160, reinterpret_cast<const AxisValue01353470 &>(placed.first));
    setAxis(rotation170, reinterpret_cast<const AxisValue01353470 &>(placed.second));
    setAxis(axis180, axisX(reinterpret_cast<const Float4A &>(rotation170)));
}
