/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_log.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"

/* derived name: where a segment meets one record: 0x30 bytes (0xa695da to 0xa69623) */
struct Meeting00a69120 { /* field names derived */
    float along;    /* +0x0: the place's own length, negative against the direction (0xa69425) */
    float distance; /* +0x4: from the segment's first end (0xa69476) */
    float ratio;    /* +0x8 */
    Float4A place;  /* +0x10 */
    int against;    /* +0x20: whether the record's level normal is against the direction */
    int index;      /* +0x24 */
};

/* The record that a segment meets first, its place and how far along: the records near the segment are
 * taken from the grid, each asked for a meeting, and the nearest one is kept whose triangle has a bit
 * of the mask. Asked so by `unknown6`, only those behind the nearest record that is turned against the
 * direction count (0xa69670 to 0xa696b6) */
// NONMATCHING: a first draft of the whole body
void FUN_00a69120(int *index, float *distance, Float4A *place, const Float4A &first,
                  const Float4A &second, const Float4A &direction, int unknown6, u32 number,
                  void *unknown8, const Array01343a80<int> *unknown9,
                  const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, const void *unknown14,
                  const Owner05943280 *heap) /* derived name */
{
    float nearest = 1e9f;
    float reached = -1e9f;
    Box00a67e40 box;
    box.minimum = Float4A(1e9f, 1e9f, 1e9f, 1.0f);
    box.maximum = Float4A(-1e9f, -1e9f, -1e9f, 1.0f);
    box.add(first.x, first.y, first.z);
    box.add(second.x, second.y, second.z);

    Array01343a80<int> near(heap);
    FUN_00a70ec0(&near, number, static_cast<Array05943280<u32> *const *>(unknown8),
                 box.minimum.x + contact->x, box.minimum.z + contact->x, box.maximum.x + contact->x,
                 box.maximum.z + contact->x);

    Array01343a80<Meeting00a69120> meetings(heap);
    for (u32 i = 0; i < near.size(); ++i) {
        const int one = near.at(i);
        if (one == -1)
            continue;
        /* the record first, then whether its index is to be left out (0xa6930c ahead of 0xa6930f) */
        const Record01344560 &record = contacts->at(one);
        if (unknown9 && unknown9->contains(one))
            continue;
        Float4A places[2];
        float ratios[2];
        if (!FUN_00a68460(places, ratios, first, second, record.unknown50, record.unknown60))
            continue;
        const Float4A &met = places[1];
        const float length = sqrtf(met.x * met.x + met.y * met.y + met.z * met.z);
        const Vector013685a0 &normal = record.unknown70;
        Meeting00a69120 meeting;
        meeting.along = direction.x * met.x + direction.y * met.y + direction.z * met.z < 0.0f
                            ? -length
                            : length;
        meeting.distance = distanceBetween(met, first);
        meeting.ratio = ratios[1];
        meeting.place = met;
        meeting.against =
            direction.x * normal.x + direction.y * normal.y + direction.z * normal.z < 0.0f;
        meeting.index = one;
        meetings.push(meeting);
    }

    if (unknown6) {
        for (u32 i = 0; i < meetings.size(); ++i) {
            const Meeting00a69120 &meeting = meetings.at(i);
            if (meeting.against && meeting.along >= 0.0f && nearest > meeting.along) {
                nearest = meeting.along;
                reached = meeting.distance;
            }
        }
    }

    /* whether no place was met at all: true ahead of the walk (0xa696b8), false behind it (0xa697ae) */
    const bool isNoneMet = meetings.size() == 0;
    int found = -1;
    float least = 1e9f;
    for (u32 i = 0; i < meetings.size(); ++i) {
        const Meeting00a69120 &meeting = meetings.at(i);
        const int triangleIndex = contacts->at(meeting.index).unknownb4;
        /* the address is made for every index (0xa69727) and kept for one that is not negative
         * (0xa6972b): it is the address that is asked behind them (0xa69736) */
        const Record00220c10 *const address = triangles->begin() + triangleIndex;
        const Record00220c10 *triangle = triangleIndex >= 0 ? address : 0;
        if (meeting.against || (triangle && !(triangle->mark.mask & groundMask)))
            continue;
        if (meeting.distance >= reached && meeting.distance < least) {
            least = meeting.distance;
            found = i;
        }
    }

    if (found >= 0) {
        const Meeting00a69120 &meeting = meetings.at(found);
        *distance = meeting.ratio;
        *place = meeting.place;
        *index = meeting.index;
    } else if (unknown14 && isNoneMet) {
        for (u32 i = 0; i < near.size(); ++i) {
            const Record01344560 &record = contacts->at(near.at(i));
            Float4A places[2];
            float ratios[2];
            if (!FUN_00a68460(places, ratios, first, second, record.unknown50, record.unknown60))
                FUN_00c831d0(unknown14, "intersect ratio = r(%f) s(%f)\n", ratios[0], ratios[1]);
        }
    }
}
