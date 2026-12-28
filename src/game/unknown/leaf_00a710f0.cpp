/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_contactnearest0020c570.h"
#include "tlg_game_trianglenormal.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"

/* the ints' append is compiled once, in its own unit (leaf_0136ae70.cpp), and called here
 * (0xa71400) */
extern template void Array05943280<int>::append(const Array05943280<int> &);

/* derived name: whether a number lies between two, or on either (0xa71d4a to 0xa71d55, 0xa71e08 to
 * 0xa71e22) */
static inline bool isBetween(float value, float lower, float upper) /* derived name */
{
    return lower <= value && value <= upper;
}

/* derived name: one contact on the way: 0x18 bytes (0xa71ca4 to 0xa71cc2) */
struct Step00a710f0 { /* derived name */ /* field names derived */
    int record;                          /* +0x0: its record among those made */
    int index;                           /* +0x4: the contact's */
    int side;                            /* +0x8: which of its ends the way goes to */
    float ends[2]; /* +0xc: where along it the way comes in, and where it leaves */
    float length;  /* +0x14: the whole way's so far */

    /* whether the way passes a place along the contact (0xa71deb to 0xa71e22) */
    bool passes(float along) const /* derived name */
    {
        return isBetween(along, ends[side == 0 ? 0 : 1], ends[side == 0 ? 1 : 0]);
    }

    /* whether an end of another's stretch lies in this one's (0xa71d4a to 0xa71d66, 0xa71d69 to
     * 0xa71d88), both bounds taken first (0xa71d21, 0xa71d27, 0xa71d37, 0xa71d41) */
    bool holdsAnEndOf(const Step00a710f0 &other) const /* derived name */
    {
        const float lower = ends[side == 0 ? 0 : 1];
        const float upper = ends[side == 0 ? 1 : 0];
        const bool isFirstIn = isBetween(other.ends[0], lower, upper);
        const bool isSecondIn = isBetween(other.ends[1], lower, upper);
        return isFirstIn || isSecondIn;
    }
};

/* derived name: a record's length made again after its end has moved, the way's with it (0xa715db to
 * 0xa71669, 0xa7227f to 0xa722fb) */
static inline void endMoved(Record01344560 &record, float *length) /* derived name */
{
    const float whole = distanceBetween(record.ownEnds[0], record.ownEnds[1]);
    const float change = whole - record.unknownb0;
    record.unknownb0 = whole; /* set ahead of the way's (0xa7165b, 0xa71669) */
    *length += change;
    boxSecondSegment(record);
}

/* The way on from the last record made, contact by contact: each is asked what it meets
 * (FUN_00a6f1b0), ended there, and the contact met goes on from it. Where the way crosses itself it is
 * closed, if it is back on its first record and is not of a place's size, else it is cut back to the
 * crossing and that turn kept, so that it is not taken again; the same turn twice, or twenty of them,
 * ends it, as the length, two hundred records and nothing met do */
