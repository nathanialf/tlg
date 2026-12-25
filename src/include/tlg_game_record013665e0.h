/* src/include/tlg_game_record013665e0.h: the record at +0x1330 of the class whose vtable is at
 * 0x16ac7c8 (game region; docs/TARGETS.md). Every name here is derived: the type table registers
 * no class of these fields. */
#ifndef TLG_GAME_RECORD013665E0_H
#define TLG_GAME_RECORD013665E0_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016a7620.h"
#include "tlg_math.h"

/* derived names: a record of the character (Object016ac7c8 +0x1330): FUN_013665e0 empties it, handed
 * the member's address (0x704b14, 0x71b2c7 to 0x71b34d). The character's functions read its vectors
 * one by one, each its own field: +0x40 and +0x50 at 0x71fb6e, +0x70 to +0xa0 at 0x721a94, +0x90 and
 * +0xb0 at 0x762b34, +0xd0 and +0xe0 at 0x71fd57, +0x130 at 0x74cc9d. INFERRED: the type of every
 * vector no function written reads (four floats, aligned, as the ones read are); the reset writes
 * each as four words */
struct Record013665e0 { /* field names derived */
    /* +0x0: set while the body is put back; the step keeps what it was (0x721a94 to 0x721ad1) */
    int state;
    /* +0x8, +0x20: the messages of the third queue of the kind D_5826494: the rigid body's and
     * those of the object at +0x12c0 of the character (0x71f842, 0x71f87c) */
    RefArray0134f620<Object016a7620> bodyMessages;
    RefArray0134f620<Object016a7620> objectMessages;
    u8 unknown38[0x8];
    /* +0x40, +0x50: where the character's shape stands and how it is turned, as FUN_01368190 is
     * handed them; each read by one unaligned load (0x71fb6e, 0x71fb55) */
    Float4 shapePosition;
    Float4 shapeRotation;
    Float4A unknown60;
    Float4A unknown70;
    Float4A unknown80;
    Float4A unknown90;
    Float4A unknowna0;
    Float4A unknownb0;
    Float4A unknownc0;
    /* +0xd0, +0xe0: the ends of the segment the fall detectors are given, about the place unless
     * the state is set (0x721b3e to 0x721bd8) */
    Float4A fallFrom;
    Float4A fallTo;
    Float4A unknownf0;
    Float4A unknown100;
    Float4A unknown110;
    void *unknown120;
    u8 unknown128[0x8];
    Float4A unknown130;
    Float4A unknown140;
    int unknown150;

    /* the record emptied, its vectors the w axis (leaf_013665e0.cpp) */
    void reset();
};

static_assert(offsetof(Record013665e0, bodyMessages) == 0x8 &&
                  offsetof(Record013665e0, objectMessages) == 0x20 &&
                  offsetof(Record013665e0, shapePosition) == 0x40 &&
                  offsetof(Record013665e0, unknown70) == 0x70 &&
                  offsetof(Record013665e0, fallFrom) == 0xd0 &&
                  offsetof(Record013665e0, unknown120) == 0x120 &&
                  offsetof(Record013665e0, unknown130) == 0x130 &&
                  offsetof(Record013665e0, unknown150) == 0x150 && sizeof(Record013665e0) == 0x160,
              "Record013665e0");

#endif
