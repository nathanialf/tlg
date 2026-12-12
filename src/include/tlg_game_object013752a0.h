/* The classes whose vtables are at 0x16cc5b8 and 0x16cc478, built on
 * Object016c7d80 (tlg_game_object016c7d80.h). All names derived. */
#ifndef TLG_GAME_OBJECT013752A0_H
#define TLG_GAME_OBJECT013752A0_H

#include "tlg_types.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0137bcf0.h"
#include "tlg_game_object016c7d80.h"
#include "tlg_game_holder009530f0.h"
#include "tlg_game_array01343a80.h"

/* derived names: an entry of the pool's tables: two keys, the session's
 * counted reference, the next entry of its bucket or of the free list
 * (leaf_00953730.cpp reads the same entries) */
struct Entry00952eb0 {                    /* derived name */
    const void *key0;                     /* +0x0 */
    const void *key8;                     /* +0x8 */
    Ref00503fb0<Counted00c14bc0> session; /* +0x10 */
    Entry00952eb0 *next;                  /* +0x18 */
};

/* derived names: a group of the pool, 0x40 bytes: two buffers of record
 * indexes (each element an index of a 0x360-byte record, 0x137ada0), each
 * with an int beside it, chosen by the pool's +0x10 (0x137ac9d to 0x137acd7
 * clear the other buffer: `xor r10, 1`, its count at `[rdx + rdi*8 + 8]`
 * with rdi = 3 * r10, its int at `[rdx + r10*4 + 0x30]`), and a cursor into
 * a buffer (0x13776c6: `cmp ebx, edi; jae` against a buffer's count) */
struct Group00952eb0 { /* derived name */

    /* the counts and the ints cleared, the blocks kept (FUN_00952eb0's
     * first loop over the groups) */
    void reset() /* derived name */
    {
        buffers[0].removeAll();
        buffers[1].removeAll();
        cursor = 0;
        unknown30[1] = 0;
        unknown30[0] = 0;
    }

    Array05943280<u32> buffers[2]; /* +0x0 */
    int unknown30[2];              /* +0x30 */
    unsigned cursor;               /* +0x38 */
    u8 unknown3c[0x4];
};

/* derived names: the counted object at +0x20 (Object016cc6c0's) that
 * FUN_00b3d280 hands to FUN_00952eb0: its groups at +0x20, 1024 buckets of
 * entries from +0x38 (leaf_00953730.cpp's Sessions00953730 finds an entry
 * by the low 10 bits of its first key) and the free list of entries at
 * +0x2040; it holds a session at +0x18 (FUN_009530f0) */
struct Object00952eb0 : Holder009530f0 { /* derived name */
    Array05943280<Group00952eb0> groups; /* +0x20 */
    Entry00952eb0 *buckets[1024];        /* +0x38 */
    u8 unknown2038[0x8];
    Entry00952eb0 *freeList; /* +0x2040 */
    u8 unknown2048[0x8];
    int unknown2050; /* +0x2050 */
};

void FUN_00952eb0(Object00952eb0 *pool);

/* derived names: two words FUN_01376390 hands to the view as one 8-byte
 * value (`mov rcx, [r13+0x3b4]`, `mov [rax+0x560], rcx`) */
struct Pair01376390 { /* derived name */
    u32 unknown0;     /* +0x0 */
    u32 unknown4;     /* +0x4 */
};

/* derived names: eight words FUN_01376230 copies as one (`vmovups ymm0,
 * [rax+0x40]`), the first tested */
struct Settings01376230 { /* derived name */
    int unknown0;         /* +0x0 */
    u32 unknown4[7];      /* +0x4 */
};

/* The class whose vtable is at 0x16cc5b8 (config/vtables.derived.base.txt's
 * Object016cc5b8; stored by FUN_009232e0 and by its destructor 0x13752a0,
 * whose row names it, D15: the class is named for the row until the row
 * is). Its destructor's order gives the bases: its own members (the array
 * at +0x390, each reference taken out by compare-and-swap, 0x1375360, then
 * `call 0x134f620`; the block at +0x2e8 released in line), then
 * Object016c7d80's body in line with its vptrs (0x16c7d90), then 0x137be20,
 * then `add r15, 0xa0; jmp 0x137bcf0`: the dynamic base Object016c7d80 is
 * the primary at +0x0, the record Object0137bcf0 follows it at +0xa0, and
 * the bases are destroyed in the reverse of their declaration. Primary
 * slots: Object016c7d80's 0 to 6 (3 FUN_01375590, 6 pure), 7 and 8 the
 * overriders of the base at +0x30's last two. */
