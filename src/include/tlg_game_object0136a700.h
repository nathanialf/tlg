/* src/include/tlg_game_object0136a700.h: the records FUN_01360fd0,
 * FUN_01364e80 and FUN_0136a700 reset, and the object FUN_0136a700 resets
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0136A700_H
#define TLG_GAME_OBJECT0136A700_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_game_value004af700.h"

/* derived name: two ints set together (one 8-byte store of the pair) */
struct Pair01364660 { /* derived name */

    Pair01364660(int first, int second) : first(first), second(second) {}

    int first;  /* +0x0 */
    int second; /* +0x4 */
};

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset (their bodies not traced): three pointers, three points, a fourth
 * pointer, a counted reference, a name, two pairs of ints, a point, an int and
 * two more pairs */
struct Record01364660 { /* derived name */
    void *unknown0;     /* +0x0 */
    void *unknown8;     /* +0x8 */
    void *unknown10;    /* +0x10 */
    u8 unknown18[0x8];
    Float4 point20;                           /* +0x20 */
    Float4 point30;                           /* +0x30 */
    Float4 point40;                           /* +0x40 */
    void *unknown50;                          /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    Name name60;                              /* +0x60 */
    Pair01364660 pair64;                      /* +0x64 */
    int unknown6c;                            /* +0x6c: two ints, each stored alone (no
                                               * vector with +0x64), the DAG joins them */
    int unknown70;                            /* +0x70 */
    u8 unknown74[0xc];
    Float4 point80;      /* +0x80 */
    int unknown90;       /* +0x90 */
    Pair01364660 pair94; /* +0x94 */
    int unknown9c;       /* +0x9c: two ints stored alone, joined by the DAG */
    int unknowna0;       /* +0xa0 */

    /* derived name: FUN_01364660 (func_006dbd70.cpp: the points are that
     * file's VECTOR_W) */
    void reset();
};

/* derived name: two floats set together (one 8-byte store of the pair) */
struct Range01364830 { /* derived name */

    Range01364830(float low, float high) : low(low), high(high) {}

    float low;  /* +0x0 */
    float high; /* +0x4 */
};

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset by FUN_01364830 (leaf_01364830.cpp); every field below is one that
 * reset stores, typed from its store's width and constant, but for the two
 * points and the int its owner's FUN_01364e80 sets after it (0x1364ebe,
 * 0x1364ef0, 0x1364f1b) */
struct Record01364830 {                       /* derived name */
    void *unknown0;                           /* +0x0 */
    Range01364830 range8;                     /* +0x8 */
    Value004af700 point10;                    /* +0x10 */
    Value004af700 point20;                    /* +0x20 */
    Value004af700 point30;                    /* +0x30 */
    Value004af700 point40;                    /* +0x40 */
    Value004af700 point50;                    /* +0x50 */
    u8 cleared60[0x10];                       /* +0x60 */
    AtomicRef0045c470<Object016b9108> held70; /* +0x70 */
    AtomicRef0045c470<Object016b9108> held78; /* +0x78 */
    Pair01364660 pair80;                      /* +0x80 */
    u8 unknown88[0x8];
    u8 cleared90[0x20]; /* +0x90 */
    int unknownB0;      /* +0xb0 */
    int indexB4;        /* +0xb4 */
    u8 unknownB8[0x38];
    int indexF0;   /* +0xf0 */
    int unknownF4; /* +0xf4 */
    int unknownF8; /* +0xf8 */
    u8 unknownFC[0x8];
    int unknown104;   /* +0x104 */
    void *unknown108; /* +0x108 */
    u8 unknown110[0x4];
    u8 cleared114[0x10]; /* +0x114 */
    int unknown124;      /* +0x124 */
    int index128;        /* +0x128 */
    u8 unknown12c[0x4];
    Value004af700 point130;                    /* +0x130 */
    Value004af700 point140;                    /* +0x140 */
    AtomicRef0045c470<Object016b9108> held150; /* +0x150 */
    u8 unknown158[0x8];
    u8 cleared160[0x20]; /* +0x160 */
    int unknown180;      /* +0x180 */
    int index184;        /* +0x184 */
    u8 unknown188[0x38];
    int index1c0;   /* +0x1c0 */
    int unknown1c4; /* +0x1c4 */
    int unknown1c8; /* +0x1c8 */
    u8 unknown1cc[0x4];
    u8 cleared1d0[0x10]; /* +0x1d0 */
    int unknown1e0;      /* +0x1e0 */
    float best1e4;       /* +0x1e4 */
    int unknown1e8;      /* +0x1e8 */
    float unknown1ec;    /* +0x1ec */
    int unknown1f0;      /* +0x1f0 */
    u8 unknown1f4[0x4];
    u8 cleared1f8[0x10]; /* +0x1f8 */
    u8 unknown208[0x4];
    int unknown20c[4]; /* +0x20c */

