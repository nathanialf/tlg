/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"

/* The path followed both ways from a place on one of its records, till the records put in are as long
 * as the contact's first float or are 200 (0xa6e7f7 to 0xa6e818, 0xa6eb2e to 0xa6eb4f), and a result
 * put in for each way. The place's own record is made twice first, one toward each of its ends
 * (0xa6e310 to 0xa6e5ea). A path that is closed is followed over its end (0xa6e7a8, 0xa6eb10).
 * It stands apart from the records' constructor (func_00a682a0.cpp): VECTOR_W is read again for
 * the second record's last two points (0xa6e1f6, 0xa6e1fd). Both colours are the way's, the darker
 * one for a record with no triangle (0xa6e683, 0xa6ea1d, 0xa6ed5b) */
// NONMATCHING: the place's sums (0xa6e07a, 0xa6e20a), the second record's box (0xa6e183), the colour's
// choice (0xa6e686) and registers
void FUN_00a6dff0(Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, int index, const Float4A *place,
                  int whole, Array01343a80<Record01344560> *path, const Record0020c3c0 *contact,
                  int unknown48) /* derived name */
{
    const Record01344560 &from = path->at(index);
    /* the record's two ends in the contact's frame and in its own, taken by the way's number
     * (0xa6e348 and 0xa6e367, 16 bytes back a turn: 0xa6e4aa) */
    const Vector013685a0 *const ends = &from.unknown0;
    const Vector013685a0 *const ownEnds = &from.unknown50;
    Record01344560 made[2];
    for (int i = 0; i < 2; ++i) {
        Record01344560 &one = made[i];
        one.unknown0 = pointBy(contact->frame, *place);
        one.unknown10 = ends[1 - i];
        one.unknown50 = *place;
        one.unknown60 = ownEnds[1 - i];
        one.unknown70 = from.unknown70;
        one.unknown20 = from.unknown20;
        /* the second way's directions are turned about. The +0x30 one is set twice (0xa6e398 to
         * 0xa6e3da and 0xa6e45b to 0xa6e4ae) */
        one.unknown30 = i == 1 ? Float4A(-from.unknown30.x, -from.unknown30.y, -from.unknown30.z,
                                         from.unknown30.w)
                               : Float4A(from.unknown30);
        one.unknown80 = i == 1 ? Float4A(-from.unknown80.x, -from.unknown80.y, -from.unknown80.z,
                                         from.unknown80.w)
                               : Float4A(from.unknown80);
        one.unknown30 = i == 1 ? Float4A(-from.unknown30.x, -from.unknown30.y, -from.unknown30.z,
                                         from.unknown30.w)
                               : Float4A(from.unknown30);
        one.unknownb0 = distanceBetween(one.unknown50, one.unknown60);
        boxSecondSegment(one);
        one.unknownb4 = from.unknownb4;
    }

    for (int i = 0; i < 2; ++i) {
        const Value0134a530 colour(i == 0 ? 0xff00ffff : 0xffffff00, 1.0f);
        const Value0134a530 darkColour(i == 0 ? 0xff008b8b : 0xff808000, 1.0f);
        made[i].color = from.unknownb4 < 0 ? darkColour : colour;
        const u32 first = records->add(made[i]);
        words->push(index);
        float length = made[i].unknownb0;
        if (i == 0) {
            /* the first step's compare is signed (0xa6e7b5), the others' not (0xa6e7ec) */
            u32 next = index + 1 < (int)path->size() ? index + 1 : (whole ? 0 : path->size());
            while (next < path->size() && length < contact->x && records->size() - first < 200) {
                const Record01344560 &one = path->at(next);
                Record01344560 added(one);
                added.color = one.unknownb4 < 0 ? darkColour : colour;
                records->add(added);
                words->push(next);
                length += one.unknownb0;
                next = next + 1 < path->size() ? next + 1 : (whole ? 0 : path->size());
            }
        } else {
            int next = index > 0 ? index - 1 : (whole ? path->size() - 1 : -1);
            while (next >= 0 && length < contact->x && records->size() - first < 200) {
                const Record01344560 &one = path->at(next);
                Record01344560 added(one);
                added.color = one.unknownb4 < 0 ? darkColour : colour;
                /* its directions are turned about (0xa6ed7f to 0xa6ed8d, 0xa6edf4 to 0xa6edfc), then its
                 * ends change places (0xa6ed9a to 0xa6ee80) */
                added.unknown30 = Float4A(-added.unknown30.x, -added.unknown30.y,
                                          -added.unknown30.z, added.unknown30.w);
                added.unknown80 = Float4A(-added.unknown80.x, -added.unknown80.y,
                                          -added.unknown80.z, added.unknown80.w);
                const Float4A start(added.unknown10);
                const Float4A end(added.unknown0);
                added.unknown0 = start;
                added.unknown10 = end;
                const Float4A ownStart(added.unknown60);
                const Float4A ownEnd(added.unknown50);
                added.unknown50 = ownStart;
                added.unknown60 = ownEnd;
                records->add(added);
                words->push(next);
                length += one.unknownb0;
                next = next > 0 ? next - 1 : (whole ? path->size() - 1 : -1);
            }
        }

        /* the last record drawn out to the contact's length (0xa6ef5e to 0xa6f000) */
        float reached = length;
        if (unknown48) {
            reached = contact->x;
            const float rest = reached - length;
            Record01344560 &last = records->at(records->size() - 1);
            last.unknown10 = last.unknown10 + last.unknown30 * rest;
            last.unknown60 = last.unknown60 + last.unknown80 * rest;
            last.unknownb0 += rest;
        }

        Record013398d0 result;
        result.unknown0 = 1;
        result.unknown4 = first;
        result.unknown8 = records->size() - first;
        result.unknownc = length;
        result.unknown10 = reached;
        result.unknown14 = result.unknown8 == 200; /* 0xa6f01e to 0xa6f027 */
        results->push(result);
    }
}
