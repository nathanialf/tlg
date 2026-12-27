/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_axes_data.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"

/* derived name: where the asked contact meets another, 0x60 bytes (0xa6fe5b to 0xa6ff16), sorted by `along`
 * (FUN_00a710d0) */
struct Meeting00a6f1b0 { /* field names derived */
    int index;           /* +0x0: the other contact */
    int known;           /* +0x4: whether a turn kept goes from the asked one to it */
    float along;         /* +0x8: along the asked one, towards its far end */
    int joined;          /* +0xc: whether an end of one is an end of the other */
    float ratios[2];     /* +0x10: along the asked one and along the other, -0.5 to 0.5 */
    /* on each, in the contact's frame (+0x20) and in the world (+0x40): copied one point at a time
     * (0xa70146 to 0xa70192) */
    Vector013685a0 ownPlaces[2];
    Vector013685a0 places[2];
};

/* derived name: a meeting passed over: behind the place the way comes from, or beyond the nearest one
 * (0xa7085c to 0xa70865) */
struct Passed00a6f1b0 { /* field names derived */
    int behind;
    int joined;
    int index;
};

/* derived name: the angle a direction, as it is or turned about, makes with the way back (0xa70743 to
 * 0xa709cf, and 0xa709e0 to 0xa70a7e) */
static inline float angleFrom(const Float4A &from, const Float4Data &direction,
                              bool asItIs) /* derived name */
{
    const Float4A way = asItIs ? Float4A(direction) : -direction;
    const float cosine = -from.x * way.x - from.y * way.y - from.z * way.z;
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
}

/* derived name: whether a direction, as it is or turned about, is against `normal` (0xa70a89 with
 * 0xa70b3a, and 0xa70b89) */
static inline bool isAgainst(const Float4A &normal, const Float4Data &direction,
                             bool asItIs) /* derived name */
{
    const Float4A way = asItIs ? Float4A(direction) : -direction;
    return way.x * normal.x + way.y * normal.y + way.z * normal.z < 0.0f;
}

/* The contact that another one meets first from a place along it on, and which of its two ends the way
 * goes on to: the contacts near the asked one are taken from the grid, each asked for a meeting; the
 * meetings are sorted along the asked one and the nearest is kept that turns to the direction's side.
 * Among those at one place the one is kept that no turn kept knows, then the one of the least turn */
