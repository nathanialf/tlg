/* src/include/tlg_sndx_instance.h: the sound runtime's block at 0x5a8e008 and
 * the instances its table holds (game region, the sndx runtime at 0xec18b0 to
 * 0xf15220; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_INSTANCE_H
#define TLG_SNDX_INSTANCE_H

#include "tlg_sndx_lock.h"
#include "tlg_sndx_node00ede520.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

struct SndxInstance05a8e008;

/* derived names: a place in the block's chain of instances: the instance at
 * +0x10 (the block's first at its +0x10, each instance's next at its +0x18) */
struct InstanceLink05a8e008 { /* derived name */
    InstanceLink05a8e008 *next;
    InstanceLink05a8e008 *prev;     /* +0x8 */
    SndxInstance05a8e008 *instance; /* +0x10 */
};

/* derived names: an instance of the table at +0x38 of the block, 0x568 bytes
 * each (FUN_00ed88e0's `imul 0x568`; "instance" from its message
 * "sceSndxInstance%s() unknown handle (%d)" at 0x15c2dc6, in
 * sndx_instance.c by the file name at 0x15c2def) */
struct SndxInstance05a8e008 { /* derived name */
    /* +0x0: the handle it is found by. volatile: the lookup walks the table
     * while the runtime's other threads take and free its places (0xed8979:
     * `mov eax, [r8]; cmp eax, r9d`, never folded into the compare), and
     * FUN_00ee5010 reads it in order, 0xee5224 kept behind the read at
     * 0xee521b. A track's trace names it (FUN_00ee5650) */
    volatile u32 handle;
    s32 unknown4;
    u32 index; /* +0x8: its place in the block's instances (0xed4feb) */
    /* +0xc: its users, the top bit set when it is let go (FUN_00ed88e0 takes
     * a place while the count is not negative; sndxInstanceRelease gives it
     * back) */
    s32 users;
    InstanceLink05a8e008 link; /* +0x10: its place in the block's chain, or in its free list */
    u8 unknown28[0x4];
    /* +0x2c: 3 where FUN_00ed6610 hands its value down; set to 5 by
     * FUN_00ed6740 under the instance's lock. volatile: the runtime's threads
     * change it, and both readers read it without the lock, each read a load
     * of its own before the compare (0xed6684, 0xed67b8: `mov eax, [r+0x2c];
     * cmp eax, 3`, never folded into the compare) */
    volatile s32 state;
    s32 unknown30; /* +0x30: negative marks the instance in bit 9 of +0xf0 (FUN_00ed6740) */
    s32 unknown34; /* +0x34: what FUN_00ed8280's filter compares with its +0x4 */
    Object00efb0a0 *object; /* +0x38: its resource's object (FUN_00ed7b50) */
    /* +0x40: an offset from the object's base: its name (0: no name;
     * FUN_00ed8280), where its setting's data lies in the resource
     * (FUN_00ed8a80); +0x48 the same for a record of kind 9 */
    s64 unknown40;
    s64 unknown48;
    u8 unknown50[0x10];
    /* +0x60: derived name: what its player is made from: FUN_00ed5f20 sets the kind and the
     * request and hands it to FUN_00edbff0 (0xed61ca, 0xed61da, 0xed635c) */
    RequestSetup00edf320 setup;
    u8 unknown90[0x40];
    /* +0xd0: flags; 0x20: its players' crossfaders are left alone; 0x80: its
     * players' +0xb3 is set (FUN_00edd0c0: `test byte ptr [rdx+0xd0], 0x80`,
     * a bit test of a word wider than a byte); bit 15 tested by FUN_00ed8280's
     * filter (narrowed to `test byte ptr [r15+0xd1], 0x80`: a byte's bit 7
     * would be a sign test);
     * bit 12 set from bit 3 of the setting's flags (FUN_00ed8a80) */
    u32 flags;
    u8 unknownD4[0x4];
    /* +0xd8: its players that have no parent (FUN_00edd0c0); FUN_00ed6610
     * hands its value down them */
    PlayerLink00edc860 players;
    /* +0xf0: bit 8 set and bit 2 cleared, bit 9 set, under the lock at
     * +0x10c (FUN_00ed6740) */
    u16 unknownF0;
    u8 unknownF2; /* 1: unknown498 is set, 2: unknown488 is (0xee67a1, 0xee6929) */
    /* +0xf3: the setting's byte at +0x4; what FUN_00ed8280's filter compares
     * with its +0x14 */
    u8 unknownF3;
    u8 unknownF4;
    u8 streamPool; /* +0xf5: the id of the pools its streams take a block from (0xef6788) */
    u8 unknownF6;  /* +0xf6: 1 once a transition starts (0xee7cde) */
    u8 unknownF7;
    u8 unknownF8;
    u8 unknownF9; /* +0xf9: set by bit 1 of the setting's flags */
    u8 unknownFA; /* +0xfa: set by bit 2 */
    u8 unknownFB;
    u8 unknownFC; /* +0xfc: set by bit 4 */
    u8 unknownFD[0x3];
    /* +0x100: the index of its request in the object (0xed60ba); what FUN_00ed8280's filter
     * compares with its +0x18 */
    u32 unknown100;
    s32 unknown104; /* +0x104: added to its waveforms' priorities (0xef6e19) */
    u8 unknown108[0x4];
    s32 lock10c; /* +0x10c: taken by sndxSpinLock around +0x428 */
    /* +0x110: its parameters (FUN_00ed8a80 sets them by FUN_00edb7d0);
     * FUN_00ed88e0 refuses an instance whose byte at their +0x28 has bit 0x40 */
    Parameters00edb7d0 parameters;
    /* +0x29c: derived name: the parameters its players play with: parameter 21 their rate
     * (0xed64d1, 0xed64db). The instance's reset (FUN_00ed6740) clears their `changed`
     * (+0x2ac), tests bit 6 of their +0x28 (+0x2c4) and copies it to their +0x29 */
    Parameters00edb7d0 playing;
    u32 categoryFlags; /* +0x428: what GetCategoryFlags gives */
    f32 unknown42c;    /* +0x42c: the setting's u16 at +0x6, 1.0 as 16384 */
    f32 unknown430;    /* +0x430: a factor of its gain (FUN_00ed8520) */
    u8 unknown434[0x4];
    void *userData; /* +0x438: handed to the resource it registers (FUN_00edf320) */
    u8 unknown440;  /* +0x440: not zero refused by FUN_00ed88e0 */
    u8 unknown441[0x3];
    f32 unknown444; /* +0x444: the gain's last factor (FUN_00ed8520) */
    u8 unknown448[0x8];
    f32 unknown450;
    f32 unknown454;
    /* +0x458: told a track's markers (kind 16, FUN_00ee22d0) and its loops'
     * turns (FUN_00ee0190); may be null */
    int (*notify)(u32 id, u32 kind, s32 value, u32 unknown3, const char *name, void *context);
    void *notifyContext; /* +0x460 */
    /* +0x468: resources whose objects FUN_00ed7b50 tries in turn; by a channel's
     * bank, the one of the players a MIDI note makes, negative for the track's
     * own (FUN_00ee4c50, 0xee4dc9 to 0xee4dd2: signed) */
    s32 resources[4];
    /* +0x478, +0x480: derived names: the rates its tracks are told, summed: one set back at a
     * loop's turn (FUN_00ee0190), one never (FUN_00ee10d0, 0xee2169) */
    f64 time;
    f64 unknown480;
    u8 unknown488[0x10];
    PlacementWords00ed4be0 unknown498; /* +0x498: its own (0xed505b) */
    u8 unknown4a8[0x10];
    u8 unknown4b8[0x10]; /* +0x4b8: its waveforms' parts' where +0xf2 has bit 8 (0xef7191) */
    f32 unknown4c8;      /* +0x4c8: what +0x4cc came to (FUN_00ed6610) */
    f32 unknown4cc;      /* +0x4cc: the highest peak of its submixers (0xee704d, 0xee7055) */
    u8 unknown4d0[0x10];
    /* +0x4e0, +0x4e1: derived names: the MIDI statuses `notify` is told of, both ends in, 0 for
     * none (kind 0x20, FUN_00ee10d0, 0xee1866) */
    u8 firstStatus;
    u8 lastStatus;
    /* +0x4e2, +0x4e3: derived names: the MIDI controllers `notify` is told of, both ends in
     * (kind 0x21, FUN_00ee5010, 0xee50a4) */
    u8 firstController;
    u8 lastController;
    u8 unknown4e4[0x4];
    Object00f00860 *messages; /* +0x4e8: derived name: the MIDI messages sent to it (0xee1228) */
    /* +0x4f0: the scope its variables are written in (FUN_00ed7b50), its
     * crossfaders' read in (FUN_00ede120) */
    Scope00f0ab60 scope;
    u8 xfaderMask; /* +0x530: one bit per crossfader in use (FUN_00ed7e60) */
    u8 unknown531;
    u8 unknown532;
    u8 unknown533[0x5];
    Xfader00f0d330 *xfaders; /* +0x538: D_179ef94 of them (FUN_00ed7e60) */
    u8 unknown540[0x10];
    s32 unknown550; /* +0x550: a count FUN_00ed6740 takes one from while it is positive; -1 too keeps the instance */
    u8 unknown554[0x4];
    f32 unknown558; /* +0x558: 1 over a record of kind 0x42's positive value */
    u32 unknown55c; /* +0x55c: a record of kind 0x43's value */
    u8 unknown560[0x8];
};

