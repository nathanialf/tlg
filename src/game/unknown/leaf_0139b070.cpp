/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

#include "tlg_libc.h"

/* derived name: a record of the buffer FUN_0139b070 writes: the entry's two
 * floats from +0xc, two zeros, its two floats from +0x1c and a sum of two
 * sines */
struct Record0139b070 {
    float unknown0[4];
    float unknown10;
    float unknown14;
    float unknown18;
};

/* derived names: slot 16 of the vtable at 0x16cfb98 (its pointer at
 * 0x16cfc28) and, through the thunk 0x1397f20 (this - 0x58), slot 1 of the
 * base at +0x58: Object016cf9f8::FUN_013981d0's walk over the 68-byte
 * entries: for each index of the record's chosen list whose element of the
 * records' table is not left out (bit 2 of its flags), a record of the
 * buffer at the offset, one stride apart, cleared over its first four words
 * and given the entry's floats from +0xc, +0x10, +0x1c and +0x20, then at
 * +0x18 two sines of the element's phase plus the entry's phases, each
 * scaled by its rate and weighted by its amplitude. */
// NONMATCHING: 83 of 91 single-file, size equal: the base loads the first amplitude (+0x2c) after both
// phase sums and multiplies the first sine's argument before the second's (DAG order around the first
// _FSin call); here the amplitude is loaded first and the second argument multiplied first. The thunk
// 0x1397f20 (equal) waits on it.
void Object016cfb98::FUN_0139b070(float *buffer, int, int record)
{
    Entry016cfb98 *entries = table->entries;
    if (!entries)
        return;
    const Array05943280<unsigned> &list = records->records.at(record).list(records->variant);
    unsigned count = list.size();
    if (!count)
        return;
    const Entry0137c090 *elements = records->table->entries;
    float *out = buffer + offset;
    unsigned written = 0;
    const unsigned *indices = list.begin();
    for (unsigned i = 0; i < count; ++i) {
        const unsigned index = indices[i];
        if (elements[index].flags3c & 4)
            continue;
        Record0139b070 *values = reinterpret_cast<Record0139b070 *>(out + written++ * stride);
        const Entry016cfb98 &entry = entries[index];
        memset(values, 0, 16);
        values->unknown0[0] = entry.unknownc;
        values->unknown0[1] = entry.unknown10;
        values->unknown10 = entry.unknown1c;
        values->unknown14 = entry.unknown20;
        float phase = elements[index].phase30;
        float second = (phase + entry.unknown38) * entry.unknown40;
        float first = (phase + entry.unknown34) * entry.unknown3c;
        values->unknown18 = entry.unknown2c * sinf(first) + entry.unknown30 * sinf(second);
    }
}
