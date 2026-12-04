/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

#include "tlg_libc.h"

/* derived names: slot 16 of the vtable at 0x16cf9f8 (its pointer at
 * 0x16cfa88) and, through the thunk 0x13981d0 (this - 0x58, the body
 * inlined into it), slot 1 of the base at +0x58: when the table has its
 * entries, writes a record of the buffer for each index of the record's
 * chosen list whose element of the records' table is not left out (bit 2
 * of its flags at +0x3c): the records follow the offset at +0x64, one
 * stride at +0x68 apart (in floats); each is cleared over its first four
 * words, then given the entry's two floats from +0xc and zeros at +0x14
 * and +0x10. */
/* derived name: a record of the buffer: four floats, an int at +0x10 and
 * a float at +0x14 */
struct Record01399f10 {
    float unknown0[4];
    int unknown10;   /* +0x10 */
    float unknown14; /* +0x14 */
};

void Object016cf9f8::FUN_013981d0(float *buffer, int, int record)
{
    Entry016cf9f8 *entries = table->entries;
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
        Record01399f10 *values = reinterpret_cast<Record01399f10 *>(out + written++ * stride);
        memset(values, 0, 16);
        values->unknown0[0] = entries[index].unknownc;
        values->unknown0[1] = entries[index].unknown10;
        values->unknown14 = 0.0f;
        values->unknown10 = 0;
    }
}
