/* src/include/tlg_sndx_player.h: what a player of the sound runtime holds
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md):
 * its parameters (FUN_00edb7d0) and its crossfaders (sndx_xfader.c). Every
 * name here is derived. */
#ifndef TLG_SNDX_PLAYER_H
#define TLG_SNDX_PLAYER_H

#include <stddef.h>

#include "tlg_types.h"

struct Object00efb0a0;

/* derived names: the parameters' marks: one bit per parameter in two sets
 * (+0x0 and +0x10) and one per group in two words (+0x20, +0x24); the
 * values follow at the offsets the table gives (the last ends at +0x18c, a
 * player's slots follow it at its +0x248). FUN_00edca40 fills a copy of a
 * sound's on the stack (FUN_00f0b5d0) */
struct Parameters00edb7d0 { /* derived name */
    u32 dirty[4];
    u32 changed[4];    /* +0x10 */
    u32 dirtyGroups;   /* +0x20 */
    u32 changedGroups; /* +0x24 */
    /* +0x28: cleared by FUN_00edca40; an instance whose own has bit 0x40 is
     * refused by FUN_00ed88e0 */
    u8 unknown28;
    u8 unknown29; /* +0x29: cleared by FUN_00edca40 */
    u8 unknown2a[0x42];
    f32 unknown6c; /* +0x6c: parameter 17 */
    u8 unknown70[0x8];
    f32 unknown78; /* +0x78: parameter 20 */
    f32 unknown7c; /* +0x7c: parameter 21, the rate a player's time runs at (FUN_00ede120) */
    u8 unknown80[0xa4];
    s8 places[8]; /* +0x124: parameters 75 to 82, a byte each (kind 0) */
    u8 unknown12c[0x60];

    /* derived name: whether parameter `id` has been set */
    bool isSet(u32 id) const
    {
        return dirty[id >> 5] & (1u << (id & 31));
    }

    f32 value(u32 id) const; /* derived name */
};

static_assert(offsetof(Parameters00edb7d0, unknown78) == 0x78, "parameter 20");
static_assert(offsetof(Parameters00edb7d0, places) == 0x124, "parameters 75 to 82");

struct Sound00edca40; /* derived name */

void FUN_00edb7d0(Parameters00edb7d0 *self, u32 id, f32 value); /* derived name */
/* derived name: a sound's parameters as they stand */
void FUN_00edca40(Sound00edca40 *sound, Parameters00edb7d0 *parameters); /* derived name */

/* derived names: how one of the 107 parameters is stored (the table at
 * 0x1520fb0, 16 bytes each): its kind (0 a byte, 1 to 3 a float kept in
 * its range, 4 a float wrapped into [-1, 1)), the group it marks, its offset
 * in the parameters, a default and its range */
struct ParameterInfo00edb7d0 { /* derived name */
    u8 kind;
    u8 group;
    u16 offset;
    f32 initial; /* +0x4 */
    f32 min;     /* +0x8 */
    f32 max;     /* +0xc */
};

extern const ParameterInfo00edb7d0 D_1520fb0[];

/* derived name: parameter `id` (at most 106) as it is set, or the table's
 * default until it is first set */
inline f32 Parameters00edb7d0::value(u32 id) const
{
    const ParameterInfo00edb7d0 *info = &D_1520fb0[id];
    if (!isSet(id))
        return info->initial;
    const u8 *field = reinterpret_cast<const u8 *>(this) + info->offset;
    f32 value = 0.0f;
    switch (info->kind) {
    case 0:
        value = *reinterpret_cast<const s8 *>(field);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        value = *reinterpret_cast<const f32 *>(field);
        break;
    }
    return value;
}

/* derived name: the value kept in [min, max] */
static inline f32 clampValue(f32 value, f32 min, f32 max) /* derived name */
{
    return value < min ? min : (value > max ? max : value);
}

/* derived name: a value wrapped into [-1, 1) (a parameter of kind 4) */
static inline f32 wrapValue(f32 value) /* derived name */
{
    const f32 turns = (value + 1.0f) * 0.5f;
    const f32 fraction = turns - static_cast<int>(turns);
    const f32 wrapped = turns >= 0.0f ? fraction : fraction + 1.0f;
    return wrapped * 2.0f - 1.0f;
}

/* derived names: a control change of a player's parameter (FUN_00eddac0):
 * the value reached over `time` seconds, the part of it already done */
struct Control00ee5c10 { /* derived name */
    s32 parameter;       /* +0x0 */
    float time;          /* +0x4: seconds */
    float value;         /* +0x8 */
    float fade;          /* +0xc */
};

/* derived names: a step a crossfader has taken from the record at
 * 0x5aa21e8 (leaf_00f0d0f0.cpp) */
struct Step00f0d330 {   /* derived name */
    Step00f0d330 *next; /* +0x0 */
    float from;         /* +0x8: where the value it smooths was when the crossfader last moved */
    float value;        /* +0xc */
};

/* derived names: a crossfader (sndx_xfader.c, named by the file's report
 * FUN_00f0dcc0): the object it holds a place in, its crossfade's place in
 * the object's resource and the steps it has taken from the record */
struct Xfader00f0d330 {     /* derived name */
    Object00efb0a0 *object; /* +0x0 */
    s64 xfade;              /* +0x8: from the object's base */
    u16 position;           /* +0x10: of 32768; 0xffff while it is idle */
    u16 remaining;          /* +0x12: what is left of the move it is making */
    u8 unknown14[0x4];
    Step00f0d330 *steps; /* +0x18 */
};

void FUN_00f0d330(Xfader00f0d330 *xfader); /* derived name */

int FUN_00f0d120(Xfader00f0d330 *xfader, u32 id, u32 group, u32 key,
                 const char *name); /* derived name */

#endif
