/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_record01344560.h"

/* derived name: some of one array's elements put into another, from the last to the first, each record
 * turned about: its ends change places and its directions turn. Their words beside them. It stands
 * twice (0xa6d130 to 0xa6d2b7, 0xa6d320 to 0xa6d4a8) */
static inline void appendTurned(Array01343a80<Record01344560> &joined,
                                Array01343a80<int> &joinedWords,
                                const Array01343a80<Record01344560> &records,
                                const Array01343a80<int> &words, int first, u32 number)
{
    int at = joined.size();
    joined.addDefault(number);
    joinedWords.addDefault(number);
    for (; number; --number) {
        const int from = first + number - 1;
        joined.at(at) = records.at(from);
        joinedWords.at(at) = words.at(from);

        Record01344560 &one = joined.at(at);
        const Float4A start(one.unknown0);
        const Float4A end(one.unknown10);
        one.unknown0 = end;
        one.unknown10 = start;
        const Float4A ownStart(one.unknown50);
        const Float4A ownEnd(one.unknown60);
        one.unknown50 = ownEnd;
        one.unknown60 = ownStart;
        one.unknown80.x = -one.unknown80.x;
        one.unknown80.y = -one.unknown80.y;
        one.unknown80.z = -one.unknown80.z;
        one.unknown30.x = -one.unknown30.x;
        one.unknown30.y = -one.unknown30.y;
        one.unknown30.z = -one.unknown30.z;
        ++at;
    }
}

/* derived name: some of one array's elements put into another at an index, room made for all of them
 * and only those copied that there are (records at 0xa6d4eb to 0xa6d5f9, words at 0xa6d5ff to
 * 0xa6d6f4) */
template <class T>
static inline void putPart(Array01343a80<T> &to, u32 at, const Array01343a80<T> &from, u32 first,
                           u32 number)
{
    to.addDefault(number);
    if (from.size() > first) {
        const u32 left = from.size() - first;
        const u32 most = left < number ? left : number;
        for (u32 i = 0; i < most; ++i)
            to[at + i] = from.begin()[first + i];
    }
}

/* One path made of the results of a contact followed both ways: the second way's records from the last
 * to the first, each turned about, then the first way's as they stand. Where the two ways begin on one
 * contact, the record they share is one again: it goes from the second's far end to the first's
 * (0xa6d70a to 0xa6d7fb). `whole` is set where both ways end on one thing (0xa6ceb4 to 0xa6cec0), and
 * `last` is where the first way's records begin (0xa6d4e8) */
// NONMATCHING: a first draft of the whole body
void FUN_00a6ce30(Array01343a80<Record01344560> *joined, int *whole, int *last,
                  Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 resultsBefore,
                  const Owner05943280 *heap) /* derived name */
{
    joined->removeAll();
    Array01343a80<int> joinedWords(heap);
    const int count = results->size() - resultsBefore;
    if (results->at(0).unknown18 && results->at(0).unknown18 == results->at(1).unknown18)
        *whole = 1;

    for (int i = count - 1; i >= 0; --i) {
        const Record013398d0 &result = results->at(i);
        const int first = result.unknown4;
        u32 number = result.unknown8;
        const int otherFirst = results->at((i + 1) % 2).unknown4;
        if (i != 0) {
            if (!result.unknown18) {
                if (words->at(first) != words->at(otherFirst))
                    appendTurned(*joined, joinedWords, *records, *words, first, number);
                else if (number >= 2)
                    appendTurned(*joined, joinedWords, *records, *words, first + 1, number - 1);
            }
        } else {
            if (result.unknown18)
                --number;
            const u32 at = joined->size();
            *last = at;
            putPart(*joined, at, *records, first, number);
            putPart(joinedWords, at, *words, first, number);
            if (words->at(first) == words->at(otherFirst)) {
                const Record01344560 &other = records->at(otherFirst);
                Record01344560 &one = joined->at(*last);
                one.unknown50 = other.unknown60;
                one.unknown0 = other.unknown10;
                one.unknownb0 += other.unknownb0;
                boxSecondSegment(one);
            }
        }
    }
}