// NONMATCHING: a first draft of the whole body
void FUN_00a6f1b0(Found00a6f1b0 *found, int index, int side, float along, u32 number, void *answer,
                  const Array01343a80<int> *leftOut, const Array01343a80<Array01343a80<int>> *turns,
                  const Float4A &direction, const Array01343a80<Record00220c10> *triangles,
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
                for (u32 j = 0; j < turns->size(); ++j) {
                    const Array01343a80<int> &turn = turns->at(j);
                    const int at = turn.indexOf(index);
                    if (at >= 0 &&
                        turn.at(static_cast<u32>(at) < turn.size() - 1 ? at + 1 : 0) == id) {
                        known = 1;
                        break; /* 0xa6f6a7 */
                    }
                }
            }

            Float4A ownPlaces[2];
            float ratios[2];
            Float4A places[2];
            int joined = 0;
            /* an end of one that is an end of the other (0xa6f7a4 to 0xa6f905) */
            for (int j = 0; j < 4; ++j) {
                const Float4A &askedEnd = asked.ownEnds[j / 2];
                const Float4A &otherEnd = other.ownEnds[j % 2];
                if (askedEnd.x == otherEnd.x && askedEnd.y == otherEnd.y &&
                    askedEnd.z == otherEnd.z) {
                    joined = 1;
                    ratios[0] = j / 2 == 0 ? -0.5f : 0.5f;
                    ratios[1] = j % 2 == 0 ? -0.5f : 0.5f;
                    ownPlaces[0] = askedEnd;
                    ownPlaces[1] = otherEnd;
                    places[0] = asked.ends[j / 2];
                    places[1] = other.ends[j % 2];
                    break;
                }
            }
            if (!joined) {
                if ((unknown13 && asked.unknownb8 == other.unknownb8) ||
                    !FUN_00a68460(ownPlaces, ratios, asked.ownEnds[0], asked.ownEnds[1],
                                  other.ownEnds[0], other.ownEnds[1])) {
                    unmet.push(id);
                    continue;
                }
                places[0] = (asked.ends[1] - asked.ends[0]) * ratios[0] +
                            (asked.ends[1] + asked.ends[0]) * 0.5f;
                places[1] = (other.ends[1] - other.ends[0]) * ratios[1] +
                            (other.ends[1] + other.ends[0]) * 0.5f;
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
            /* moved whole, a point at a time (0xa70146 to 0xa70192) */
            Meeting00a6f1b0 meeting;
            meeting = meetings.at(i);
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
                FUN_00a68460(places, ratios, asked.ownEnds[0], asked.ownEnds[1], other.ownEnds[0],
                             other.ownEnds[1]);
            }

            /* the end to go on to: the way there turns to the direction's side of the triangle, and
             * where the two only cross it does not go against the asked one's normal (0xa7029c to
             * 0xa706bb) */
            const float lengths[2] = {distanceBetween(meeting.ownPlaces[1], other.ownEnds[0]),
                                      distanceBetween(meeting.ownPlaces[1], other.ownEnds[1])};
            int end = -1;
            float length = 0.0f;
            for (int j = 0; j < 2; ++j) {
                if (lengths[j] <= 0.0f)
                    continue;
                /* made here: the direction asked for is read once ahead of the walk (0xa70374 to
                 * 0xa70381), which no call in it could write to */
                const Float4A way = j != 0 ? Float4A(other.unknown80) : -other.unknown80;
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
                /* the end's length is taken with it (0xa70609 for the first one, kept in a register to
                 * its store at 0xa70c40) */
                end = j;
                length = lengths[j];
                break;
            }
            if (end < 0)
                continue;

            if (meeting.along == nearest) {
                /* known where the nearest one is not (0xa706cc to 0xa706e2, asked again at 0xa708c0),
                 * or the other way round (0xa706e8 to 0xa706ed); where neither holds, by the turns
                 * (0xa70be5) */
                const bool isKnown = meeting.known != 0;
                const bool isNearestUnknown = nearestKnown == 0;
                const bool isWorse = isKnown && isNearestUnknown;
                const bool isBetter = !(isKnown || isNearestUnknown);
                const bool isDecided = isWorse || isBetter;
                if (isDecided) {
                    if (isWorse)
                        continue;
                } else {
                    /* the two angles (0xa709cf, 0xa70a7e), then each put in its half of the whole
                     * turn (0xa70a89 to 0xa70be1) */
                    const Float4A &bestWay = path->at(best.index).unknown80;
                    float bestTurn = angleFrom(asked.unknown80, bestWay, best.side != 0);
                    float turn = angleFrom(asked.unknown80, other.unknown80, end != 0);
                    /* both sides are asked (0xa70b92, 0xa70bc7) ahead of both turns (0xa70bd1,
                     * 0xa70bdb) */
                    const bool isBestAgainst = isAgainst(normal, bestWay, best.side != 0);
                    const bool isOtherAgainst = isAgainst(normal, other.unknown80, end != 0);
                    if (isBestAgainst)
                        bestTurn = 6.2831853f - bestTurn;
                    if (isOtherAgainst)
                        turn = 6.2831853f - turn;
                    if (bestTurn <= turn)
                        continue; /* 0xa70be5, 0xa70be9 */
                }
            }
            best.index = meeting.index;
            best.ratio = meeting.ratios[0];
            best.along = meeting.ratios[1];
            best.ownPlaces[0] = meeting.ownPlaces[0];
            best.ownPlaces[1] = meeting.ownPlaces[1];
            best.places[0] = meeting.places[0];
            best.places[1] = meeting.places[1];
            best.side = end;
            best.length = length;
            best.joined = meeting.joined;
            nearest = meeting.along;
            nearestKnown = meeting.known;
        }
    }
    *found = best;
}