static_assert(offsetof(SndxInstance05a8e008, parameters) == 0x110, "parameters");
static_assert(offsetof(SndxInstance05a8e008, xfaderMask) == 0x530, "after the scope");
static_assert(offsetof(SndxInstance05a8e008, playing) == 0x29c, "after the parameters");
static_assert(sizeof(SndxInstance05a8e008) == 0x568, "imul 0x568");
static_assert(offsetof(SndxInstance05a8e008, link) == 0x10, "its place in the chain");
static_assert(offsetof(SndxInstance05a8e008, unknown40) == 0x40, "the name");
static_assert(offsetof(SndxInstance05a8e008, setup) == 0x60, "its player's setup");
static_assert(offsetof(SndxInstance05a8e008, flags) == 0xd0, "the filter's bit 15");
static_assert(offsetof(SndxInstance05a8e008, unknownF3) == 0xf3, "the filter's +0x14");
static_assert(offsetof(SndxInstance05a8e008, unknown100) == 0x100, "the filter's +0x18");
static_assert(offsetof(SndxInstance05a8e008, lock10c) == 0x10c, "the spin lock");
static_assert(offsetof(SndxInstance05a8e008, categoryFlags) == 0x428, "the category flags");
static_assert(offsetof(SndxInstance05a8e008, unknown550) == 0x550, "the kept count");

