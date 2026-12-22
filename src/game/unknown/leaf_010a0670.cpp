/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a value with its y taken from a curve at the position's
 * z: the value copied whole; with no keys nothing more; the first key's
 * value with one key or before the first key's time, the last key's after
 * the last key's time, otherwise the value interpolated linearly between
 * the key before the position and the first key after it. A key is 16
 * bytes, its value at +0x4 and its time at +0xc. Called by FUN_010913b0. */
struct CurveKey010a0670 { /* derived name */
    float unknown0;
    float value; /* +0x4 */
    float unknown8;
    float time; /* +0xc */
};

struct Curve010a0670 {            /* derived name */
    const CurveKey010a0670 *keys; /* +0x0 */
    int count;                    /* +0x8 */
};

// NONMATCHING: 188 = 188 bytes (round 2200D, two compiles); the search is the base's. Left: (1) the
// two early answers: the base has the last key's (0x10a06ab), then the first key's (0x10a06b4), each
// with its own store and return; here the first key's comes first and the last key's jumps into its
// store (BranchFolding's tail merge, cookbook 3657); (2) the key after's value is read first of the
// four (0x10a06fb), here last.
void FUN_010a0670(Float4A *out, const Float4A *value, const Float4 *position,
                  const Curve010a0670 *curve) /* derived name */
{
    *out = *value;
    const int count = curve->count;
    if (count == 0)
        return;
    const CurveKey010a0670 *keys = curve->keys;
    if (count != 1 && position->z >= keys[0].time) {
        if (position->z > keys[count - 1].time) {
            out->y = keys[count - 1].value;
            return;
        }
    } else {
        out->y = keys[0].value;
        return;
    }
    const float t = position->z;
    int i = 0;
    float time;
    for (;;) {
        ++i;
        time = keys[i].time;
        if (i == count - 1 || time > t)
            break;
    }
    const CurveKey010a0670 &before = keys[i - 1];
    const float part = (t - before.time) / (time - before.time);
    out->y = (keys[i].value - before.value) * part + before.value;
}
