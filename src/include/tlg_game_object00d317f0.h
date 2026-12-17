/* src/include/tlg_game_object00d317f0.h: the 0x1c160-byte object
 * FUN_00c32940 makes (`mov edi, 0x1c160; call operator new` at 0xc33167,
 * constructed by FUN_00d317f0 and kept at +0xa8 of its owner), read from
 * the constructor's bytes (game region; docs/TARGETS.md). Every name here
 * is derived: the fields' meaning is not traced. */
#ifndef TLG_GAME_OBJECT00D317F0_H
#define TLG_GAME_OBJECT00D317F0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00760920.h"
#include "tlg_game_object013b66f0.h"
#include "tlg_math.h"

/* derived names: the object's last 0x5b0 bytes: a word of flags (bit 0 set
 * at 0xd35592) in the first sixteen bytes and ninety 16-byte vectors from
 * +0x10 (read and written aligned: 0xd3559e, 0xd3b300), their grouping not
 * traced. The vectors have a constructor of their own that sets nothing, so
 * the object's constructor reaches this member before its body does. */
struct Tail00d317f0 { /* derived name */
    u32 flags;        /* +0x0 */
    Float4A rows[90]; /* +0x10 */
};

/* derived names: two words and a pointer, an 8-byte block of its own at
 * +0x20, twenty-four locked arrays from +0x28 (the twenty-third of counted
 * objects) and seven more from +0x270
 * (0x18 bytes each, their element types not traced), sixty-four 0x6e0-byte
 * records from +0x320 with their count at +0x1bb20 (FUN_00d34e50 raises
 * it), four cleared quadwords at +0x1bb28, a locked array at +0x1bb70 and
 * the 0x5b0-byte block above at the end, cleared. The constructor leaves +0x318,
 * +0x1bb5c to +0x1bb70 and +0x1bb88 to +0x1bbb0 as they are. */
struct Object00d317f0 {              /* derived name */
    u32 unknown0;                    /* +0x0 */
    u32 unknown4;                    /* +0x4 */
    void *unknown8;                  /* +0x8 */
    u64 unknown10;                   /* +0x10 */
    u64 unknown18;                   /* +0x18 */
    u64 *unknown20;                  /* +0x20: a block of its own, made cleared */
    Array01343a80<u32> arrays28[22]; /* +0x28 */
    /* +0x238: counted objects, each skipped while null or its +0x30 is
     * clear, read under the lock at +0x24c by FUN_0075de10 (0x75de79 to
     * 0x75e224) */
    Array01343a80<Counted00760920 *> objects238;
    Array01343a80<u32> array250;     /* +0x250 */
    u64 unknown268;                  /* +0x268 */
    Array01343a80<u32> arrays270[7]; /* +0x270 */
    u8 unknown318[0x8];
    Object013b66f0 records[64]; /* +0x320 */
    u32 recordCount;            /* +0x1bb20 */
    u64 unknown1bb28;           /* +0x1bb28 */
    u64 unknown1bb30;           /* +0x1bb30 */
    u64 unknown1bb38;           /* +0x1bb38 */
    u64 unknown1bb40;           /* +0x1bb40 */
    u64 unknown1bb48;           /* +0x1bb48 */
    u64 unknown1bb50;           /* +0x1bb50 */
    u32 unknown1bb58;           /* +0x1bb58 */
    u8 unknown1bb5c[0x1bb70 - 0x1bb5c];
    Array01343a80<u32> array1bb70; /* +0x1bb70 */
    u8 unknown1bb88[0x1bbb0 - 0x1bb88];
    Tail00d317f0 tail; /* +0x1bbb0 */

    Object00d317f0(); /* FUN_00d317f0 */
};

static_assert(
    __builtin_offsetof(Object00d317f0, objects238) == 0x238 &&
        __builtin_offsetof(Object00d317f0, arrays270) == 0x270 &&
        __builtin_offsetof(Object00d317f0, records) == 0x320 &&
        __builtin_offsetof(Object00d317f0, recordCount) == 0x1bb20 &&
        __builtin_offsetof(Object00d317f0, array1bb70) == 0x1bb70 &&
        __builtin_offsetof(Object00d317f0, tail) == 0x1bbb0 && sizeof(Object00d317f0) == 0x1c160,
    "the object's offsets as FUN_00d317f0 writes them, its size as 0xc33167 allocates it");

#endif
