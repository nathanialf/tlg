/* src/include/tlg_sndx_instance.h: the sound runtime's block at 0x5a8e008 and
 * the instances its table holds (game region, the sndx runtime at 0xec18b0 to
 * 0xf15220; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_INSTANCE_H
#define TLG_SNDX_INSTANCE_H

#include "tlg_sndx_lock.h"
#include "tlg_sndx_node00ede520.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived name (leaf_00f0a310.cpp): whose values a variable is read and
 * written in; its fields are not traced */
struct Scope00f0ab60 { /* derived name */
    u8 unknown0[0x8];
};

/* derived names: an instance of the table at +0x38 of the block, 0x568 bytes
 * each (FUN_00ed88e0's `imul 0x568`; "instance" from its message
 * "sceSndxInstance%s() unknown handle (%d)" at 0x15c2dc6, in
 * sndx_instance.c by the file name at 0x15c2def) */
struct SndxInstance05a8e008 { /* derived name */
    u32 handle;               /* +0x0: the handle it is found by */
    u8 unknown4[0x8];
    /* +0xc: its users, the top bit set when it is let go (FUN_00ed88e0 takes
     * a place while the count is not negative; sndxInstanceRelease gives it
     * back) */
    s32 users;
    u8 unknown10[0x1c];
    s32 state; /* +0x2c: 3 where FUN_00ed6610 hands its value down */
    s32 unknown30;
    u8 unknown34[0x4];
    Object00efb0a0 *object; /* +0x38: its resource's object (FUN_00ed7b50) */
    u8 unknown40[0xa0];
    List00ede520 *nodes; /* +0xe0: the nodes FUN_00ed6610 hands its value down */
    u8 unknownE8[0x8];
    u16 unknownF0;
    u8 unknownF2[0x4];
    u8 unknownF6;
    u8 unknownF7;
    u8 unknownF8;
    u8 unknownF9[0x2];
    u8 unknownFB;
    u8 unknownFC[0x10];
    s32 lock10c; /* +0x10c: taken by sndxSpinLock around +0x428 */
    u8 unknown110[0x28];
    u8 unknown138; /* +0x138: bit 0x40 refused by FUN_00ed88e0 */
    u8 unknown139[0x183];
    s32 unknown2bc;
    u8 unknown2c0[0x168];
    u32 categoryFlags; /* +0x428: what GetCategoryFlags gives */
    u8 unknown42c[0x14];
    u8 unknown440; /* +0x440: not zero refused by FUN_00ed88e0 */
    u8 unknown441[0xf];
    f32 unknown450;
    f32 unknown454;
    u8 unknown458[0x10];
    u32 resources[4]; /* +0x468: resources whose objects FUN_00ed7b50 tries in turn */
    u8 unknown478[0x50];
    s32 unknown4c8;
    s32 unknown4cc;
    u8 unknown4d0[0x20];
    Scope00f0ab60 scope; /* +0x4f0: the scope its variables are written in (FUN_00ed7b50) */
    u8 unknown4f8[0x38];
    u8 xfaderMask; /* +0x530: one bit per crossfader in use (FUN_00ed7e60) */
    u8 unknown531;
    u8 unknown532;
    u8 unknown533[0x5];
    Xfader00f0d330 *xfaders; /* +0x538: D_179ef94 of them (FUN_00ed7e60) */
    u8 unknown540[0x28];
};

struct Block05a8e008 { /* derived name */
    u8 unknown0[0x38];
    SndxInstance05a8e008 *instances; /* +0x38 */
    u32 instanceCount; /* +0x40: derived name; FUN_00ed52a0 sizes its list of instances by it */
    u32 firstIndex;    /* +0x44: the index of instances[0] */
    u32 lastIndex;     /* +0x48 */
    u32 indexMask;     /* +0x4c: a handle's bits that are its index */
    u8 unknown50[0x8];
    /* +0x58: the categories' volumes, 1.0 as 16384 (FUN_00ebdeb0 exchanges one) */
    s32 categoryVolumes[32]; /* derived name */
    u8 unknownd8[0x80];
    u32 unknown158; /* +0x158: an instance's handle */
    u8 unknown15c[0x32c];
};

extern Block05a8e008 *D_5a8e008;

/* derived name: the instance of `handle` with a place taken in its users,
 * through `instance` (0 when none), -9 when there is none; `caller` the API
 * function's name for its message */
int FUN_00ed88e0(u32 handle, bool unknown1, const char *caller, SndxInstance05a8e008 **instance);

/* derived names: what FUN_00ed8280 selects instances by: flags at +0x0 (bit
 * 4 tested at 0xed8387), a pointer at +0x8 read when it is set; 32 bytes
 * (FUN_00ed52a0's frame holds one, at rbp-0x40 below the guard at rbp-0x20,
 * with only the flags stored) */
struct Filter00ed8280 { /* derived name */
    u32 flags;
    void *unknown8;
    u8 unknown10[0x10];
};

/* derived names: lists up to `capacity` instances that pass the filter into
 * `instances` and returns how many (0xed8280); FUN_00ed8520 acts on one
 * instance, its flag argument tested first. Not traced further. */
u32 FUN_00ed8280(SndxInstance05a8e008 **instances, u32 capacity, Filter00ed8280 *filter,
                 int unknown3);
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