class Object013752a0 /* derived name */
    : public Object0137bcf0,
      public Object016c7d80
{
  public:
    virtual ~Object013752a0();

    int FUN_01376350() const;
    int FUN_01376380() const;
    void FUN_00b3d280(); /* slot 4 and slot 1 of the base at +0x38, in both vtables */

    /* +0x130 to +0x148: seven floats FUN_01376390 hands to the view, the
     * one at +0x13c its field of view in degrees (one added, then halved
     * into radians for tanf) */
    float unknown130;  /* +0x130 */
    float unknown134;  /* +0x134 */
    float unknown138;  /* +0x138 */
    float fieldOfView; /* +0x13c: derived name */
    float unknown140;  /* +0x140 */
    float unknown144;  /* +0x144 */
    float unknown148;  /* +0x148 */
    u8 unknown14c[0x1fc - 0x14c];
    float unknown1fc; /* +0x1fc: with +0x200, tested against 0 by FUN_01376390 */
    float unknown200; /* +0x200 */
    u8 unknown204[0x254 - 0x204];
    int unknown254; /* returned by FUN_01376380 */
    u8 unknown258[0x2e8 - 0x258];
    Array002e2940<u32> array2e8; /* +0x2e8: element type not traced (its block given back alone) */
    u8 unknown300[0x380 - 0x300];
    int unknown380; /* tested by FUN_01376350 */
    int unknown384; /* +0x384: FUN_01376390 hands the floats at +0x130 on when set */
    u8 unknown388[0x8];

  protected:
    Object0134f620 array390; /* +0x390 */
    u8 unknown3a8[0x3b0 - 0x3a8];
    u32 unknown3b0;          /* +0x3b0: handed to the view by FUN_01376390 */
    Pair01376390 unknown3b4; /* +0x3b4: with it */
    u8 unknown3bc[0x404 - 0x3bc];
    u32 unknown404; /* +0x404: the buffers' flags (FUN_01376390); FUN_01376230 sets bits 0 and 2 */
    /* +0x408: the place's settings, copied whole by FUN_01376230 and its
     * first word tested after the 32-byte store */
    Settings01376230 settings408;
    int unknown428; /* +0x428: the place's +0x60 (FUN_01376230) */
    int unknown42c; /* +0x42c: whether the settings' first word is set */
    int unknown430; /* +0x430: the mode's +0x58 (FUN_01376230) */
    u8 unknown434[0x440 - 0x434];
    /* 0x440 bytes (FUN_009232e0's `mov edi, 0x440` before operator new, for
     * the class below, which adds no member): the thunk 0xb3d2d0 addresses
     * its 16-byte clear from the adjusted object, which needs this class's
     * end at +0x440 and the scalar at its size - 0x38 (cookbook 14900) */
};

/* The class whose vtable is at 0x16cc478 (config/vtables.derived.base.txt),
 * over the one above: slots 3 and 6 overridden (FUN_01375860,
 * FUN_01376230), slots 9 to 15 its own. Its destructor (FUN_013755d0, the
 * deleting one FUN_01375710) is its key function. */
class Object016cc478 : public Object013752a0 /* derived name */
{
  public:
    virtual ~Object016cc478();
    int slot0(); /* slot 3, FUN_01375860; not traced */
    /* Slot 6, FUN_01376230. */
    void FUN_01376230();
    /* Slot 9, FUN_01376390: the overrider of the base at +0x28's one slot
     * (its thunk 0x1374750 calls it and returns 1, the constant folded). */
    int FUN_01376390(Context01376390 *context);
    /* Slots 10 to 12: the overriders of the base at +0x30's first three. */
    void FUN_01376650();
    int FUN_0137b9e0() const;
    int FUN_0137b9f0() const;
    /* Slot 13, FUN_0137ba00: the overrider of Object016cc450's slot 0 (the
     * base at +0x10, its thunk 0x1374700). */
    int FUN_0137ba60();
    /* Slots 14 and 15: FUN_0137c160, FUN_0137c170. */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */
};

#endif
