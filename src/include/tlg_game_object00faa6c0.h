/* src/include/tlg_game_object00faa6c0.h: the object of slot 4 of the vtable
 * at 0x16d4130 (stored by FUN_00f9ab50) and what FUN_00faa6c0 is given
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00FAA6C0_H
#define TLG_GAME_OBJECT00FAA6C0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_plane00fbb4b0.h"

/* derived names: one of the records of what the argument's +0x8 points to,
 * 0x140 bytes each (FUN_00fa5620 scales its fourth argument by 0x140): a word
 * the slot-7 functions test (+0x10) and a size they compare with 1e-5 (+0x90);
 * FUN_00fa67e0 and FUN_00faa6c0 read the first record, FUN_00fa6a10 and
 * FUN_00faa8f0 the second (+0x150, +0x1d0) */
struct InfoRecord00faa6c0 { /* derived name */
    u8 unknown0[0x10];
    int unknown10; /* +0x10 */
    u8 unknown14[0x7c];
    float unknown90; /* +0x90 */
    u8 unknown94[0x140 - 0x94];
};

struct Info00faa6c0 {              /* derived name */
    InfoRecord00faa6c0 records[2]; /* the count is not traced */
};

/* derived names: the field at +0x2f0 of the record below, the slot-7
 * functions' argument: its info at +0x8, two sizes FUN_00fa67e0 and
 * FUN_00fa6a10 compare with 0 (+0x700, +0x738) and the planes appended at
 * +0x818 (the first record's) and +0x830 (the second's) */
struct Argument00faa6c0 { /* derived name */
    u8 unknown0[0x8];
    Info00faa6c0 *info; /* +0x8 */
    u8 unknown10[0x700 - 0x10];
    float unknown700; /* +0x700 */
    u8 unknown704[0x738 - 0x704];
    float unknown738; /* +0x738 */
    u8 unknown73c[0x818 - 0x73c];
    Array01343a80<Plane00fbb4b0> planes[2]; /* +0x818, +0x830 */
};

struct Record013e28e0 { /* derived name */
    u8 unknown0[0x2f0];
    Argument00faa6c0 unknown2f0; /* +0x2f0: its address is passed */
};

/* derived names: what the slot-7 functions of the classes of the vtables at
 * 0x16d41d0, 0x16d4180 and 0x16d4130 (all stored by FUN_00f9ab50) read of
 * their object, and FUN_00fa5620 of the object the first two pass: its record
 * at +0x8 and a state at +0x58 (0 to 3: 1 once the info's word is set, 3 once
 * it is clear) */
struct Object00fa5620 { /* derived name */
    u8 unknown0[8];
    Record013e28e0 *unknown8; /* +0x8 */
    u8 unknown10[0x48];
    int state; /* +0x58 */
};

struct Object00fa67e0 : Object00fa5620 { /* derived name: the class of 0x16d41d0 */
};

struct Object00fa6a10 : Object00fa5620 { /* derived name: the class of 0x16d4180 */
};

struct Object00faa6c0 : Object00fa5620 { /* derived name: the class of 0x16d4130 */
};

/* derived name: fills the planes of the object over the argument, the info's
 * record of the index (0x140 bytes each) chosen by the fourth argument (0 from
 * FUN_00fa67e0, 1 from FUN_00fa6a10); 0x11bd bytes, func_00fa5620.cpp */
void FUN_00fa5620(Object00fa5620 *self, Argument00faa6c0 *argument,
                  Array01343a80<Plane00fbb4b0> *planes, int index); /* derived name */

void FUN_00fa67e0(Object00fa67e0 *self, Argument00faa6c0 *argument); /* derived name */
void FUN_00fa6a10(Object00fa6a10 *self, Argument00faa6c0 *argument); /* derived name */
void FUN_00faa6c0(Object00faa6c0 *self, Argument00faa6c0 *argument); /* derived name */

#endif
