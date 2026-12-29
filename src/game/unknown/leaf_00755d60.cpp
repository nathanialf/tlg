/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00774560.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_point007560c0.h"

/* the heading of a direction in a rotation's frame (func_007606f0.cpp) */
float FUN_0075cee0(const Float4A &rotation, const Float4A &direction); /* derived name */

/* derived names: a record of the part taken as the tracked one, for a place on it: the place, the
 * record's nearer end and its farther one kept; the origin's distance from the place, whole and
 * level (the level one also with the side the record's direction gives it, 0x756051), and the
 * place's height over the point; the record's flags and index; how far the place is from the
 * nearer end as a share of half the record's length, at most the part's limit (0x755f42); the
 * record's direction in the turn's frame, and the length. */
// NONMATCHING: 33 of 202 instructions, 846 bytes of 850, in a mini of 20 units; 32 of 202 and
// 848 bytes in an earlier one of 17. The nearer end is taken by two copies in one arm and ten in
// the other in the base (0x755e41 to 0x755e63); here the first arm holds the greater part.
void FUN_00755d60(Part00799560 *part, TrackerC00799560 *tracker, int index,
                  PathPoint00b0bbf0 *record, const Float4A &place, const Float4A &turn,
                  const Float4A &point, const Float4A &origin) /* derived name */
{
    const Float4 position(record->position.unaligned());
    const Float4 end(record->end.unaligned());
    Float4 nearEnd;
    Float4 farEnd;
    if (distance(end, place.x, place.y, place.z) < distance(position, place.x, place.y, place.z)) {
        nearEnd = end;
        farEnd = position;
    } else {
        nearEnd = position;
        farEnd = end;
    }
    const float length = distance(farEnd, nearEnd.x, nearEnd.y, nearEnd.z);
    const float away = distance(place.unaligned(), nearEnd.x, nearEnd.y, nearEnd.z);
    const float reach = length * 0.5f < part->unknown5c ? length * 0.5f : part->unknown5c;
    float share = (away < reach ? away : reach) / reach;
    share = share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);

    const float x = origin.x - place.x;
    const float y = origin.y - place.y;
    const float z = origin.z - place.z;
    const float squared = x * x + y * y + z * z;
    const float whole = sqrtf(squared);
    const float level = sqrtf(x * x + z * z);
    const float inverse = squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / whole : 0.0f;
    const Float4A &direction = record->direction;
    const float side =
        x * inverse * direction.x + y * inverse * direction.y + z * inverse * direction.z;

    tracker->unknown0 = place;
    tracker->unknown10 = nearEnd;
    tracker->unknown20 = farEnd;
    tracker->values.unknown34 = whole;
    tracker->values.unknown38 = side >= 0.0f ? level : -level;
    tracker->values.unknown3c = level;
    tracker->values.unknown40 = place.y - point.y;
    tracker->values.isSet = 1;
    tracker->values.unknown44 = record->flags;
    tracker->values.index = index;
    tracker->values.unknown4c = share;
    tracker->values.unknown50 = FUN_0075cee0(turn, direction);
    tracker->values.unknown54 = length;
}