/* derived names: the instance's spin lock taken and given back */
inline void sndxInstanceLock(SndxInstance05a8e008 *instance)
{
    SNDX_SPIN_LOCK(&instance->lock10c);
}

inline void sndxInstanceUnlock(SndxInstance05a8e008 *instance)
{
    sndxSpinUnlock(&instance->lock10c);
}

/* derived names: a category's fade, 20 bytes: the value it is at, at +0x8 */
struct SndxFade05a8e008 { /* derived name */
    f32 unknown0;
    f32 unknown4;
    f32 current; /* +0x8 */
    f32 unknownc;
    s32 unknown10;
};

/* derived names: a setting an instance takes (FUN_00ed8a80): flags, a byte, a
 * 16-bit volume (1.0 as 16384), a self-relative offset into the resource at
 * +0xc, then from +0x10 a chain of records, each its kind, a count, the
 * self-relative offset of the next (0 ends the chain) and its values */
struct Send00ed8a80 { /* derived name: a record of kind 2's entry, 8 bytes */
    u8 unknown0;
    u8 unknown1;
    u16 unknown2;
    u16 unknown4; /* 1.0 as 16384 */
    u16 unknown6; /* 1.0 as 4096 */
};

struct Place00ed8a80 { /* derived name: a record of kind 3's entry, 4 bytes */
    u8 index;
    u8 unknown1;
    u16 unknown2; /* 1.0 as 16384 */
};

