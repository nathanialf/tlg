/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"

/* derived name: where the asked contact meets another, 0x60 bytes (0xa6fe5b to 0xa6ff16), sorted by `along`
 * (FUN_00a710d0) */
struct Meeting00a6f1b0 {  /* field names derived */
    int index;            /* +0x0: the other contact */
    int known;            /* +0x4: whether a turn kept goes from the asked one to it */
    float along;          /* +0x8: along the asked one, towards its far end */
    int joined;           /* +0xc: whether an end of one is an end of the other */
    float ratios[2];      /* +0x10: along the asked one and along the other, -0.5 to 0.5 */
    Float4A ownPlaces[2]; /* +0x20: on each, in the contact's frame */
    Float4A places[2];    /* +0x40: on each, in the world */
};

/* derived name: a meeting passed over: behind the place the way comes from, or beyond the nearest one
 * (0xa7085c to 0xa70865) */
struct Passed00a6f1b0 { /* field names derived */
    int behind;
    int joined;
    int index;
};

/* derived name: the angle a way makes with the way back, from 0 to a whole turn, the second half where it
 * is against `normal` (0xa70966 to 0xa709cf with 0xa70b3a to 0xa70bd5, and 0xa709f4 to 0xa70a7e with
 * 0xa70b89 to 0xa70bdf) */
static inline float turnOf(const Float4A &from, const Float4A &normal,
                           const Float4A &way) /* derived name */
{
    const float cosine = -from.x * way.x - from.y * way.y - from.z * way.z;
    const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
    return way.x * normal.x + way.y * normal.y + way.z * normal.z < 0.0f ? 6.2831853f - angle
                                                                         : angle;
}

/* The contact that another one meets first from a place along it on, and which of its two ends the way
 * goes on to: the contacts near the asked one are taken from the grid, each asked for a meeting; the
 * meetings are sorted along the asked one and the nearest is kept that turns to the direction's side.
 * Among those at one place the one is kept that no turn kept knows, then the one of the least turn */
