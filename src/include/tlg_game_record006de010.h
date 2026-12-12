/* src/include/tlg_game_record006de010.h: the largest record of the family
 * FUN_006d62b0 and FUN_006da950 copy (game region; docs/TARGETS.md; the
 * others are in tlg_game_record006df470.h and tlg_game_record006dd5f0.h),
 * as far as its copy assignment FUN_006de010 reads it. Every name here is
 * derived; the fields' meaning is not traced. */
#ifndef TLG_GAME_RECORD006DE010_H
#define TLG_GAME_RECORD006DE010_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_record006df470.h"
#include "tlg_math.h"

/* derived names: the trivially copied parts, each assigned as one: their
 * bytes moved without the tail padding, the last piece first (`mov rax,
 * [r12+0x10]` at 0x6de027 before the vector at +0x0) */
struct Vector006de010 { /* derived name */
    Float4A vector;     /* +0x0 */
    u64 unknown10;      /* +0x10 */
};

struct Words006de010 { /* derived name */
    u32 unknown[4];    /* 0x10 bytes, four-byte aligned (`vmovups`, 0x6de16f) */
};

struct Vectors006de010a { /* derived name */
    Float4A unknown0[4];  /* +0x0 */
    u32 unknown40[3];     /* +0x40: 0x4c bytes, three overlapping 32-byte moves */
};

struct Vectors006de010b { /* derived name */
    Float4A unknown0[6];  /* +0x0 */
    u32 unknown60[3];     /* +0x60: 0x6c bytes, four 32-byte moves */
};

/* derived names: a vector and an int with a list of words in the int's
 * tail (the list's block at +0x18 of it: the record's +0xa8, while the
 * twenty bytes before are moved as one, 0x6de192 to 0x6de1ab); the list is
 * emptied through the owner its block's header names (0x6de202) */
struct List006de010 : Vector006df900 { /* derived name */

    void operator=(const List006de010 &other)
    {
        Vector006df900::operator=(other);
        words.assignOwned(other.words);
    }

    Array05943280<u32> words; /* +0x18 */
};

/* derived name: Record006e0380 with an int in its tail (+0x6c: the
 * record's +0x40c and +0x4ec, copied after FUN_006e0380's call) */
struct Record006de010b : Record006e0380 { /* derived name */
    int unknown6c;                        /* +0x6c */
};

struct Record006de010 { /* derived name */
    void operator=(const Record006de010 &other);

    Vector006de010 unknown0;                               /* +0x0 */
    Float4A unknown20;                                     /* +0x20 */
    Float4A unknown30;                                     /* +0x30 */
    Float4A unknown40;                                     /* +0x40 */
    u64 unknown50;                                         /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58;              /* +0x58 */
    Name name60;                                           /* +0x60 */
    Words006de010 unknown64;                               /* +0x64 */
    Float4A unknown80;                                     /* +0x80 */
    List006de010 unknown90;                                /* +0x90 */
    Float4A unknownC0;                                     /* +0xc0 */
    Float4A unknownD0;                                     /* +0xd0 */
    Float4A unknownE0;                                     /* +0xe0 */
    Float4A unknownF0;                                     /* +0xf0 */
    Float4A unknown100;                                    /* +0x100 */
    Float4A unknown110;                                    /* +0x110 */
    Float4A unknown120;                                    /* +0x120 */
    AtomicRef0045c470<Object016b9108> held130;             /* +0x130 */
    AtomicRef0045c470<Object016b9108> held138;             /* +0x138 */
    u64 unknown140;                                        /* +0x140 */
    Vectors006dfc30 unknown150;                            /* +0x150 */
    Float4A unknown180;                                    /* +0x180 */
    Float4A unknown190;                                    /* +0x190 */
    Float4A unknown1a0;                                    /* +0x1a0 */
    Triple006dede0 unknown1b0;                             /* +0x1b0 */
    u8 unknown1bc[0x4];                                    /* not copied */
    Name name1c0;                                          /* +0x1c0 */
    Triple006dede0 unknown1c4;                             /* +0x1c4 */
    Name name1d0;                                          /* +0x1d0 */
    Words006debc0b unknown1d4;                             /* +0x1d4 */
    Float4A unknown1f0;                                    /* +0x1f0 */
    Float4A unknown200;                                    /* +0x200 */
    AtomicRef0045c470<Object016b9108> held210;             /* +0x210 */
    Vectors006dfc30 unknown220;                            /* +0x220 */
    Float4A unknown250;                                    /* +0x250 */
    Float4A unknown260;                                    /* +0x260 */
    Float4A unknown270;                                    /* +0x270 */
    Triple006dede0 unknown280;                             /* +0x280 */
    Vectors006de010a unknown290;                           /* +0x290 */
    Vectors006de010b unknown2e0;                           /* +0x2e0 */
    AtomicRef0045c470<Object016b9108> held350;             /* +0x350 */
    Float4A unknown360;                                    /* +0x360 */
    Float4A unknown370;                                    /* +0x370 */
    Float4A unknown380;                                    /* +0x380 */
    Float4A unknown390;                                    /* +0x390 */
    Record006de010b unknown3a0;                            /* +0x3a0 */
    Record006e0380 unknown410;                             /* +0x410 */
    Record006de010b unknown480;                            /* +0x480 */
    Vector006df900 unknown4f0;                             /* +0x4f0 */
    Float4A unknown510;                                    /* +0x510 */
    int unknown520;                                        /* +0x520 */
    u8 unknown528[0x8];                                    /* not copied */
    u64 unknown530;                                        /* +0x530 */
    Array05943280<Ref00503fb0<Object016b9108>> objects538; /* +0x538 */
    Array05943280<Name> names550;                          /* +0x550 */
};

#endif
