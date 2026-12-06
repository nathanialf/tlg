/* src/include/tlg_game_record006df470.h: three records copied member by
 * member by their own assignments (FUN_006df470, FUN_006df5e0,
 * FUN_006df730, and the records of FUN_006debc0, FUN_006dede0, FUN_006df040, FUN_006df900,
 * FUN_006dfc30 and FUN_006dff20), each defined in its own unit (game region;
 * docs/TARGETS.md). FUN_006dbc80 copies one of each from a character
 * component. Every name here is derived. */
#ifndef TLG_GAME_RECORD006DF470_H
#define TLG_GAME_RECORD006DF470_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_math.h"

/* derived names: the copy of a record of an int, an exchanged reference
 * and two names, written member by member in the order of the offsets
 * (leaf_006df470.cpp). The record's class is not traced. */
struct Record006df470 { /* derived name */
    void operator=(const Record006df470 &other);

    int unknown0;                             /* +0x0 */
    AtomicRef0045c470<Object016b9108> object; /* +0x8 */
    Name unknown10;                           /* +0x10 */
    Name unknown14;                           /* +0x14 */
};

/* derived names: a 0x50-byte record copied member by member: an int, a
 * counted reference at +0x8 replaced by compare-and-swap, two 16-byte
 * aligned vectors, a Name at +0x30, eight bytes at +0x34 moved as one, and
 * a third vector (leaf_006df5e0.cpp). The members' types beyond their sizes
 * and alignments are not traced. */
struct Pair006df5e0 { /* derived name */
    int unknown0;
    int unknown4;
};

struct Record006df5e0 { /* derived name */
    void operator=(const Record006df5e0 &other);

    int unknown0;                               /* +0x0 */
    AtomicRef0045c470<Object016b9108> unknown8; /* +0x8 */
    Float4A unknown10;                          /* +0x10 */
    Float4A unknown20;                          /* +0x20 */
    Name unknown30;                             /* +0x30 */
    Pair006df5e0 unknown34;                     /* +0x34 */
    Float4A unknown40;                          /* +0x40 */
};

/* derived names: a record FUN_006d9xxx copies from +0x2370 to +0x4f00 of
 * its object (0x6d946d): an int, two counted references another thread may
 * replace and a name (leaf_006df730.cpp). Their meaning is not traced. */
struct Binding006df730 /* derived name */
{
    /* 0x6df730: the members assigned in turn */
    void operator=(const Binding006df730 &other);

    int unknown0;                             /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    Name name18;                              /* +0x18 */
};

/* derived names: a record FUN_006d62b0 and FUN_006da950 copy (0x6d940e,
 * into +0x4b90 of the object): an int, two counted references replaced by
 * compare-and-swap, three 16-byte aligned vectors with an int after the
 * first, twelve bytes at +0x60 moved as one (the last four first: `mov
 * eax, [r15+0x68]` at 0x6def82, before the eight at +0x60) and two names
 * (leaf_006dede0.cpp). Their meaning is not traced. */
struct Triple006dede0 { /* derived name */
    int unknown0;
    int unknown4;
    int unknown8;
};

struct Record006dede0 { /* derived name */
    void operator=(const Record006dede0 &other);

    int unknown0;                             /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    Float4A unknown20;                        /* +0x20 */
    int unknown30;                            /* +0x30 */
    Float4A unknown40;                        /* +0x40 */
    Float4A unknown50;                        /* +0x50 */
    Triple006dede0 unknown60;                 /* +0x60 */
    Name name6c;                              /* +0x6c */
    Name name70;                              /* +0x70 */
};

/* derived names: the trivially copied parts of the records below, each
 * assigned as one: their bytes moved without the tail padding, the last
 * piece first (`mov eax, [r15+0x10]` before the vector at 0x6df911) */
struct Vector006df900 { /* derived name */
    Float4A vector;     /* +0x0 */
    int unknown10;      /* +0x10 */
};

struct Words006df900 { /* derived name */
    u32 unknown[9];    /* 0x24 bytes, four-byte aligned: a Name follows at +0x24 */
};

struct Vectors006dfc30 { /* derived name */
    Float4A unknown0;    /* +0x0 */
    Float4A unknown10;   /* +0x10 */
    u64 unknown20;       /* +0x20 */
};

struct Words006dff20 { /* derived name */
    u32 unknown[11];   /* 0x2c bytes, moved by two overlapping 32-byte moves */
};

/* derived names: a record FUN_006d62b0 and FUN_006da950 copy with the
 * others: its vector parts, five names and two counted references
 * replaced by compare-and-swap (leaf_006df900.cpp) */
struct Record006df900 { /* derived name */
    void operator=(const Record006df900 &other);

    Vector006df900 unknown0;                  /* +0x0 */
    Float4A unknown20;                        /* +0x20 */
    Float4A unknown30;                        /* +0x30 */
    Words006df900 unknown40;                  /* +0x40 */
    Name name64;                              /* +0x64 */
    Triple006dede0 unknown68;                 /* +0x68 */
    Name name74;                              /* +0x74 */
    Name name78;                              /* +0x78 */
    Name name7c;                              /* +0x7c */
    AtomicRef0045c470<Object016b9108> held80; /* +0x80 */
    AtomicRef0045c470<Object016b9108> held88; /* +0x88 */
    Triple006dede0 unknown90;                 /* +0x90 */
};