    void reset(); /* derived name: FUN_01364830 */
};

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset (their bodies not traced): three points, a pointer, a fourth point,
 * two counted references, an index and two names; the int at +0x6c is not
 * reset with them (FUN_0136a700 clears it after the reset of its first and
 * its third record) */
struct Record01364c20 {    /* derived name */
    Value004af700 point0;  /* +0x0 */
    Value004af700 point10; /* +0x10 */
    Value004af700 point20; /* +0x20 */
    void *unknown30;       /* +0x30 */
    u8 unknown38[0x8];
    Value004af700 point40;                    /* +0x40 */
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    int index60;                              /* +0x60 */
    Name name64;                              /* +0x64 */
    Name name68;                              /* +0x68 */
    int unknown6c;                            /* +0x6c */

    void reset(); /* derived name: FUN_01364c20 (leaf_01364c20.cpp) */
};

/* derived names: the member at +0x2020 of the objects FUN_00732d20 and
 * FUN_00742080 reset: the three records, a cleared block of 0x58 bytes, a
 * counted reference, points and two arrays. Class unknown. */
struct Object0136a700 {     /* derived name */
    Record01364660 record0; /* +0x0 */
    u8 unknownA8[0x18];
    Record01364830 recordC0; /* +0xc0 */
    u8 cleared2e0[0x58];     /* +0x2e0 */
    int unknown338;          /* +0x338 */
    int unknown33c;          /* +0x33c */
    int unknown340;          /* +0x340 */
    int unknown344;          /* +0x344 */
    int unknown348;          /* +0x348 */
    u8 unknown34c[0x4];
    AtomicRef0045c470<Object016b9108> held350; /* +0x350 */
    u8 unknown358[0x18];
    Value004af700 point370;   /* +0x370 */
    Value004af700 point380;   /* +0x380 */
    Value004af700 point390;   /* +0x390 */
    Record01364c20 record3a0; /* +0x3a0 */
    Record01364c20 record410; /* +0x410 */
    Record01364c20 record480; /* +0x480 */
    int unknown4f0;           /* +0x4f0 */
    int unknown4f4;           /* +0x4f4 */
    void *unknown4f8;         /* +0x4f8 */
    int unknown500;           /* +0x500 */
    u8 unknown504[0xc];
    Value004af700 point510; /* +0x510 */
    /* +0x520: a float: FUN_00742080 resets this object at +0x2020 of its owner (0x7421bf,
     * the call at 0x74234b) and stores a virtual call's float result here with `vmovss`
     * (0x74f0f5, the owner's +0x2540) */
    float unknown520;
    u8 unknown524[0xc];
    float unknown530;                                   /* +0x530 */
    float distance534;                                  /* +0x534 */
    Array01343a80<Ref00503fb0<Object016b9108>> held538; /* +0x538 */
    Array01343a80<Name> names550;                       /* +0x550 */

    void reset(); /* derived name */

    /* derived name: FUN_01364e80 (leaf_01364e80.cpp), called at 0x733484 on
     * the member at +0x2020 and at the end of FUN_01360fd0 (0x1361753) */
    void restart();
};

#endif
