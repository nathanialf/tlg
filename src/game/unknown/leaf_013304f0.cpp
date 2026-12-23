/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_path01405660.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the path's key at a time from 0 to 1. Between two keys the point lies on the line
 * from one to the other; `smooth` puts it on the cubic curve through the keys, whose tangent at a
 * key halves the angle between the two stretches that meet there (at an end of the path it
 * mirrors the other one's), or, where the curve is 1 or more away, 1 from the line towards it.
 * The up vector goes from the first key's to the last one's over the whole path. */
// NONMATCHING: 2381 bytes for 2375, 9/514 in place (round 2330F; 387 of 512 in common with registers and frame offsets
// masked). The first tangent stays in its slot to the call as in the base. Left: the base reads and restores its y and z
// through addresses joined at 0x1330b32 (0x1330abc, 0x1330b2a), here the slot's own; and with a stretch before this one the
// last arm's test asks i + 1 a second time, where the base jumps from 0x1330a0f to 0x1330b22: its test is taken apart by the
// compiler after value numbering has split the edge to the join.
void FUN_013304f0(const Path01405660 *path, Key013304f0 *key, float time,
                  int smooth) /* derived name */
{
    if (!key)
        return;
    const int last = path->keyCount - 1;
    if (last <= 0) {
        key->position = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        key->up = Float4A(0.0f, 1.0f, 0.0f, 1.0f);
        return;
    }
    if (time <= 0.0f) {
        const Key013304f0 &first = path->keys[0];
        key->unknown0 = first.unknown0;
        key->position = first.position;
        key->up = first.up;
        key->endTime = first.endTime;
        return;
    }
    if (time >= 1.0f) {
        const Key013304f0 &end = path->keys[last];
        key->unknown0 = end.unknown0;
        key->position = end.position;
        key->up = end.up;
        key->endTime = end.endTime;
        return;
    }

    float startTime = 0.0f;
    int i;
    for (i = 0; i < last; ++i) {
        const float endTime = path->keys[i].endTime;
        if (time < endTime) {
            const float t = (time - startTime) / (endTime - startTime);
            const Float4A &a = path->keys[i].position;
            const Float4A &b = path->keys[i + 1].position;
            key->position = a * (1.0f - t) + b * t;
            if (smooth) {
                Float4 fromTangent;
                Float4 toTangent;
                Curve00517a50::tangents(path->keys, path->keyCount - 1, i, path->tangentScale,
                                        path->tangentLimit, fromTangent, toTangent);
                Float4 point;
                Float4 tangent;
                Curve00517a50::FUN_00517a50(&point, &tangent, path->keys[i].position,
                                            path->keys[i + 1].position, fromTangent, toTangent, t);
                const Float4A offset(point.x - key->position.x, point.y - key->position.y,
                                     point.z - key->position.z, point.w);
                const float squared = lengthSquared(offset);
                if (squared >= 1.0f) {
                    const float scale = unitScale(squared);
                    key->position = offset * scale + key->position;
                } else {
                    key->position = point;
                }
            }
            break;
        }
        startTime = endTime;
    }
    if (i >= last)
        key->position = path->keys[last].position;

    const Float4A &firstUp = path->keys[0].up;
    const Float4A &lastUp = path->keys[path->keyCount - 1].up;
    key->up = firstUp * (1.0f - time) + lastUp * time;
}
