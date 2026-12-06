/* src/include/tlg_game_record00228980.h: the record at +0x38 of the object
 * at 0x57c9390 as its update functions read it (FUN_00228980 and
 * FUN_002283a0, and FUN_00332910's record at +0x8f8; game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00228980_H
#define TLG_GAME_RECORD00228980_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the part at +0x108 of a component: a value at +0x48 its
 * flags at +0x100 choose (FUN_002283a0) */
struct Part00228980_108 { /* derived name */
    u8 unknown0[0x48];
    int unknown48; /* +0x48 */
    u8 unknown4c[0xb4];
    unsigned flags100; /* +0x100 */
};

/* derived names: a component the record updates: slot 11 its update, slot
 * 14 its update while it is held off, slot 18 a second update, each given
 * a time (none traced) */
struct Component00228980 : Component00503fb0 { /* derived name */
    virtual void slot5();                      /* derived name; not traced */
    virtual void slot6();                      /* derived name; not traced */
    virtual void slot7();                      /* derived name; not traced */
    virtual void slot8();                      /* derived name; not traced */
    virtual void slot9();                      /* derived name; not traced */
    virtual void slot10();                     /* derived name; not traced */
    virtual void slot11(float time);           /* derived name */
    virtual void slot12();                     /* derived name; not traced */
    virtual void slot13();                     /* derived name; not traced */
    virtual void slot14(float time);           /* derived name */
    virtual void slot15();                     /* derived name; not traced */
    virtual void slot16();                     /* derived name; not traced */
    virtual void slot17();                     /* derived name; not traced */
    virtual void slot18(float time);           /* derived name */

    u8 unknown8c[0x7c];
    Part00228980_108 *part108; /* +0x108 */
};

/* derived names: a component of the type D_5829020 points to (or of one
 * derived from it, tlg_game_command003e4440.h's holder): one with its int
 * at +0x440 set is not updated by FUN_00228980 */
struct Holder00228980 : Component00228980 { /* derived name */
    u8 unknown110[0x330];
    int unknown440; /* +0x440 */
};

struct Record00228980_8c8; /* derived name; not traced */
struct Record00228980_900; /* derived name; not traced */

/* derived names: the record at +0x8f8: a name at +0x28 (FUN_00332910 looks
 * the joint of that name up) */
struct Record00228980_8f8 { /* derived name */
    u8 unknown0[0x28];
    Name name28; /* +0x28 */
};

/* derived names: the record: its components at +0x28 and two records it
 * hands the time to */
struct Record00228980 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<Component00228980 *> components; /* +0x28 */
    u8 unknown40[0x888];
    Record00228980_8c8 *unknown8c8; /* +0x8c8 */
    u8 unknown8d0[0x28];
    Record00228980_8f8 *unknown8f8; /* +0x8f8 */
    Record00228980_900 *unknown900; /* +0x900 */
};

#endif
