/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016ab1d8.h"

// NONMATCHING: 153 of 166 in place, the base's size; left: r15d cleared at
// 0x519bda in the base, ahead of the two lengths' bounds, r14d behind the count's
// conversion here, and r14 and r15 exchanged from there on.
/* derived name: the path made again from `count` points taken at even steps
 * along another one, `shift` ahead of its current point, over no more than
 * ten ahead and behind (0x519bec); then each point too short to have a
 * direction takes the last one's before it, the first BaseDir. Its caller is
 * FUN_010913b0 (twice). */
void FUN_00519b10(Object016ab1d8 *path, Object016ab1d8 *other, float shift, int count,
                  const int &mode)
{
    Array01343a80<Float4A> buffer;
    const PathLengths lengths = other->shiftedLengths(shift);
    const float front = std::min(lengths.front, 10.0f);
    const float back = std::min(lengths.back, 10.0f);
    int backCount, frontCount;
    pointCounts(back, front, count, backCount, frontCount);
    buffer.resize(backCount + frontCount);
    const int current =
        FUN_00517520(buffer.begin(), other, frontCount, backCount, shift, front, back);
    const Float4A offset(0.0f, 0.0f, 0.0f, 0.0f);
    if (buffer.size())
        FUN_00516950(path, buffer.begin(), buffer.size(), current, offset, 0, mode);
    Float4 last(path->BaseDir);
    for (PathPoint0051b980 *point = path->head280; point;
         point = static_cast<PathPoint0051b980 *>(point->next0)) {
        const Float4A &direction = point->direction30;
        if (direction.x * direction.x + direction.y * direction.y + direction.z * direction.z <
            1e-5f)
            point->direction30 = last;
        else
            last = point->direction30;
    }
}
