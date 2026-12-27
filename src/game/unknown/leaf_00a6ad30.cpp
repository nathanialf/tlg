/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_unitdirection.h"

/* derived name: a word of the task's, handed on only for the one stage that the task's level names, and
 * where it is there (five times ahead of 0xa6b06d, five ahead of 0xa6b925; 0xa6b9e1 to 0xa6b9fa,
 * 0xa6bceb to 0xa6bcf2, 0xa6c1ea to 0xa6c216, 0xa6c2ad to 0xa6c2ce) */
static inline const void *shownAt(const void *shown, int level, int stage)
{
    return shown && level == stage ? shown : 0;
}

/* The paths beside the ones found, one stage a call: the results joined to one path, that path moved a
 * step along its records' level normals (FUN_00a72830) and put behind the caller's; then, two steps on,
 * the contacts looked for between the place and there. Where one is met it is followed both ways
 * (FUN_00a698e0) and this function begins again from it (0xa6beaa). Where none is, the moved path is
 * followed itself, and each record of it asked for a contact it meets, the first of each result
 * followed the same way (0xa6c838) */
// NONMATCHING: a first draft of the whole body. The two lists of ints put in are copies made on the
// heap whole (0xa6b078 to 0xa6b155, 0xa6b1a5 to 0xa6b1eb): the array has no such constructor yet
void FUN_00a6ad30(Array01343a80<Record01344560> *unknown0, Array01343a80<int> *unknown1,
                  Array01343a80<Record01344560> *unknown2, Array01343a80<int> *unknown3,
                  Array01343a80<Record01344560> *unknown4, Array01343a80<int> *unknown5,
                  float distance, float unknown44, Array01343a80<int> *unknown8, int *count,
                  Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 number, void *answer,
                  u32 resultsBefore, Float4A *place, const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, const void *extra18, const void *extra20, const void *extra48,
                  int unknown50, int unknown54, int unknown60, int unknown64,
                  Owner05943280 *heap) /* derived name */
{
    /* the results so far joined to one path (0xa6ae0c) */
    Array01343a80<Record01344560> joined(heap);
    int whole = 0;
    int last = -1;
    FUN_00a6ce30(&joined, &whole, &last, records, words, results, resultsBefore, heap);

    /* that path a step on (0xa6b06d) */
    Array01343a80<Record01344560> nextRecords(heap);
    Array01343a80<Record01344560> nextPath(heap);
    Array01343a80<int> nextInts(heap);
    Array01343a80<int> nextPathInts(heap);
    float nextOffset = distance;
    Float4A nextPoint(*place);
    int nextIndex = -1;
    FUN_00a72830(nextRecords, &nextInts, nextPath, &nextPathInts, &whole, &nextOffset, unknown44,
                 &nextPoint, &nextIndex, &joined, last, number, triangles, contact, groundMask,
                 *count, shownAt(extra18, unknown64, 1), shownAt(extra18, unknown64, 2),
                 shownAt(extra20, unknown64, 1), shownAt(extra20, unknown64, 2),
                 shownAt(extra20, unknown64, 3), extra48, unknown54, unknown60, heap);
    ++*count;

    /* the caller's six arrays, the indices counted from what each held before (0xa6b160, 0xa6b20b,
     * 0xa6b239) */
    {
        Array01343a80<int> ints(heap);
        ints.append(nextInts);
        for (u32 i = 0; i < ints.size(); ++i)
            ints.at(i) += unknown0->size();
        Array01343a80<int> pathInts(heap);
        pathInts.append(nextPathInts);
        for (u32 i = 0; i < pathInts.size(); ++i)
            if (pathInts.at(i) >= 0)
                pathInts.at(i) += unknown4->size();
        const int before = last >= 0 ? unknown4->size() : 0;
        unknown0->append(nextRecords);
        unknown1->append(ints);
        unknown2->append(nextPath);
        unknown3->append(pathInts);
        unknown4->append(joined);
        unknown5->push(last + before);
        unknown8->append(*words);
    }

    /* the path two steps on (0xa6b925) */
    Array01343a80<Record01344560> farRecords(heap);
    Array01343a80<Record01344560> farPath(heap);
    Array01343a80<int> farInts(heap);
    Array01343a80<int> farPathInts(heap);
    float farOffset = distance;
    Float4A farPoint(*place);
    int farIndex = -1;
    FUN_00a72830(farRecords, &farInts, farPath, &farPathInts, &whole, &farOffset, unknown44 * 2.0f,
                 &farPoint, &farIndex, &joined, last, number, triangles, contact, groundMask, 0,
                 shownAt(extra18, unknown64, 4), shownAt(extra18, unknown64, 5),
                 shownAt(extra20, unknown64, 4), shownAt(extra20, unknown64, 5),
                 shownAt(extra20, unknown64, 6), extra48, unknown54, unknown60, heap);

    /* a contact between the place and there (0xa6ba83) */
    int hit = -1;
    if (farIndex >= 0) {
        const Float4A direction = unitDirection(farPoint - *place);
        float hitDistance;
        Float4A hitPlace;
        FUN_00a69120(&hit, &hitDistance, &hitPlace, *place, farPoint,
                     Float4A(-direction.x, -direction.y, -direction.z, direction.w), 0, number,
                     answer, unknown8, triangles, contacts, contact, groundMask,
                     shownAt(extra20, unknown64, 8), heap);
        if (hit >= 0) {
            Array01343a80<Record01344560> hitRecords(200, heap);
            hitRecords.makeBlock();
            Array01343a80<int> hitWords(200, heap);
            hitWords.makeBlock();
            Array01343a80<Record013398d0> hitResults(2, heap);
            hitResults.makeBlock();
            FUN_00a698e0(&hitRecords, &hitWords, &hitResults, number, answer, unknown8, hit,
                         hitDistance, &hitPlace, -contacts->at(hit).unknown70.x,
                         -contacts->at(hit).unknown70.z, triangles, contacts, contact, groundMask,
                         0, 0, 0, shownAt(extra20, unknown64, 0), unknown50, unknown54, unknown60,
                         heap);
            FUN_00a6ad30(unknown0, unknown1, unknown2, unknown3, unknown4, unknown5, hitDistance,
                         unknown44, unknown8, count, &hitRecords, &hitWords, &hitResults, number,
                         answer, 0, &hitPlace, triangles, contacts, contact, groundMask, extra18,
                         extra20, extra48, unknown50, unknown54, unknown60, unknown64, heap);
        }
    }

    if (farIndex >= 0 && hit < 0) {
        /* none: the far path followed on a grid of its own (0xa6bf97, 0xa6c292) */
        Cell0021f190 **const cells = FUN_00a68d00(number, &farRecords, contact, heap);
        Array01343a80<Record01344560> nearRecords(200, heap);
        nearRecords.makeBlock();
        Array01343a80<int> nearWords(200, heap);
        nearWords.makeBlock();
        Array01343a80<Record013398d0> nearResults(2, heap);
        nearResults.makeBlock();
        FUN_00a698e0(&nearRecords, &nearWords, &nearResults, number, cells, 0, farIndex, farOffset,
                     &farPoint, -farRecords.at(farIndex).unknown70.x,
                     -farRecords.at(farIndex).unknown70.z, triangles, &farRecords, contact,
                     groundMask, 0, 0, 1, shownAt(extra20, unknown64, 7), unknown50, unknown54,
                     unknown60, heap);

        /* the first contact each result's records meet, followed as above (0xa6c2e0 to 0xa6c90f) */
        for (u32 i = 0; i < nearResults.size(); ++i) {
            const Record013398d0 &result = nearResults.at(i);
            for (u32 j = 0; j < static_cast<u32>(result.unknown8); ++j) {
                const Record01344560 &one = nearRecords.at(result.unknown4 + j);
                int met = -1;
                float metDistance;
                Float4A metPlace;
                FUN_00a69120(
                    &met, &metDistance, &metPlace, one.ownEnds[0], one.ownEnds[1],
                    Float4A(-one.unknown80.x, -one.unknown80.y, -one.unknown80.z, one.unknown80.w),
                    0, number, answer, unknown8, triangles, contacts, contact, groundMask,
                    shownAt(extra20, unknown64, 8), heap);
                if (met >= 0) {
                    Array01343a80<Record01344560> metRecords(200, heap);
                    metRecords.makeBlock();
                    Array01343a80<int> metWords(200, heap);
                    metWords.makeBlock();
                    Array01343a80<Record013398d0> metResults(2, heap);
                    metResults.makeBlock();
                    FUN_00a698e0(&metRecords, &metWords, &metResults, number, answer, unknown8, met,
                                 metDistance, &metPlace, -contacts->at(met).unknown70.x,
                                 -contacts->at(met).unknown70.z, triangles, contacts, contact,
                                 groundMask, 0, 0, 0, shownAt(extra20, unknown64, 0), unknown50,
                                 unknown54, unknown60, heap);
                    FUN_00a6ad30(unknown0, unknown1, unknown2, unknown3, unknown4, unknown5,
                                 metDistance, unknown44, unknown8, count, &metRecords, &metWords,
                                 &metResults, number, answer, 0, &metPlace, triangles, contacts,
                                 contact, groundMask, extra18, extra20, extra48, unknown50,
                                 unknown54, unknown60, unknown64, heap);
                    break;
                }
            }
        }
        FUN_00a6de40(cells, number, heap);
    }
}
