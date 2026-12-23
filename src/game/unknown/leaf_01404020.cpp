/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4d28.h"
#include "tlg_game_rotation.h"

/* derived names: slot 1 of the vtable at 0x16d5668 (and, the same bytes, of
 * 0x16d65a8: leaf_01470e00.cpp): toLocal over sized keys. From the last key
 * down to the second, the key's frame `index` made relative to the key
 * before it: the position's offset divided lane by lane by the size of the
 * key before (at least VECTOR_EPSILON_VALUE: `vmaxss` against 1e-5),
 * turned back by the parent's rotation (FUN_0135b050 on a copy, read back
 * as four plain floats: `vmovups xmm0, [rax]` at 0x14041a0), the rotation
 * turned by the parent's conjugate; and the key's vector of the set its own
 * size over the same divisors, w 1. Then the first key against frame60, the
 * divisors the ones at +0xd0. Under -fno-strict-aliasing every store may
 * reach the arrays, so each block reads its array again (`mov rax, [r14 +
 * 0x28]` before each) and the three products are made before the three
 * stores. */
void Object016d5668::toLocal(int index)
{
    for (int i = 4; i > 0; --i) {
        const Vec4 &size = vectorsb8.at(i - 1).v;
        const float sx =
            1.0f / (lane(size, 0) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE : lane(size, 0));
        const float sy =
            1.0f / (lane(size, 1) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE : lane(size, 1));
        const float sz =
            1.0f / (lane(size, 2) < VECTOR_EPSILON_VALUE ? VECTOR_EPSILON_VALUE : lane(size, 2));
        const Frame016c1128 &world = frames40.at(i);
        const Frame016c1128 &parent = frames40.at(i - 1);
        sets28.at(i).frames.at(index).unknown0.set(
            world.unknown0.x - parent.unknown0.x, world.unknown0.y - parent.unknown0.y,
            world.unknown0.z - parent.unknown0.z, world.unknown0.w);
        Float4A &offset = sets28.at(i).frames.at(index).unknown0;
        offset.set(offset.x * sx, offset.y * sy, offset.z * sz, offset.w);
        Float4A &turned = sets28.at(i).frames.at(index).unknown0;
        const Quaternion &rotation = frames40.at(i - 1).unknown10;
        Float4A point(turned);
        const Float4Data &back = *FUN_0135b050(&rotation, &point);
        turned = Float4A(back);
        const Float4A &by = frames40.at(i - 1).unknown10.xyzw;
        sets28.at(i).frames.at(index).unknown10.xyzw =
            product(Float4A(-by.x, -by.y, -by.z, by.w), frames40.at(i).unknown10.xyzw);
        Vec4 &vector = vectorSets.at(i).vectors.at(index).v;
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
    const Frame016c1128 &world = frames40.at(0);
    sets28.at(0).frames.at(index).unknown0.set(
        world.unknown0.x - frame60.unknown0.x, world.unknown0.y - frame60.unknown0.y,
        world.unknown0.z - frame60.unknown0.z, world.unknown0.w);
    Float4A &offset = sets28.at(0).frames.at(index).unknown0;
    offset.set(offset.x * sx, offset.y * sy, offset.z * sz, offset.w);
    Float4A &turned = sets28.at(0).frames.at(index).unknown0;
    const Quaternion &rotation = frame60.unknown10;
    Float4A point(turned);
    const Float4Data &back = *FUN_0135b050(&rotation, &point);
    turned = Float4A(back);
    const Float4A &by = frame60.unknown10.xyzw;
    sets28.at(0).frames.at(index).unknown10.xyzw =
        product(Float4A(-by.x, -by.y, -by.z, by.w), frames40.at(0).unknown10.xyzw);
    const Vec4 &own = vectorsb8.at(0).v;
    const float x = sx * lane(own, 0);
    const float y = sy * lane(own, 1);
    const float z = sz * lane(own, 2);
    Vec4 &vector = vectorSets.at(0).vectors.at(index).v;
    lane(vector, 0) = x;
    lane(vector, 1) = y;
    lane(vector, 2) = z;
    lane(vector, 3) = 1.0f;
}
