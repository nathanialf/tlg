/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_object016d0300.h"
#include "tlg_game_readlock.h"

/* derived name: the curve's value at a time, read under its reader count: 0
 * when it holds none; a curve with no keys holds a value per step of its
 * fps, the nearest one given, and its last time is worked out here; one
 * with keys gives the first or the last key's value outside their span, else
 * the blend from the key found by a walk from the one the last reading ended
 * at */
float Object016d0338::FUN_01331a00(float time)
{
    FUN_01331c10(&readers);
    float value = 0.0f;
    if (values.size() != 0) {
        const unsigned keyCount = points.size();
        if (keyCount == 0) {
            maxTime = values.size() / fps;
            const float position = fps * time;
            const float last = values.size() - 1;
            const int index = unsigned(clampTo(position, 0.0f, last) + 0.5f);
            value = values.at(index);
        } else {
            const CurveKey016d0300 *keys = points.begin();
            if (time <= 0.0f || keyCount == 1) {
                value = values.at(keys[0].value);
            } else if (time >= maxTime) {
                value = values.at(keys[keyCount - 1].value);
            } else {
                const CurveKey016d0300 *key = &keys[cursor % keyCount];
                if (time < key->time) {
                    cursor = 0;
                    key = keys;
                }
                const CurveKey016d0300 *end = keys + keyCount;
                const CurveKey016d0300 *next = key + 1;
                while (next < end && time > next->time) {
                    ++cursor;
                    ++next;
                }
                value = blendKeys(next - 1, next, time);
            }
        }
    }
    __sync_fetch_and_sub(&readers.count, 1);
    return value;
}
