/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

/* derived names: a virtual method (its address at 0x16cfd90): when the
 * table has its entries, for each index of the record's chosen list copies
 * eight words of the 0x2c-byte entry the index names (+0xc to +0x28) into
 * the output's 64-byte vertex of that place, in the order +0x0, +0x4,
 * +0x10, +0x14, +0x8, +0xc, +0x18, +0x1c (FUN_0139af80's first copy). The
 * records are tlg_game_object016cf9f8.h's; the class is not traced beyond
 * the two pointers. */
struct Entry01399870 { /* derived name */
    u8 unknown0[0xc];
    int unknownc;  /* +0xc */
    int unknown10; /* +0x10 */
    int unknown14; /* +0x14 */
    int unknown18; /* +0x18 */
    int unknown1c; /* +0x1c */
    int unknown20; /* +0x20 */
    int unknown24; /* +0x24 */
    int unknown28; /* +0x28 */
};

struct Table01399870 { /* derived name */
    u8 unknown0[0x18];
    Entry01399870 *entries; /* +0x18 */
};

struct Vertex01399870 { /* derived name */
    int unknown0;
    int unknown4;
    int unknown8;
    int unknownc;
    int unknown10;
    int unknown14;
    int unknown18;
    int unknown1c;
    u8 unknown20[0x20];
};

struct Output01399870 { /* derived name */
    u8 unknown0[0x28];
    Vertex01399870 *vertices; /* +0x28 */
};

struct Object01399870 { /* derived name */
    u8 unknown0[0x20];
    Records016cf9f8 *records; /* +0x20 */
    u8 unknown28[0x8];
    Table01399870 *table; /* +0x30 */
};

/* the third argument is not read */
void FUN_01399870(Object01399870 *self, Output01399870 *output, void *,
                  int record) /* derived name */
{
    Entry01399870 *entries = self->table->entries;
    if (!entries)
        return;
    Records016cf9f8 *records = self->records;
    const Array05943280<unsigned> &list = records->records.at(record).list(records->variant);
    unsigned count = list.size();
    if (!count)
        return;
    Vertex01399870 *vertices = output->vertices;
    const unsigned *indices = list.begin();
    for (unsigned i = 0; i < count; ++i) {
        const Entry01399870 &entry = entries[indices[i]];
        Vertex01399870 &vertex = vertices[i];
        vertex.unknown0 = entry.unknownc;
        vertex.unknown4 = entry.unknown10;
        vertex.unknown10 = entry.unknown14;
        vertex.unknown14 = entry.unknown18;
        vertex.unknown8 = entry.unknown1c;
        vertex.unknownc = entry.unknown20;
        vertex.unknown18 = entry.unknown24;
        vertex.unknown1c = entry.unknown28;
    }
}