struct Record00ed8a80 { /* derived name */
    u8 kind;
    u8 count;
    s16 next2; /* +0x2: from this field to the next record, 0 for none */

    union {
        Send00ed8a80 sends[1];   /* kind 2 */
        Place00ed8a80 places[1]; /* kind 3 */
        u8 byteValue;            /* kind 7 */
        f32 floatValue;          /* kinds 0x41 and 0x42 */
        u32 wordValue;           /* kind 0x43 */
        s32 offset;              /* kind 9: self-relative, 0 for none */
    };

    const Record00ed8a80 *next() const
    {
        return next2 != 0
                   ? reinterpret_cast<const Record00ed8a80 *>(next2 + reinterpret_cast<s64>(&next2))
                   : 0;
    }
};

struct Setting00ed8a80 { /* derived name */
    u32 flags;
    u8 unknown4;
    u8 unknown5;
    u16 volume; /* +0x6: 1.0 as 16384 */
    u8 unknown8[0x4];
    s32 offsetC;          /* +0xc: self-relative, 0 for none */
    Record00ed8a80 first; /* +0x10 */
};

/* derived names: which of a count of buffers are taken, a bit each (0xed51df) */
struct Buffers00ed4be0 { /* derived name */
    u32 *taken;
    u32 count; /* +0x8 */
    u32 unknownc;
};

struct Block05a8e008 { /* derived name */
    /* +0x0: sndxReadLock's around the chain of instances (FUN_00ed8280). volatile: other threads
     * change it, and the block's pointer is loaded again behind its store (0xed4f4c, 0xed4f52) */
    volatile s32 readers;
    InstanceLink05a8e008 used; /* +0x8: the chain of instances in use, the newest at its next */
    InstanceLink05a8e008 free; /* +0x20: the instances not in use */
    SndxInstance05a8e008 *instances; /* +0x38 */
    u32 instanceCount; /* +0x40: derived name; FUN_00ed52a0 sizes its list of instances by it */
    u32 firstIndex;    /* +0x44: the index of instances[0] */
    u32 lastIndex;     /* +0x48 */
    u32 indexMask;     /* +0x4c: a handle's bits that are its index */
    u32 handleShift;   /* +0x50: a handle's bits above its index (0xed4fa6) */
    /* +0x54: every instance's, 1.0 as 16384 (FUN_00ed8520). volatile: the block's pointer is
     * loaded again behind its store (0xed4d60, 0xed4d7e) */
    volatile s32 volume;
    /* +0x58: the categories' volumes, 1.0 as 16384. volatile: FUN_00ebdeb0 exchanges one
     * (`lock cmpxchg` at 0xebdfc6) while other threads read it (0xed8694) */
    volatile s32 categoryVolumes[32]; /* derived name */
    /* +0xd8: the categories' levels, 1.0 as 16384; bit 16 set: the low 16
     * bits replace the volume and the fade. volatile: FUN_00ed8520 reads the
     * word again for its value after testing the bit (0xed8687, 0xed86b1) */
    volatile s32 categoryLevels[32]; /* derived name */
    u32 unknown158; /* +0x158: an instance's handle; -1 for none, else only it is heard */
    u8 unknown15c[0x4];
    u16 unknown160[32];
    u16 unknown1a0[32]; /* +0x1a0: the instances but one, for each category (0xed4dc1) */
    /* +0x1e0: read and dropped before a category's volume is taken
     * (0xebe14f). volatile: the read stays with no use of its value */
    volatile s32 unknown1e0;
    s32 lock1e4; /* +0x1e4: derived name; sndxSpinLock's (0xebe176) */
    s32 unknown1e8;
    SndxFade05a8e008 categoryFades[32]; /* +0x1ec: derived name (FUN_00ed5340 runs them) */
    s32 unknown46c;                     /* +0x46c */
    Buffers00ed4be0 *buffers;           /* +0x470: which of the buffers are taken */
    u8 *bufferMemory;                   /* +0x478: derived name; bufferCount of bufferSize bytes */
    u32 bufferSize;                     /* +0x480 */
    u32 bufferCount;                    /* +0x484 */
};

