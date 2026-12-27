/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2430.h"
#include "tlg_game_object016b2930.h"
#include "tlg_game_request00912740.h"
#include "tlg_math.h"

extern const Float4Data FLOAT4_ZERO; /* derived name: float4_points.cpp */

/* derived name: in state 1, whether the point at +0x50 stands where a ray
 * cast down from it lands (x and z the same), then each ray's weight: the
 * length at +0x24, times what the segment request finds when the point
 * stands, written to weights[i] */
// NONMATCHING: 525 bytes for 525, 98 of 102: the three null tests come members, weights, holder here, whatever
// their order in the text, where the base asks the holder, the weights, then the members (0xa7beca to 0xa7bedf),
// and moves its second and third arguments the other way about (0xa7bec1, 0xa7bec4)
void Object016b2430::FUN_00a7beb0(const Member013455b0 *members, float *weights,
                                  const Object016b2930 *holder)
{
    static_assert(__builtin_offsetof(Object016b2430, unknowne0) == 0xe0 &&
                      __builtin_offsetof(Object016b2430, memberf0) == 0xf0 &&
                      __builtin_offsetof(Object016b2430, member180) == 0x180,
                  "Object016b2430::unknowne0");
    if (!holder || !weights || !members || unknowne8 != 1)
        return;
    unknowne0 = 0;
    Mesh00912740 *mesh = holder->navmesh.get();
    if (mesh) {
        Object0134a810 &down = memberf0;
        _mm_store_ps(&down.unknown10.x, unknown50.vector());
        down.unknown20 = Float4A(0.0f, 10.0f, 0.0f, 1.0f);
        down.unknown30 = 0;
        down.unknown38 = 0;
        down.unknown3c = 0.0f;
        down.unknown40 = 1;
        down.unknown44 = 0;
        reinterpret_cast<Float4A &>(down.hit) = FLOAT4_ZERO; /* one aligned store (0xa7bf63) */
        down.areaId = 0;
        down.vectors.removeAll();
        down.unknown60 = 0;
        FUN_00912740(mesh, &down);
        if (down.unknown44 == 1 && down.hit.x == unknown50.x && down.hit.z == unknown50.z)
            unknowne0 = 1;
    }
    for (unsigned i = 0; i < unknown28; ++i) {
        weights[i] = unknown24;
        if (unknowne0 != 1)
            continue;
        Object016c7368 &segment = member180;
        segment.unknown10 = members[i].rotation0;
        segment.unknown20 = members[i].rotation10;
        segment.unknown30 = 0;
        segment.unknown38 = 0;
        segment.unknown50 = 0;
        segment.unknown54 = 0.0f;
        segment.found = 0;
        segment.hitTime = 0.0f;
        segment.hitNormal.set(0.0f, 0.0f, 0.0f, 0.0f);
        segment.unknown70 = 0;
        segment.unknown90 = 0;
        FUN_00912740(mesh, &segment);
        float found;
        if (segment.found)
            found = segment.hitTime;
        else if (segment.unknown70 && segment.unknown90)
            found = 1.0f;
        else
            found = 0.0f;
        weights[i] *= found;
    }
    unknowne8 = 1;
}
