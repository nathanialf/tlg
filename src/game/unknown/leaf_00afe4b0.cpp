/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016c7d08.h"

/* derived names: whether a camera's segment (the array at +0x48) holds a point: the fraction its
 * query left within [0, 1] and the object it found with its int at +0x30 set (as a part's
 * holdsPoint, tlg_game_part0134af20.h). With `point` given, the point that far along the segment
 * (its end where it holds none) is stored there, moved back toward the segment's start by
 * `distance`. Called 23 times, by the cameras (FUN_0061c4b0, FUN_006373e0) */
int FUN_00afe4b0(const Object016c7d08 *camera, int index, Float4A *point,
                 float distance) /* derived name */
{
    const Member013455b0 &segment = camera->entries48[index];
    const float fraction = segment.record20.unknown10;
    bool found = false;
    if (!(fraction < 0.0f || fraction > 1.0f)) {
        const Holder0134af20 *holder =
            static_cast<const Holder0134af20 *>(segment.record20.unknown78.get());
        found = holder && holder->unknown30 != 0;
    }
    const int holds = found;
    if (point) {
        if (holds)
            *point = Float4A(lerpPoint(segment.rotation0, segment.rotation10, fraction));
        else
            *point = segment.rotation10;
        const Float4A start = segment.rotation0;
        const Float4A &end = segment.rotation10;
        Float4A back(end.x - start.x, end.y - start.y, end.z - start.z, end.w);
        const float lengthSquared = back.x * back.x + back.y * back.y + back.z * back.z;
        const float scale =
            lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        back.x *= distance;
        back.y *= distance;
        back.z *= distance;
        back.x *= scale;
        back.y *= scale;
        back.z *= scale;
        *point = Float4A(point->x - back.x, point->y - back.y, point->z - back.z, point->w);
    }
    return holds;
}
