/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

/* derived names: slot 15 of the vtable at 0x16cf9f8 (its pointer at
 * 0x16cfa80) and, through the thunk 0x1398150 (this - 0x58, the body
 * inlined into it), slot 0 of the base at +0x58: when the table has its
 * entries, copies four floats of the entry each index of the record's
 * chosen list names into the output's vertices, one vertex per index. */
void Object016cf9f8::FUN_01398150(Output016cf9f8 *output, int, int record)
{
    Entry016cf9f8 *entries = table->entries;
    if (!entries)
        return;
    const Array05943280<unsigned> &list = records->records.at(record).list(records->variant);
    unsigned count = list.size();
    if (!count)
        return;
    Vertex016cf9f8 *vertices = output->vertices;
    const unsigned *indices = list.begin();
    for (unsigned i = 0; i < count; ++i) {
        const Entry016cf9f8 &entry = entries[indices[i]];
        Vertex016cf9f8 &vertex = vertices[i];
        vertex.unknown0 = entry.unknownc;
        vertex.unknown4 = entry.unknown10;
        vertex.unknown10 = entry.unknown14;
        vertex.unknown14 = entry.unknown18;
    }
}

/* derived names: slot 14 of the vtable at 0x16cf9f8 (its pointer at
 * 0x16cfa78; also at 0x16cfe28) and, through the thunk 0x1398030 (this -
 * 0x40), the one slot of the base at +0x40: when the table has its source
 * entries, gives each entry named by the other variant's list of every
 * record, from the record's start on, two points drawn from the ranges at
 * +0xb4 and +0xc4. */
// NONMATCHING: 112/124 at the base's 557 bytes: every instruction the base's but the spill slots
// of each point's four values (the base's frame holds low.x, low.y, extent.y, extent.x from the
// top; here low.y, extent.y, low.x, extent.x), the residual of FUN_013989c0's family; the thunk
// FUN_01398030 waits on it.
void Object016cf9f8::scatter()
{
    Entry016cf9f8 *entries = table->source;
    if (!entries)
        return;
    unsigned count = records->records.size();
    if (!count)
        return;
    for (unsigned i = 0; i < count; ++i) {
        const Record016cf9f8 &record = records->records.at(i);
        const Array05943280<unsigned> &list = record.list(records->variant ^ 1);
        const unsigned *indices = list.begin();
        const unsigned size = list.size();
        for (unsigned n = record.start; n < size; ++n) {
            Entry016cf9f8 &entry = entries[indices[n]];
            const Vector2013989c0 point = randomIn013989c0(first);
            entry.unknownc = point.x;
            entry.unknown10 = point.y;
            const Vector2013989c0 point2 = randomIn013989c0(second);
            entry.unknown14 = point2.x;
            entry.unknown18 = point2.y;
        }
    }
}