static_assert(offsetof(Block05a8e008, categoryLevels) == 0xd8, "the categories' levels");
static_assert(offsetof(Block05a8e008, categoryFades) == 0x1ec, "the categories' fades");
static_assert(offsetof(Block05a8e008, unknown46c) == 0x46c, "after the fades");
static_assert(sizeof(Block05a8e008) == 0x488, "the block");
static_assert(offsetof(SndxInstance05a8e008, unknown444) == 0x444, "the gain's last factor");

extern Block05a8e008 *D_5a8e008;

/* derived name: the instance of `handle` with a place taken in its users,
 * through `instance` (0 when none), -9 when there is none; `caller` the API
 * function's name for its message */
int FUN_00ed88e0(u32 handle, bool unknown1, const char *caller, SndxInstance05a8e008 **instance);

/* derived names: what FUN_00ed8280 selects instances by: flags at +0x0
 * (bit 0 every instance; bit 2 a name pattern at +0x8, matched by
 * FUN_00ed1fc0; bit 1 the instance's +0x34 equal to +0x4; bit 3 a category
 * in common with +0x10; bit 31 the instance's bit 7 at +0xd1; bit 4 its
 * +0x34, +0xf3 and +0x100 equal to +0x4, +0x14 and +0x18); 32 bytes
 * (FUN_00ed52a0's frame holds one, at rbp-0x40 below the guard at rbp-0x20,
 * with only the flags stored) */
struct Filter00ed8280 { /* derived name */
    u32 flags;
    s32 unknown4;
    const char *pattern; /* +0x8 */
    u32 categories;      /* +0x10 */
    s32 unknown14;
    s32 unknown18;
    /* +0x1c: padding, no member (FUN_00f0b180's frame: the filter's slot,
     * shared with its query, is laid out with the frame's other
     * address-taken locals, not first as a struct holding an array is) */
};

/* derived names: lists up to `capacity` instances that pass the filter into
 * `instances` and returns how many (0xed8280); FUN_00ed8520 acts on one
 * instance, its flag argument tested first. Not traced further. */
u32 FUN_00ed8280(SndxInstance05a8e008 **instances, u32 capacity, Filter00ed8280 *filter,
                 bool skipHeld);
void FUN_00ed8520(SndxInstance05a8e008 *instance, bool unknown1);

/* one user more of `instance`, false when it is let go (the count
 * negative); the value read and the one written are volatile as in
 * sndxInstanceRelease below (0xed8950) */
inline bool sndxInstanceAcquire(SndxInstance05a8e008 *instance) /* derived name */
{
    /* volatile: the count other threads change, as read (see below) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see below) */
    volatile s32 next;
    do {
        const s32 count = instance->users;
        current = count;
        if (count < 0)
            return false;
        next = current + 1;
    } while (sndxCompareAndSwap(&instance->users, current, next) != current);
    return true;
}

/* one user less of `instance`, its top bit kept. The value read and the one
 * written are volatile as in sndxStepCallers: the count is changed by every
 * thread that holds the instance, and each site keeps both in the frame (one
 * load per mention: 0xed7ac0, 0xed81f0, 0xed89c0, 0xef6f80). */
inline void sndxInstanceRelease(SndxInstance05a8e008 *instance) /* derived name */
{
    /* volatile: the count other threads change, as read (see above) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    do {
        current = instance->users;
        next = (current & 0x80000000) | ((current & 0x7fffffff) - 1);
    } while (sndxCompareAndSwap(&instance->users, current, next) != current);
}

#endif