/* derived names: the same callers' record of an int, three counted
 * references, vectors and words (leaf_006dfc30.cpp) */
struct Record006dfc30 { /* derived name */
    void operator=(const Record006dfc30 &other);

    int unknown0;                             /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    int unknown10;                            /* +0x10 */
    Float4A unknown20;                        /* +0x20 */
    Float4A unknown30;                        /* +0x30 */
    int unknown40;                            /* +0x40 */
    Float4A unknown50;                        /* +0x50 */
    Float4A unknown60;                        /* +0x60 */
    AtomicRef0045c470<Object016b9108> held70; /* +0x70 */
    AtomicRef0045c470<Object016b9108> held78; /* +0x78 */
    int unknown80;                            /* +0x80 */
    Vectors006dfc30 unknown90;                /* +0x90 */
    Float4A unknownC0;                        /* +0xc0 */
    Float4A unknownD0;                        /* +0xd0 */
    Float4A unknownE0;                        /* +0xe0 */
    Triple006dede0 unknownF0;                 /* +0xf0 */
};

/* derived names: the same callers' record of an int, a vector, four
 * counted references and words (leaf_006dff20.cpp) */
struct Record006dff20 { /* derived name */
    void operator=(const Record006dff20 &other);

    int unknown0;                             /* +0x0 */
    Float4A unknown10;                        /* +0x10 */
    AtomicRef0045c470<Object016b9108> held20; /* +0x20 */
    Words006dff20 unknown28;                  /* +0x28 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    AtomicRef0045c470<Object016b9108> held60; /* +0x60 */
    AtomicRef0045c470<Object016b9108> held68; /* +0x68 */
    u64 unknown70;                            /* +0x70 */
};

struct Words006df040 { /* derived name */
    u32 unknown[14];   /* 0x38 bytes, moved by two overlapping 32-byte moves */
};

/* derived names: the same callers' record of a word, three counted
 * references, vectors and words, a name and a fourth reference
 * (leaf_006df040.cpp) */
struct Record006df040 { /* derived name */
    void operator=(const Record006df040 &other);

    u64 unknown0;                              /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;   /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10;  /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18;  /* +0x18 */
    Float4A unknown20;                         /* +0x20 */
    u64 unknown30;                             /* +0x30 */
    Float4A unknown40;                         /* +0x40 */
    Words006df900 unknown50;                   /* +0x50 */
    Float4A unknown80;                         /* +0x80 */
    Float4A unknown90;                         /* +0x90 */
    Float4A unknownA0;                         /* +0xa0 */
    Float4A unknownB0;                         /* +0xb0 */
    Float4A unknownC0;                         /* +0xc0 */
    Words006df040 unknownD0;                   /* +0xd0 */
    Name name108;                              /* +0x108 */
    int unknown10c;                            /* +0x10c */
    AtomicRef0045c470<Object016b9108> held110; /* +0x110 */
    Triple006dede0 unknown118;                 /* +0x118 */
};

struct Words006debc0 { /* derived name */
    u32 unknown[12];   /* 0x30 bytes, moved by two overlapping 32-byte moves */
};

struct Words006debc0b { /* derived name */
    u32 unknown[6];     /* 0x18 bytes: the last eight moved first */
};

/* derived names: the same callers' record of five vectors, words, two
 * names and a counted reference (leaf_006debc0.cpp) */
struct Record006debc0 { /* derived name */
    void operator=(const Record006debc0 &other);

    Float4A unknown0;                         /* +0x0 */
    Float4A unknown10;                        /* +0x10 */
    Float4A unknown20;                        /* +0x20 */
    Float4A unknown30;                        /* +0x30 */
    Float4A unknown40;                        /* +0x40 */
    Triple006dede0 unknown50;                 /* +0x50 */
    Name name5c;                              /* +0x5c */
    Words006debc0 unknown60;                  /* +0x60 */
    Name name90;                              /* +0x90 */
    Triple006dede0 unknown94;                 /* +0x94 */
    AtomicRef0045c470<Object016b9108> heldA0; /* +0xa0 */
    Words006debc0b unknownA8;                 /* +0xa8 */
};

/* derived names: a record FUN_006de010 copies three times (0x6de8f9,
 * 0x6de91b, 0x6de92f): three 16-byte aligned vectors, eight bytes at +0x30
 * moved as one, a fourth vector, two counted references replaced by
 * compare-and-swap, an int and two names (leaf_006e0380.cpp). Their meaning
 * is not traced. */
struct Record006e0380 { /* derived name */
    void operator=(const Record006e0380 &other);

    Float4A unknown0;                         /* +0x0 */
    Float4A unknown10;                        /* +0x10 */
    Float4A unknown20;                        /* +0x20 */
    u64 unknown30;                            /* +0x30 */
    Float4A unknown40;                        /* +0x40 */
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    int unknown60;                            /* +0x60 */
    Name name64;                              /* +0x64 */
    Name name68;                              /* +0x68 */
};

#endif