// NONMATCHING: a first draft of the whole body
void FUN_00a6f1b0(Found00a6f1b0 *found, int index, int side, u32 number, void *answer,
                  const Array01343a80<int> *leftOut, float along,
                  const Array01343a80<Array01343a80<int>> *turns, const Float4A &direction,
                  const Array01343a80<Record00220c10> *triangles,
                  const Array01343a80<Record01344560> *path, const Record0020c3c0 *contact,
                  int groundMask, int unknown13, const void *unknown14,
                  const Owner05943280 *heap) /* derived name */
{
    Array01343a80<Meeting00a6f1b0> meetings(heap);
    Array01343a80<int> unmet(heap);
    Array01343a80<Passed00a6f1b0> passed(heap);
    Array01343a80<int> skipped(heap);
    Found00a6f1b0 best;
    {
        const Record01344560 &asked = path->at(index);
        const Float4A normal = asked.unknown70;
        Array01343a80<int> near(heap);
        FUN_00a70ec0(&near, number, static_cast<Array05943280<u32> *const *>(answer),
                     asked.unknown90.x + contact->x, asked.unknown90.z + contact->x,
                     asked.unknowna0.x + contact->x, asked.unknowna0.z + contact->x);
        if (side != 0)
            along = -along;

        for (u32 i = 0; i < near.size(); ++i) {
            const int id = near.at(i);
            const Record01344560 &other = path->at(id);
            const Record00220c10 *triangle =
                other.unknownb4 < 0 ? 0 : &triangles->at(other.unknownb4);
            if (id == index || (leftOut && leftOut->contains(id)) ||
                (triangle && !(triangle->mark.mask & groundMask))) {
                skipped.push(id);
                continue;
            }

            /* whether one of the turns kept goes from the asked one to this one (0xa6f601 to 0xa6f6b8) */
            int known = 0;
            if (turns) {
                for (u32 j = 0; j < turns->size() && !known; ++j) {
                    const Array01343a80<int> &turn = turns->at(j);
                    const int at = turn.indexOf(index);
                    if (at >= 0 &&
                        turn.at(static_cast<u32>(at) < turn.size() - 1 ? at + 1 : 0) == id)
                        known = 1;
                }
            }

            Float4A ownPlaces[2];
            float ratios[2];
            Float4A places[2];
            int joined = 0;
            /* an end of one that is an end of the other (0xa6f7a4 to 0xa6f905) */
            for (int j = 0; j < 4; ++j) {
                const Vector013685a0 &askedEnd = (&asked.unknown50)[j / 2];
                const Vector013685a0 &otherEnd = (&other.unknown50)[j % 2];
                if (askedEnd.x == otherEnd.x && askedEnd.y == otherEnd.y &&
                    askedEnd.z == otherEnd.z) {
                    joined = 1;
                    ratios[0] = j / 2 == 0 ? -0.5f : 0.5f;
                    ratios[1] = j % 2 == 0 ? -0.5f : 0.5f;
                    ownPlaces[0] = askedEnd;
                    ownPlaces[1] = otherEnd;
                    places[0] = (&asked.unknown0)[j / 2];
                    places[1] = (&other.unknown0)[j % 2];
                    break;
                }
            }
            if (!joined) {
                if ((unknown13 && asked.unknownb8 == other.unknownb8) ||
                    !FUN_00a68460(ownPlaces, ratios, asked.unknown50, asked.unknown60,
                                  other.unknown50, other.unknown60)) {
                    unmet.push(id);
                    continue;
                }
                places[0] = (asked.unknown10 - asked.unknown0) * ratios[0] +
                            (asked.unknown10 + asked.unknown0) * 0.5f;
                places[1] = (other.unknown10 - other.unknown0) * ratios[1] +
                            (other.unknown10 + other.unknown0) * 0.5f;
            }

            Meeting00a6f1b0 meeting;
            meeting.index = id;
            meeting.known = known;
            meeting.along = side != 0 ? -ratios[0] : ratios[0];
            meeting.joined = joined;
            meeting.ratios[0] = ratios[0];
            meeting.ratios[1] = ratios[1];
            meeting.ownPlaces[0] = ownPlaces[0];
            meeting.ownPlaces[1] = ownPlaces[1];
            meeting.places[0] = places[0];
            meeting.places[1] = places[1];
            meetings.pushOwned(meeting);
        }

        if (meetings.size() > 1)
            qsort(meetings.begin(), meetings.size(), sizeof(Meeting00a6f1b0), FUN_00a710d0);

        best.index = -1;
        best.side = -1;
        best.length = 1e9f;
        best.joined = 0;
        float nearest = 1e9f;
        int nearestKnown = 0;
        for (u32 i = 0; i < meetings.size(); ++i) {
            const Meeting00a6f1b0 meeting = meetings.at(i);
            if (meeting.along < along || meeting.along > nearest) {
                Passed00a6f1b0 one;
                one.behind = meeting.along <= along;
                one.joined = meeting.joined;
                one.index = meeting.index;
                passed.push(one);
                continue;
            }
            const Record01344560 &other = path->at(meeting.index);
            if (unknown14 && !meeting.joined) {
                Float4A places[2];
                float ratios[2];
                FUN_00a68460(places, ratios, asked.unknown50, asked.unknown60, other.unknown50,
                             other.unknown60);
            }

            /* the end to go on to: the way there turns to the direction's side of the triangle, and
             * where the two only cross it does not go against the asked one's normal (0xa7029c to
             * 0xa706bb) */
            const float lengths[2] = {distanceBetween(meeting.ownPlaces[1], other.unknown50),
                                      distanceBetween(meeting.ownPlaces[1], other.unknown60)};
            int end = -1;
            for (int j = 0; j < 2; ++j) {
                if (lengths[j] <= 0.0f)
                    continue;
                const Float4A way = towards(other.unknown80, j != 0);
                const Float4A &up = other.unknown70;
                if ((direction.y * way.z - direction.z * way.y) * up.x +
                        (direction.z * way.x - direction.x * way.z) * up.y +
                        (direction.x * way.y - direction.y * way.x) * up.z <=
                    0.0f)
                    continue;
                if (!meeting.joined &&
                    (meeting.known ||
                     way.x * normal.x + way.y * normal.y + way.z * normal.z < 0.0f))
                    continue;
                end = j;
                break;
            }
            if (end < 0)
                continue;

            if (meeting.along == nearest) {
                if (meeting.known && !nearestKnown)
                    continue;
                if ((meeting.known != 0) == (nearestKnown != 0)) {
                    const Float4A bestWay = towards(path->at(best.index).unknown80, best.side != 0);
                    const Float4A way = towards(other.unknown80, end != 0);
                    if (turnOf(asked.unknown80, normal, bestWay) <=
                        turnOf(asked.unknown80, normal, way))
                        continue;
                }
            }
            best.index = meeting.index;
            best.ratio = meeting.ratios[0];
            best.along = meeting.ratios[1];
            best.ownEnd = meeting.ownPlaces[0];
            best.ownPlace = meeting.ownPlaces[1];
            best.end = meeting.places[0];
            best.place = meeting.places[1];
            best.side = end;
            best.length = lengths[end];
            best.joined = meeting.joined;
            nearest = meeting.along;
            nearestKnown = meeting.known;
        }
    }
    *found = best;
}
