/* src/include/tlg_game_subtitlesystem00b753d0.h: the subtitle system's state
 * as FUN_00b75130 starts a subtitle and FUN_00b753d0 ends it (game region;
 * docs/TARGETS.md). The system's name is the script function's
 * ("SubtitleSystem.CB_End"); every other name here is derived. */
#ifndef TLG_GAME_SUBTITLESYSTEM00B753D0_H
#define TLG_GAME_SUBTITLESYSTEM00B753D0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

extern const Type00503fb0 *D_5828438; /* derived name: the type of a subtitle's lines */

/* derived names: a line of a subtitle, an object of the type at 0x5828438:
 * a name at +0x24 the system is handed (FUN_00b75570), its name at +0x2c
 * (an empty one marks a line FUN_00b75130 passes over when it looks for
 * the last; with the int at +0x4c the script function
 * "SubtitleSystem.CB_SetSound" is given it), a float at +0x30 tested for
 * more than zero, an int at +0x34 and the floats from +0x3c the state
 * takes; their meaning is not traced */
struct Line00b75130 : Object016b9108 { /* derived name */
    Name name24;                       /* +0x24 */
    u8 unknown28[0x4];
    Name name2c;     /* +0x2c */
    float unknown30; /* +0x30 */
    int unknown34;   /* +0x34 */
    u8 unknown38[0x4];
    float unknown3c; /* +0x3c */
    float unknown40; /* +0x40 */
    float unknown44; /* +0x44 */
    float unknown48; /* +0x48 */
    int unknown4c;   /* +0x4c */
};

/* derived names: the line as one of the type at 0x5828438, null when it is
 * not one */
inline Line00b75130 *asLine(Object016b9108 *object) /* derived name */
{
    return object && object->isKindOf(D_5828438) ? static_cast<Line00b75130 *>(object) : 0;
}

/* derived names: a subtitle: an int at +0x24 and its lines at +0x28 */
struct Subtitle00b75130 : Object016b9108 {            /* derived name */
    int unknown24;                                    /* +0x24 */
    Array05943280<Ref00503fb0<Object016b9108>> lines; /* +0x28 */
};

/* the first eight bytes of the state, cleared as one (`mov qword [r14],
 * 0` at 0xb753fa) apart from the three ints behind them */
struct Shown00b753d0 { /* derived name */
    int unknown0;      /* +0x0: not zero while a subtitle is shown */
    int unknown4;      /* +0x4 */
};

/* derived name: a colour, set whole (`mov dword [r14+0x38], -1` at 0xb752b9)
 * and handed whole to the GUI (`mov esi, [r14+0x48]`, FUN_00b738b0), its
 * alpha set by itself (0xb752d8) */
union Colour00b753d0 { /* derived name */
    u8 channels[4];
    unsigned packed;
};

struct SubtitleSystem00b753d0 { /* derived name */

    SubtitleSystem00b753d0()
        : shown(), unknown8(0), unknownc(0), unknown10(0), unknown14(0), unknown18(0.0f),
          unknown20(), unknown28(0), unknown30(), unknown38{{0xff, 0xff, 0xff, 0xff}},
          unknown3c(1.0f), unknown40(0.0f), unknown44(0.0f), unknown48(0.0f), unknown4c(0.0f),
          unknown50(), unknown60(0.0f), unknown64(0.0f)
    {
    }

    Shown00b753d0 shown; /* +0x0 */
    int unknown8;        /* +0x8: the index of the last line with a name, or -1 */
    int unknownc;        /* +0xc */
    int unknown10;       /* +0x10 */
    int unknown14;       /* +0x14 */
    float unknown18;     /* +0x18: the line's float at +0x30 when it is above zero */
    u8 unknown1c[0x4];
    AtomicRef0045c470<Object016b9108> unknown20; /* +0x20: the subtitle shown */
    Line00b75130 *unknown28;                     /* +0x28: its first line */
    AtomicRef0045c470<Object016b9108> unknown30; /* +0x30: what FUN_00b75570 holds */
    /* +0x38: four bytes made 0xff together (`mov dword [r14+0x38], -1`),
     * the last cleared again for a line whose float at +0x30 is above zero
     * (0xb752d8) */
    Colour00b753d0 unknown38;
    float unknown3c; /* +0x3c */
    float unknown40; /* +0x40 */
    float unknown44; /* +0x44 */
    float unknown48; /* +0x48 */
    float unknown4c; /* +0x4c */
    u8 unknown50[0x10];
    float unknown60; /* +0x60 */
    float unknown64; /* +0x64 */
};

#endif
