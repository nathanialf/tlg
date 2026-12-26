/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array01343a80.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"

/* derived name: a record's direction as it is, or turned about, its w kept (0xa69cc6 to 0xa69cfc,
 * 0xa69d2b to 0xa69d71, 0xa6a4b3 to 0xa6a4e6 and 0xa6a517 to 0xa6a53b) */
static inline Float4A towards(const Float4A &direction, bool asItIs)
{
    return asItIs ? Float4A(direction)
                  : Float4A(-direction.x, -direction.y, -direction.z, direction.w);
}

/* The way along the contacts followed both ways from a place on one of them, a result for each: the
 * contact's own record is made twice, from the place to each of its ends, the two in the order the
 * level direction gives (0xa69f1d to 0xa69f47); one with no length is made again from the contact
 * met beside the place (0xa6a320 to 0xa6a673). Each goes to the records and FUN_00a710f0 follows on
 * from it. A way that closes is put in again and again till it is as long as the contact's first
 * float or has 200 records (0xa6a989 to 0xa6aafc). Where a way that closed has no record this does
 * not end (0xa6ad20) */
// NONMATCHING: a first draft of the whole body
void FUN_00a698e0(Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 number, void *unknown4,
                  const void *unknown5, int index, float distance, Float4A *place, float levelX,
                  float levelZ, const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, int unknown15, int unknown48, int unknown17,
                  const void *unknown18, int unknown50, int unknown54, int unknown60,
                  const Owner05943280 *heap) /* derived name */
{
    const Record01344560 &from = contacts->at(index);
    const Float4A point = pointBy(contact->frame, *place);
    /* the record's two ends in the world and in the contact's frame, taken by the way's number */
    const Vector013685a0 *const ends = &from.unknown0;
    const Vector013685a0 *const ownEnds = &from.unknown50;
    Record01344560 made[2];
    /* for each way: the contact it is on, which of its ends is behind, and the place along it */
    int ids[2];
    int sides[2];
    float alongs[2];
    for (u32 i = 0; i < 2; ++i) {
        Record01344560 &one = made[i];
        one.unknown0 = point;
        one.unknown10 = ends[i];
        one.unknown50 = *place;
        one.unknown60 = ownEnds[i];
        one.unknown70 = from.unknown70;
        one.unknown20 = from.unknown20;
        one.unknown80 = towards(from.unknown80, i != 0);
        one.unknown30 = towards(from.unknown30, i != 0);
        one.unknownb0 = distanceBetween(one.unknown50, one.unknown60);
        boxSecondSegment(one);
        one.unknownb4 = from.unknownb4;
        ids[i] = index;
        sides[i] = 1 - i;
        alongs[i] = distance;
    }
    if (levelZ * from.unknown80.x - levelX * from.unknown80.z < 0.0f) {
        std::swap(made[0], made[1]);
        std::swap(ids[0], ids[1]);
        std::swap(sides[0], sides[1]);
        std::swap(alongs[0], alongs[1]);
    }

    for (u32 i = 0; i < 2; ++i) {
        Record01344560 &one = made[i];
        if (one.unknownb0 != 0.0f)
            continue;
        Found00a6f1b0 found;
        found.index = -1;
        FUN_00a6f1b0(&found, ids[i], sides[i], number, unknown4, unknown5, alongs[i], 0,
                     Float4A(i == 0 ? -1.0f : 1.0f, 0.0f, 0.0f, 1.0f), triangles, contacts, contact,
                     groundMask, 0, 0, heap);
        if (found.index < 0)
            continue;
        const Record01344560 &next = contacts->at(found.index);
        one.unknown0 = found.place;
        one.unknown10 = (&next.unknown0)[found.side];
        one.unknown50 = found.ownPlace;
        one.unknown60 = (&next.unknown50)[found.side];
        one.unknown70 = next.unknown70;
        one.unknown20 = next.unknown20;
        one.unknown80 = towards(next.unknown80, found.side != 0);
        one.unknown30 = towards(next.unknown30, found.side != 0);
        one.unknownb0 = found.length;
        boxSecondSegment(one);
        one.unknownb4 = next.unknownb4;
        ids[i] = found.index;
        sides[i] = (found.side + 1) % 2;
        alongs[i] = found.along;
    }

    const bool drawnOut = unknown15 && unknown48;
    for (u32 i = 0; i < 2; ++i) {
        const Value0134a530 colour(i == 0 ? 0xff00ffff : 0xffffff00, 1.0f);
        const Value0134a530 darkColour(i == 0 ? 0xff008b8b : 0xff808000, 1.0f);
        made[i].color = from.unknownb4 >= 0 ? colour : darkColour;
        const u32 first = records->add(made[i]);
        words->push(ids[i]);
        float length = made[i].unknownb0;
        int closed = 0;
        const Float4A direction(i == 0 ? -1.0f : 1.0f, 0.0f, 0.0f, 1.0f);
        FUN_00a710f0(records, words, &length, &closed, number, unknown4, alongs[i], unknown5, first,
                     ids[i], sides[i], colour, darkColour, direction, triangles, contacts, contact,
                     groundMask, 0, unknown15, unknown17,
                     unknown50 < 0 || i == static_cast<u32>(unknown50) ? unknown18 : 0, unknown54,
                     unknown60, heap);

        if (unknown15 && closed && length < contact->x) {
            const u32 last = records->size() - 1;
            bool full = false;
            while (!full) {
                for (u32 j = first; j <= last; ++j) {
                    if (length >= contact->x || records->size() - first >= 200) {
                        full = true;
                        break;
                    }
                    /* the record is read once more behind its copy's making, in the block it stood
                     * in before that (0xa6a9fc, 0xa6aae0) */
                    const int id = words->at(j);
                    const Record01344560 &one = records->at(j);
                    records->add(one);
                    words->push(id);
                    length += one.unknownb0;
                }
            }
        }

        /* the last record drawn out to the contact's length (0xa6ab33 to 0xa6abe1) */
        const float before = length;
        if (drawnOut) {
            const float rest = contact->x - length;
            Record01344560 &last = records->at(records->size() - 1);
            last.unknown10 = last.unknown10 + last.unknown30 * rest;
            last.unknown60 = last.unknown60 + last.unknown80 * rest;
            last.unknownb0 += rest;
            length = contact->x;
        }

        Record013398d0 result;
        result.unknown0 = 1;
        result.unknown4 = first;
        result.unknown8 = records->size() - first;
        result.unknownc = before;
        result.unknown10 = length;
        result.unknown14 = result.unknown8 == 200; /* 0xa6abff to 0xa6ac09 */
        result.unknown18 = closed;
        results->push(result);
    }
}
