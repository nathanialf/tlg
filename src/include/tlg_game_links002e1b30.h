/* src/include/tlg_game_links002e1b30.h: the chains of links by name of the
 * game's world that FUN_002e1b30 walks and FUN_002e14e0 starts (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LINKS002E1B30_H
#define TLG_GAME_LINKS002E1B30_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016c7d08.h"

/* derived names: a range of values of a link (48 bytes): from `low` up to
 * `high` (a negative high has no bound: 99999), and with flag 2 a name of
 * its own at +0x10 */
struct Range002e1b30 { /* derived name */
    int low;           /* +0x0 */
    int high;          /* +0x4 */
    unsigned flags;    /* +0x8: bit 1, the range has its own name */
    u8 unknownc[0x4];
    Name name; /* +0x10 */
    u8 unknown14[0x1c];
};

/* derived names: a link of a chain: its length at +0x10, its kind at +0x14
 * (-1, 0 or 1 end the chain), the name of the link after it at +0x1c and
 * its ranges at +0x40, the first two of which are not searched */
struct Link002e1b30 { /* derived name */

    /* the name a value starts from: the first range searched that holds
     * it gives its own name when it has one; else the link's. Returned by
     * value: each return copies its name into the caller's (the two
     * reference raises apart, the index read after them from either) */
    Name nameOf(int value) const /* derived name */
    {
        for (unsigned i = 2; i < ranges.size(); ++i) {
            const Range002e1b30 &range = ranges.at(i);
            int high = range.high < 0 ? 99999 : range.high;
            if (range.low <= value && value < high) {
                if (range.flags & 2)
                    return range.name;
                break;
            }
        }
        return next;
    }

    u8 unknown0[0x10];
    float length; /* +0x10 */
    int kind;     /* +0x14 */
    u8 unknown18[0x4];
    Name next; /* +0x1c */
    u8 unknown20[0x20];
    Array05943280<Range002e1b30> ranges; /* +0x40 */
};

/* derived names: an entry of the links' table by name (24 bytes) */
struct LinkEntry002e1b30 {   /* derived name */
    unsigned hash;           /* +0x0 */
    Name name;               /* +0x4 */
    Link002e1b30 *value;     /* +0x8 */
    LinkEntry002e1b30 *next; /* +0x10 */
};

/* derived names: the object at +0x8b8 of the game's world, whose links by
 * name are a table of ten buckets at +0x29c8 */
struct Links002e1b30 { /* derived name */
    u8 unknown0[0x29c8];
    NameTable<LinkEntry002e1b30, 10> links; /* +0x29c8 */
};

/* derived names: the object at +0x8f0 of the game's world; the object at
 * +0x430 is what the class at 0x16a96d0 holds at +0x598 (read once before
 * its exchange, 0x3fc21a); not traced further */
struct Keeper057c9390 { /* derived name */
    u8 unknown0[0x430];
    Object016b9108 *unknown430; /* +0x430 */
};

struct World057c9390 { /* derived name */
    u8 unknown0[0x8a8];
    /* +0x8a8: the heap the 1 MiB block of a heap of its own comes from
     * (0xa8ba5c: its slot 4 with 0x100000, 0x20, 1) */
    Owner05943280 *heap8a8;
    u8 unknown8b0[0x8];
    Links002e1b30 *links; /* +0x8b8 */
    u8 unknown8c0[0x30];
    Keeper057c9390 *keeper8f0; /* +0x8f0 */
};

/* derived names: a walk along the chain of links from a link: whether the
 * names passed are collected, whether the lengths count negative, the value
 * the first name is chosen by, the link */
struct Walk002e1b30 {   /* derived name */
    int collect;        /* +0x0 */
    int negate;         /* +0x4 */
    int value;          /* +0x8 */
    Link002e1b30 *link; /* +0x10 */
};

/* derived name: the length of up to six links of the chain from the walk's
 * link, the names passed collected when asked (leaf_002e1b30.cpp) */
float FUN_002e1b30(const Walk002e1b30 *walk, Array05943280<Name> *names); /* derived name */

#endif
