/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016b5ae8.h"
#include "tlg_game_ranges013989c0.h"
#include "tlg_libc.h"

/* derived names: slot 11 of the vtable at 0x16b5ae8 (its pointer at
 * 0x16b5b50): when the table has its source entries, each entry that an index
 * of a record's other list names, from the record's start (as FUN_013939a0
 * walks them for the class at 0x16cefb0), cleared and drawn again: its short
 * below the count when +0xa8 is set, two values from the ranges at +0xb0,
 * the short and the count each over a draw from the range in +0xc8, and, as
 * FUN_01398cb0 draws them, the angles the object asks for (pitch and yaw
 * from 1, roll too from 2), else none */
// NONMATCHING: 1019 bytes for 1010 (round 1914S): every instruction the base's but the zero angles of the last branch: the
// base stores y and z as one `mov qword [r15+r12+0x1c], 0` (x through the angles pointer alone), this form as two dwords.
// The link module with z's address formed before y's store (x, &z, &y, y, z) gives the base's 1010 bytes (round 1916S,
// hand IR): the DAG combiner turns y's float store into an integer one while both addresses are still ((entry, 24), 4|8)
// and the last store then merges; formed in source order, z's address is folded to (entry, 32) first and the bases differ.
// No assignment order gives that order (each address is formed just before its store); moving the addresses before the
// branch does not either (an index scale of 44 is not an addressing mode, so nothing is sunk back).
void Object016b5ae8::FUN_01397000()
{
    Entry016b5ae8 *source = table->source;
    if (!source)
        return;
    unsigned records_ = records()->records.size();
    if (!records_)
        return;
    for (unsigned i = 0; i < records_; ++i) {
        const Record016cf9f8 &record = records()->records.at(i);
        const Array05943280<unsigned> &list = record.list(records()->variant ^ 1);
        unsigned size = list.size();
        const unsigned *indices = list.begin();
        for (unsigned j = record.cursor.start; j < size; ++j) {
            Entry016b5ae8 *entry = &source[indices[j]];
            memset(entry, 0, sizeof(Entry016b5ae8));
            entry->unknown0 = startIndexRandom == 0 ? 0 : (short)(rand() % sceneNum);
            entry->unknown4 = randomIn013989c0(stillInt, stillIntRange);
            entry->unknown8 = randomIn013989c0(stillTime, stillTimeRange);
            entry->unknown14 = 0;
            entry->unknown10 = 0;
            entry->unknownc = 0;
            const float first = std::max(randomIn013989c0(velocityA, velocityARange), 0.0f);
            entry->unknown24 = entry->unknown0 / first;
            const float second = std::max(1e-5f, randomIn013989c0(velocityA, velocityARange));
            entry->unknown28 = sceneNum / second;
            Vector016b5ae8 &angles = entry->position; /* pitch, yaw, roll */
            if (unknown94) {
                angles.x = randomIn013989c0(pitchCentre, pitchExtent) * DEGREES_TO_RADIANS;
                const int side = rand();
                const float yaw = randomIn013989c0(yawCentre, yawExtent) * DEGREES_TO_RADIANS;
                angles.y = (side & 1) ? yaw : -yaw;
                if (unknown94 >= 2)
                    angles.z = randomBetween013989c0(rollLow, rollHigh) * DEGREES_TO_RADIANS;
            } else {
                angles.x = 0.0f;
                angles.y = 0.0f;
                angles.z = 0.0f;
            }
        }
    }
}
