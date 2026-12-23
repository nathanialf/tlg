/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_path01405660.h"
#include "tlg_game_stretch013304f0.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the path's key at a time from 0 to 1. Between two keys the point lies on the line
 * from one to the other; `smooth` puts it on the cubic curve through the keys, whose tangent at a
 * key halves the angle between the two stretches that meet there (at an end of the path it
 * mirrors the other one's), or, where the curve is 1 or more away, 1 from the line towards it.
 * The up vector goes from the first key's to the last one's over the whole path. The stretch's index is
 * unsigned (INFERRED) and compared as a signed number: the loop counts in 32 bits (0x13305a2) though the keys are read by
 * a 64-bit offset, whose next key needs no sign of its own (0x133056b, 0x1330650); `last` is a signed index
 * (0x13305a7, 0x1330602). */
// NONMATCHING: 2344 bytes for 2375 (round 2344F; 488 of 512 in common with registers and frame offsets masked). From the
// tangents' scaling to the end the instructions are the base's (0x1330b4d on) but for what the first tangent's slot and the
// registers give. Left: the base copies the first tangent's y and z whole and puts them back through joined addresses
// (0x1330b3b, 0x1330b3d, 0x1330c9b, 0x1330c9d), here by the slot's own. Shown with hand-made IR (round 2338F, over an earlier
// text): with the slot read once as four floats InstCombine makes it a <4 x float>, whose lanes need no cast, and the
// addresses, the last arm's jump and the restores are the base's. The statement that makes that access is not found. The
// loop's index is counted ahead of the three offsets (0x1330554, 0x1330591), here behind them: loop strength reduction
// makes them in the order of the counter's uses, and the shifts of i + 2 and i - 1 come ahead of the 32-bit ones here.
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
    u32 i;
    for (i = 0; static_cast<int>(i) < last; ++i) {
        const float endTime = path->keys[i].endTime;
        if (time < endTime) {
            const float t = (time - startTime) / (endTime - startTime);
            const Float4A &a = path->keys[i].position;
            const Float4A &b = path->keys[i + 1].position;
            key->position = a * (1.0f - t) + b * t;
            if (smooth) {
                Float4 fromTangent;
                Float4 toTangent;
                Stretch013304f0::tangents(path->keys, path->keyCount - 1, i, path->tangentScale,
                                          path->tangentLimit, fromTangent, toTangent);
                Float4A point; /* taken whole by one aligned move (0x1330d35, 0x1330d43) */
                Float4 tangent;
                Curve00517a50::FUN_00517a50(&point.unaligned(), &tangent, path->keys[i].position,
                                            path->keys[i + 1].position, fromTangent, toTangent, t);
                const Float4A offset = point - key->position;
                const float squared = lengthSquared(offset);
                if (squared >= 1.0f) {
                    const float scale = unitScale(squared);
                    /* the sum lane by lane: the step stands on the left in x and on the right in y and z (0x1330d93,
                     * 0x1330d98, 0x1330d9c), where a sum of two whole vectors turns the three alike */
                    const Float4A step = offset * scale; /* derived name */
                    key->position = Float4A(step.x + key->position.x, step.y + key->position.y,
                                            step.z + key->position.z, step.w);
                } else {
                    key->position = point;
                }
            }
            break;
        }
        startTime = endTime;
    }
    if (static_cast<int>(i) >= last)
        key->position = path->keys[last].position;

    const Float4A &firstUp = path->keys[0].up;
    /* counted again (0x1330db6); a signed index (0x1330dde) */
    const int lastKey = path->keyCount - 1;
    const Float4A &lastUp = path->keys[lastKey].up;
    key->up = firstUp * (1.0f - time) + lastUp * time;
}
