/* src/include/tlg_game_part00c66390.h: a controller port's reader and the
 * block of controller state it fills (game region; docs/TARGETS.md). Every
 * name here is derived: the layouts are read from FUN_00c66d90 (the fill)
 * and FUN_00c51ba0 (the owner's update). */
#ifndef TLG_GAME_PART00C66390_H
#define TLG_GAME_PART00C66390_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: one finger of the touch pad as the system gives it */
struct PadTouch00c66d90 { /* derived name */
    u16 x;                /* +0x0 */
    u16 y;                /* +0x2 */
    u8 id;                /* +0x4 */
    u8 unknown5[0x3];
};

/* derived names: the system's sample of a controller (0x4c bytes read) */
struct PadSample00c66d90 { /* derived name */
    unsigned buttons;      /* +0x0 */
    u8 leftX;              /* +0x4 */
    u8 leftY;              /* +0x5 */
    u8 rightX;             /* +0x6 */
    u8 rightY;             /* +0x7 */
    u8 l2;                 /* +0x8 */
    u8 r2;                 /* +0x9 */
    u8 unknownA[0x2];
    Float4Data orientation; /* +0xc */
    float acceleration[3];  /* +0x1c */
    float angular[3];       /* +0x28 */
    u8 touchCount;          /* +0x34 */
    u8 unknown35[0x7];
    PadTouch00c66d90 touch[2]; /* +0x3c */
};

/* derived names: a port's reader */
struct Part00c66390 { /* derived name */
    u8 unknown0[0x8];
    int swapped8; /* +0x8: which of circle and cross decides */
    u8 unknownC[0x4];
    PadSample00c66d90 *sample10; /* +0x10 */
    int port18;                  /* +0x18 */
    u8 unknown1c[0x24];
    unsigned previous40; /* +0x40: the sample's buttons as last read */
    u8 unknown44[0x4];
    int unknown48; /* +0x48 */
    int unknown4c; /* +0x4c */
};

/* derived names: a stick: a direction of length one and how far it is
 * pushed past the dead zone */
struct PadStick00c66d90 { /* derived name */
    float x;              /* +0x0 */
    float y;              /* +0x4 */
    float push;           /* +0x8 */
};

/* derived names: a port's two sticks and its two triggers */
struct PadSticks00c66d90 {  /* derived name */
    PadStick00c66d90 left;  /* +0x0 */
    PadStick00c66d90 right; /* +0xc */
    float l2;               /* +0x18 */
    float r2;               /* +0x1c */
};

/* derived names: a port's buttons: down now, newly down, newly up, and
 * down both now and before */
struct PadButtons00c66d90 { /* derived name */
    unsigned now;           /* +0x0 */
    unsigned pressed;       /* +0x4 */
    unsigned released;      /* +0x8 */
    unsigned held;          /* +0xc */
};

struct PadPoint00c66d90 { /* derived name */
    u16 x;                /* +0x0 */
    u16 y;                /* +0x2 */
    u8 id;                /* +0x4 */
};

struct PadTouches00c66d90 {    /* derived name */
    PadPoint00c66d90 point[2]; /* +0x0 */
    u8 count;                  /* +0xc */
};

struct PadMotion00c66d90 { /* derived name */
    Float4A orientation;   /* +0x0 */
    Float4A acceleration;  /* +0x10 */
    Float4A angular;       /* +0x20 */
};

struct PadPair00c66d90 { /* derived name */
    int unknown0;        /* +0x0: the reader's +0x48 */
    int unknown4;        /* +0x4: the reader's +0x4c */
};

/* derived name: the owner's +0x220: the state of its two ports from
 * +0xc18 on; the rest is not traced */
struct Block00c66d90 {
    u8 unknown0[0xc18];
    PadSticks00c66d90 sticks[2];   /* +0xc18 */
    PadButtons00c66d90 buttons[2]; /* +0xc58 */
    PadTouches00c66d90 touches[2]; /* +0xc78 */
    PadMotion00c66d90 motion[2];   /* +0xca0 */
    PadPair00c66d90 pairs[2];      /* +0xd00 */
};

void FUN_00c66390(Part00c66390 *part, float rate);           /* derived name */
void FUN_00c66d90(Part00c66390 *part, Block00c66d90 *block); /* derived name */

#endif