// NONMATCHING: 5911 bytes for 5943, 1177 of 1240 instructions alike with registers masked. Open: the
// steps' growth, which asks for a block in the base and makes one where there is none (0xa71c16, 0xa71c51
// to 0xa71c72); the loop's flag, in a slot in the base (0xa7125b, 0xa726c2), in a register here
void FUN_00a710f0(Array01343a80<Record01344560> *records, Array01343a80<int> *indices,
                  float *length, int *closed, u32 number, void *answer, float along,
                  const Array01343a80<int> *unknown7, int added, int index, int side,
                  const Value0134a530 &colour, const Value0134a530 &endColour,
                  const Float4A &direction, const Array01343a80<Record00220c10> *triangles,
                  const Array01343a80<Record01344560> *path, const Record0020c3c0 *contact,
                  int groundMask, int unknown18, int unknown19, int unknown20,
                  const void *unknown21, int unknown22, int unknown23,
                  const Owner05943280 *heap) /* derived name */
{
    Array01343a80<int> lastTurn(heap);
    Array01343a80<Array01343a80<int>> turns(heap);
    Array01343a80<Step00a710f0> steps(heap);

    Step00a710f0 first;
    first.record = added;
    first.index = index;
    first.side = side;
    first.ends[0] = along;
    first.length = *length;
    steps.push(first);

    int turnCount = 0;
    int more = 1; /* kept as it is where the turns are not twenty (0xa7263e to 0xa7264a) */
    /* whether this turn is asked for, by its number or, below 0, every one: the first turn's is 0 (one
     * test at 0xa712da; both joined at 0xa726b4 to 0xa726c0) */
    bool isAsked = unknown23 <= 0;
    for (; more; isAsked = unknown23 < 0 || turnCount == unknown23) {
        const void *shown = 0;
        if (isAsked &&
            (unknown22 < 0 || records->size() - added - 1 == static_cast<u32>(unknown22)))
            shown = unknown21;

        const int last = records->size() - 1;
        Record01344560 &ended = records->at(last);
        Found00a6f1b0 found;
        found.index = -1;
        int met; /* the contact met, read ahead of the end of those left out (0xa71720, 0xa71727) */
        {
            /* not back to the contact before, nor to those left out (0xa713f1 to 0xa714f1) */
            Array01343a80<int> leftOut(heap);
            const int latest = last - added;
            if (unknown7)
                leftOut.append(*unknown7);
            Step00a710f0 &step = steps.at(latest);
            if (indices->size() - added >= 2)
                leftOut.push(indices->at(indices->size() - 2));
            FUN_00a6f1b0(&found, step.index, step.side, step.ends[0], number, answer, &leftOut,
                         &turns, direction, triangles, path, contact, groundMask, unknown20, shown,
                         heap);
            if (found.index >= 0) {
                ended.ends[1] = found.places[0];
                ended.ownEnds[1] = found.ownPlaces[0];
                endMoved(ended, length);
                step.ends[1] = found.ratios[0];
            }
            met = found.index;
        }
        if (met < 0)
            break;
        /* its array's block read ahead of the two limits (0xa71771, 0xa71779) */
        const Record01344560 &next = path->at(met);
        if (unknown19 && *length >= contact->x)
            break;
        if (records->size() - added >= 200)
            break;

        Record01344560 made;
        made.ends[0] = found.places[0];
        made.ends[1] = next.ends[found.side];
        made.ownEnds[0] = found.ownPlaces[0];
        made.ownEnds[1] = next.ownEnds[found.side];
        made.unknown70 = next.unknown70;
        made.unknown20 = next.unknown20;
        made.unknown80 = towards(next.unknown80, found.side != 0);
        made.unknown30 = towards(next.unknown30, found.side != 0);
        made.unknownb0 = found.length;
        boxSecondSegment(made);
        made.color = next.unknownb4 >= 0 ? colour : endColour;
        made.unknownb4 = next.unknownb4;
        made.unknownb8 = unknown18;
        records->add(made);
        indices->push(met);
        *length += made.unknownb0;

        Step00a710f0 on;
        on.record = records->size() - 1;
        on.index = met;
        on.side = (found.side + 1) % 2;
        on.ends[0] = found.ratios[1];
        on.ends[1] = found.side == 0 ? -0.5f : 0.5f;
        on.length = *length;
        steps.push(on);

        /* the first step on the same contact whose stretch and this one's meet (0xa71cb6 to
         * 0xa71db0) */
        const Step00a710f0 &newest = steps.at(steps.size() - 1);
        int crossed = -1;
        for (int i = steps.size() - 2; i >= 0; --i) {
            const Step00a710f0 &step = steps.at(i);
            if (newest.index != step.index)
                continue;
            if (step.holdsAnEndOf(newest))
                crossed = i;
            if (newest.holdsAnEndOf(step))
                crossed = i;
        }
        if (crossed < 0)
            continue;

        const int start = steps.at(crossed).record;
        const int end = newest.record;
        if (start == added && newest.passes(along)) {
            /* the size of what lies between the first record and this one (0xa71e28 to 0xa71f31) */
            Box00a67e40 box;
            box.minimum = Float4A(1e9f, 1e9f, 1e9f, 1.0f);
            box.maximum = Float4A(-1e9f, -1e9f, -1e9f, 1.0f);
            for (u32 i = added + 1; i <= static_cast<u32>(end); ++i) {
                const Record01344560 &one = records->at(i);
                Box00a67e40 ones;
                ones.minimum = one.unknown90;
                ones.maximum = one.unknowna0;
                box.add(ones);
            }
            if (distanceBetween(box.maximum, box.minimum) >= 0.1f) {
                /* closed: the last one ends where the first begins, and goes where nothing is left of
                 * it (0xa7221d to 0xa723dd) */
                Record01344560 &closing = records->at(end);
                closing.ownEnds[1] = records->at(added).ownEnds[0];
                closing.ends[1] = records->at(added).ends[0];
                endMoved(closing, length);
                if (closing.unknownb0 == 0.0f) {
                    records->cutTo(end);
                    indices->cutTo(end);
                }
                *closed = 1;
                more = 0;
                continue;
            }
        }

        /* the turn's contacts (0xa71fb2 to 0xa720eb), and whether it is the last turn again (0xa72106
         * to 0xa72137) */
        Array01343a80<int> turn(heap);
        for (u32 i = start; i <= static_cast<u32>(end - 1); ++i)
            turn.push(indices->at(i));
        u32 alike = 0;
        if (lastTurn.size() != 0 && lastTurn.size() == turn.size())
            while (alike < lastTurn.size() && lastTurn.at(alike) == turn.at(alike))
                ++alike;
        if (lastTurn.size() != 0 && lastTurn.size() == turn.size() && alike == lastTurn.size()) {
            more = 0;
        } else {
            /* both blocks through the owner the old one's header names (0xa721bf to 0xa721e6,
             * 0xa72499 to 0xa724b2) */
            new (turns.appendOwned()) Array01343a80<int>(turn, Array01343a80<int>::Owned());
            lastTurn = turn;
            /* back to the record crossed (0xa725cd to 0xa72626) */
            records->cutTo(start + 1);
            indices->cutTo(start + 1);
            *length = steps.at(start - added).length;
            steps.cutTo(start - added + 1);
            ++turnCount;
            if (turnCount == 20)
                more = 0;
        }
    }
}
