/* src/include/tlg_game_object00d34a50.h: thirteen lists of items, the
 * thirteen lists of entries a collector keeps for them and what
 * FUN_00d34a50 reads to fill the first (game region; docs/TARGETS.md).
 * Every name here is derived: the executable is stripped and no string
 * names them. All offsets are read from FUN_00d34a50. */
#ifndef TLG_GAME_OBJECT00D34A50_H
#define TLG_GAME_OBJECT00D34A50_H

#include "tlg_types.h"
#include "tlg_game_array.h"

/* what an item draws: a box by its two corners and a count */
struct Shape00d34a50 { /* derived name */
    u8 unknown0[0x170];
    float lowX; /* +0x170 */
    float lowY; /* +0x174 */
    float lowZ; /* +0x178 */
    u8 unknown17c[0x4];
    float highX; /* +0x180 */
    float highY; /* +0x184 */
    float highZ; /* +0x188 */
    u8 unknown18c[0x21c - 0x18c];
    int count21c; /* +0x21c */
};

struct Item00d34a50 { /* derived name */
    u8 unknown0[0x28];
    Shape00d34a50 *shape; /* +0x28 */
    int count30;          /* +0x30 */
    u8 unknown34[0x4];
    u32 flags; /* +0x38 */
};

/* an item and its distance from the view (16 bytes) */
struct Entry00d34a50 {  /* derived name */
    Item00d34a50 *item; /* +0x0 */
    float distance;     /* +0x8 */

    Entry00d34a50(Item00d34a50 *item_, float distance_) : item(item_), distance(distance_) {}
};

/* the collector's view: its position */
struct View00d34a50 { /* derived name */
    u8 unknown0[0x190];
    float x; /* +0x190 */
    float y; /* +0x194 */
    float z; /* +0x198 */
};

struct Collector00d34a50 { /* derived name */
    u8 unknown0[0x140];
    View00d34a50 *view; /* +0x140 */
    u8 unknown148[0x1b0 - 0x148];
    Array05943280<Entry00d34a50> lists[13]; /* +0x1b0 */
    u8 unknown2e8[0x6d0 - 0x2e8];
    int filled6d0; /* +0x6d0 */
};

/* two totals: the collector's entries and the object's items */
struct Totals00d34a50 { /* derived name */
    int entries;        /* +0x0 */
    int items;          /* +0x4 */
};

class Object00d34a50 /* derived name */
{
  public:
    void FUN_00d34a50(Collector00d34a50 *collector, int sorted,
                      Totals00d34a50 *totals); /* derived name */
    /* not traced */
    void FUN_00d338a0(Collector00d34a50 *collector, int unknown1, const char *unknown2,
                      int unknown3); /* derived name */

  private:
    u8 unknown0[0x88];
    Array05943280<Item00d34a50 *> lists[13]; /* +0x88 */
};

#endif
