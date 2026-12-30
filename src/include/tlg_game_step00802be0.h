/* src/include/tlg_game_step00802be0.h: a counted step of the sequences
 * FUN_007ff7e0 walks (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_STEP00802BE0_H
#define TLG_GAME_STEP00802BE0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* The registered "DemoState" (FUN_008068c0, 0x80a1bb; 0xf8 bytes, its global
 * D_581a3b8), whose arrays are the registered DemoObjAnim, DemoCharaAnim,
 * DemoCamAnim and DemoLightAnim. */
/* derived names: the counted steps of a sequence: two names, the one at
 * +0x28 a step's own way on (FUN_00802f10 sets it, 0x802fad), the one at
 * +0x24 the name the step before it leads to; the name at +0x34 its
 * sequence adds to its list at +0x3a8 and the one at +0xf0 it takes as its
 * own name when set (FUN_008028b0). Nothing else is traced. */
/* derived names: the array of references at +0x28 of what the pointer at
 * +0x70 of a sequence's slot (tlg_game_object016ae1c0.h) and the one at
 * +0x58 of a cue below point to, emptied by FUN_00804df0 (clear(0),
 * 0x138c8d0); the rest is not traced */
struct Links00804df0 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<Ref00503fb0<Object016b9108>> references28; /* +0x28 */
};

/* derived names: the objects of a step's four arrays as FUN_00804df0 reads
 * them (it gathers their names): the array at +0x50 holds objects with a
 * name at +0x28, the one at +0x68 cues with a name at +0x2c and links at
 * +0x58, the ones at +0x80 and +0x98 objects with a name at +0x24. Nothing
 * else of them is traced. */
struct Branch00804df0 : Object016b9108 { /* derived name */
    Name objName;                        /* +0x24: "m_objName" in the log at 0x7ff9a4 */
    Name name28;                         /* +0x28 */
    int skip;                            /* +0x2c: set, its length is not counted (FUN_00804640) */
};

struct Cue00804df0 : Object016b9108 { /* derived name */
    Name objName;                     /* +0x24 */
    int skip;                         /* +0x28: set, its length is not counted (FUN_00804640) */
    Name name2c;                      /* +0x2c */
    u8 unknown30[0x28];
    Links00804df0 *links58; /* +0x58 */
    u8 unknown60[0x8];
    Array01343a80<Name> equipmentList; /* +0x68: each "name:joint" (0x7f08fa) */
};

struct Mark00804df0 : Object016b9108 { /* derived name */
    Name name24;                       /* +0x24 */
};

extern Type00503fb0 *D_581a3b8; /* the type "DemoState" registers */

struct Step00802be0 : Object016b9108 /* derived name */
{
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    u8 unknown2c[0x8];
    Name name34;    /* +0x34 */
    Name transFunc; /* +0x38 */
    int transCond;  /* +0x3c: 1 to 6, what the state's length is (FUN_00804640) */
    float timer;    /* +0x40: that length in seconds, for 6 */
    u8 unknown44[0xc];
    Array05943280<Ref00503fb0<Branch00804df0>> branches50; /* +0x50 */
    Array05943280<Ref00503fb0<Cue00804df0>> cues68;        /* +0x68 */
    Array05943280<Ref00503fb0<Mark00804df0>> marks80;      /* +0x80 */
    Array05943280<Ref00503fb0<Mark00804df0>> marks98;      /* +0x98 */
    u8 unknownb0[0x38];
    /* +0xe8, +0xec: the length in frames FUN_00804640 gave and the
     * transCond it was for (0x7ee733 to 0x7ee76f; below zero when not asked
     * yet) */
    int wholeFrame;     /* derived name */
    int wholeFrameCond; /* derived name */
    Name namef0;        /* +0xf0 */
};

#endif
