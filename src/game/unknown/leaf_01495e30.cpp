/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4d28.h" /* FUN_0135b050 */
#include "tlg_game_object016d7eb0.h"
#include "tlg_game_rotation.h"

/* derived names: slot 1 of the vtable at 0x16d7e68: Object016d5668::toLocal
 * (leaf_01404020.cpp) over this class's keys, the same bytes */
void Object016d7e68::toLocal(int index)
{
    for (int i = 4; i > 0; --i) {
        const Vec4 &size = vectorsb8.at(i - 1).v;
        const float sx =
            1.0f / (lane(size, 0) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE : lane(size, 0));
        const float sy =
            1.0f / (lane(size, 1) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE : lane(size, 1));
        const float sz =
            1.0f / (lane(size, 2) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE : lane(size, 2));
        const Frame016c1128 &world = pairs40.at(i);
        const Frame016c1128 &parent = pairs40.at(i - 1);
        lists28.at(i).at(index).unknown0.set(
            world.unknown0.x - parent.unknown0.x, world.unknown0.y - parent.unknown0.y,
            world.unknown0.z - parent.unknown0.z, world.unknown0.w);
        Float4A &offset = lists28.at(i).at(index).unknown0;
        offset.set(offset.x * sx, offset.y * sy, offset.z * sz, offset.w);
        Float4A &turned = lists28.at(i).at(index).unknown0;
        const Quaternion &rotation = pairs40.at(i - 1).unknown10;
        Float4A point(turned);
        const Float4Data &back = *FUN_0135b050(&rotation, &point);
        turned = Float4A(back);
        const Float4A &by = pairs40.at(i - 1).unknown10.xyzw;
        lists28.at(i).at(index).unknown10.xyzw =
            product(Float4A(-by.x, -by.y, -by.z, by.w), pairs40.at(i).unknown10.xyzw);
        Vec4 &vector = listsa0.at(i).at(index).v;
        const Vec4 &own = vectorsb8.at(i).v;
        const float x = sx * lane(own, 0);
        const float y = sy * lane(own, 1);
        const float z = sz * lane(own, 2);
        lane(vector, 0) = x;
        lane(vector, 1) = y;
        lane(vector, 2) = z;
        lane(vector, 3) = 1.0f;
    }
    const float sx = 1.0f / (lane(unknownd0, 0) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE
                                                                       : lane(unknownd0, 0));
    const float sy = 1.0f / (lane(unknownd0, 1) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE
                                                                       : lane(unknownd0, 1));
    const float sz = 1.0f / (lane(unknownd0, 2) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE
                                                                       : lane(unknownd0, 2));
    const Frame016c1128 &world = pairs40.at(0);
    lists28.at(0).at(index).unknown0.set(world.unknown0.x - frame60.unknown0.x,
                                         world.unknown0.y - frame60.unknown0.y,
                                         world.unknown0.z - frame60.unknown0.z, world.unknown0.w);
    Float4A &offset = lists28.at(0).at(index).unknown0;
    offset.set(offset.x * sx, offset.y * sy, offset.z * sz, offset.w);
    Float4A &turned = lists28.at(0).at(index).unknown0;
    const Quaternion &rotation = frame60.unknown10;
    Float4A point(turned);
    const Float4Data &back = *FUN_0135b050(&rotation, &point);
    turned = Float4A(back);
    const Float4A &by = frame60.unknown10.xyzw;
    lists28.at(0).at(index).unknown10.xyzw =
        product(Float4A(-by.x, -by.y, -by.z, by.w), pairs40.at(0).unknown10.xyzw);
    const Vec4 &own = vectorsb8.at(0).v;
    const float x = sx * lane(own, 0);
    const float y = sy * lane(own, 1);
    const float z = sz * lane(own, 2);
    Vec4 &vector = listsa0.at(0).at(index).v;
    lane(vector, 0) = x;
    lane(vector, 1) = y;
    lane(vector, 2) = z;
    lane(vector, 3) = 1.0f;
}
