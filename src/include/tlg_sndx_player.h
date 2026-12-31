/* src/include/tlg_sndx_player.h: what a player of the sound runtime holds
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md):
 * its parameters (FUN_00edb7d0) and its crossfaders (sndx_xfader.c). Every
 * name here is derived. */
#ifndef TLG_SNDX_PLAYER_H
#define TLG_SNDX_PLAYER_H

#include <stddef.h>

#include "tlg_sndx_arena.h"
#include "tlg_sndx_variable.h"
#include "tlg_types.h"

struct Object00efb0a0;
struct Object00f00860;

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
     * refused by FUN_00ed88e0. A player's states (its +0xe4; FUN_00edd740):
     * bit 1 or 2 one of two exclusive states, the others one bit per state */
    u8 unknown28;
    u8 unknown29; /* +0x29: cleared by FUN_00edca40 */
    u8 unknown2a[0x42];
    f32 unknown6c; /* +0x6c: parameter 17 */
    u8 unknown70[0x8];
    f32 unknown78; /* +0x78: parameter 20 */
    /* +0x7c: parameter 21, the rate a player's time runs at (FUN_00ede120)
     * and the one its children's is scaled by (FUN_00ede020) */
    f32 unknown7c;
    u8 unknown80[0xa4];
    s8 places[8]; /* +0x124: parameters 75 to 82, a byte each (kind 0) */
    u8 unknown12c[0x60];

    /* derived name: whether parameter `id` has been set */
    bool isSet(u32 id) const
    {
        return dirty[id >> 5] & (1u << (id & 31));
    }

    /* derived name: 0xee6f20 and 0xef83d0 */
    bool isChanged(u32 id) const
    {
        return changed[id >> 5] & (1u << (id & 31));
    }

    f32 value(u32 id) const; /* derived name */
};

static_assert(offsetof(Parameters00edb7d0, unknown78) == 0x78, "parameter 20");
static_assert(offsetof(Parameters00edb7d0, places) == 0x124, "parameters 75 to 82");

struct Player00edd500;

void FUN_00edb7d0(Parameters00edb7d0 *self, u32 id, f32 value); /* derived name */
/* derived name: a sound's parameters as they stand */
void FUN_00edca40(Player00edd500 *player, Parameters00edb7d0 *parameters); /* derived name */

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

/* The player itself (sndx_player.c), its links, ramps, slots and pool. */
struct Player00edd500;
struct Ramp00eddac0;

/* derived names: a link of the runtime's lists: the next and previous links
 * and the ramp that holds it (0 in a list's own head) */
struct RampLink00eddac0 {   /* derived name */
    RampLink00eddac0 *next; /* +0x0 */
    RampLink00eddac0 *prev; /* +0x8 */
    Ramp00eddac0 *ramp;     /* +0x10 */
};

/* derived names: a link of a player (the same three words as a ramp's): the
 * next and previous links and the player that holds it */
struct PlayerLink00edc860 {   /* derived name */
    PlayerLink00edc860 *next; /* +0x0 */
    PlayerLink00edc860 *prev; /* +0x8 */
    Player00edd500 *player;   /* +0x10 */
};

/* derived name: a link alone in its list (0xedbd53, 0xedbda1, 0xedbe47, 0xedbedb,
 * 0xed4f61) */
template <class Link> static inline void linkInit(Link *link) /* derived name */
{
    link->next = link;
    link->prev = link;
}

/* derived name: the link taken out of its list, left linked to itself */
template <class Link> static inline void linkRemove(Link *link) /* derived name */
{
    Link *next = link->next;
    if (next != link) {
        next->prev = link->prev;
        link->prev->next = next;
        link->prev = link;
        link->next = link;
    }
}

/* derived name: the link put first in the list of `head` */
template <class Link> static inline void linkInsert(Link *head, Link *link) /* derived name */
{
    link->next = head->next;
    link->prev = head;
    link->next->prev = link;
    link->prev->next = link;
}

/* derived name: the link moved into the list of `head`, first */
template <class Link> static inline void linkMove(Link *head, Link *link) /* derived name */
{
    linkRemove(link);
    linkInsert(head, link);
}

/* derived names: a parameter of a player moving from one value to another
 * over a time (FUN_00eddac0) */
struct Ramp00eddac0 {       /* derived name */
    RampLink00eddac0 link;  /* +0x0 */
    Player00edd500 *player; /* +0x18 */
    u32 id;                 /* +0x20 */
    f32 from;               /* +0x24 */
    f32 to;                 /* +0x28 */
    f32 fade;               /* +0x2c */
    f32 time;               /* +0x30 */
    f32 rate;               /* +0x34: 1 / time */
};

/* derived names: a loop of a track's sequence (FUN_00ee22d0 begins one,
 * FUN_00ee0190 ends its turns and sets the owner's time back) */
struct Loop00ee0190 {      /* derived name */
    f64 time;              /* +0x0: the owner's when it began (0xee2055) */
    s64 position;          /* +0x8: where a turn begins in the sequence */
    u8 unknown10;          /* +0x10: tested by FUN_00ee0190 (0xee04c4) */
    s32 count;             /* +0x14: the turns left, -1 for a loop without an end */
    const char *unknown18; /* +0x18: the name its turns are told by, `unknown20` characters */
    u32 unknown20;         /* +0x20 */
};

/* derived names: what a player's first pointer leads to, as FUN_00edd500
 * reads it */
struct Owner00edd500 { /* derived name */
    /* +0x0: named in a track's trace (FUN_00ee5650). volatile: this record has the layout of
     * SndxInstance05a8e008 (+0x0, +0x38, +0xd0, +0xd8), whose handle at +0x0 is read as a
     * volatile (0xed8979); here its read stays behind the data's (0xee521b, 0xee5224,
     * FUN_00ee5010) */
    volatile u32 id;
    u8 unknown4[0x34];
    /* +0x38: the object its players' resource holds, one user of it (FUN_00edf320 takes it,
     * FUN_00edf120 gives it back) */
    Object00efb0a0 *object;
    u8 unknown40[0x90];
    /* +0xd0: 0x20: its players' crossfaders are left alone; 0x80: its
     * players' +0xb3 is set (FUN_00edd0c0: `test byte ptr [rdx+0xd0], 0x80`,
     * a bit test of a word wider than a byte) */
    u32 flags;
    u8 unknownd4[0x4];
    PlayerLink00edc860 players; /* +0xd8: its players that have no parent (FUN_00edd0c0) */
    u8 unknownf0[0x2];
    u8 unknownf2; /* 1: unknown498 is set, 2: unknown488 is (0xee67a1, 0xee6929) */
    u8 unknownf3[0x438 - 0xf3];
    void *userData; /* +0x438: handed to the resource it registers (FUN_00edf320) */
    u8 unknown440[0x18];
    /* +0x458: told a track's markers (kind 16, FUN_00ee22d0) and its loops'
     * turns (FUN_00ee0190); may be null */
    int (*notify)(u32 id, u32 kind, s32 value, u32 unknown3, const char *name, void *context);
    void *notifyContext; /* +0x460 */
    /* +0x468: derived name: the id of the players a MIDI note makes, by the channel's bank;
     * negative for the track's own (FUN_00ee4c50, 0xee4dc9) */
    s32 bankIds[4];
    /* +0x478, +0x480: derived names: the rates its tracks are told, summed: one set back at a
     * loop's turn (FUN_00ee0190), one never (FUN_00ee10d0, 0xee2169) */
    f64 time;
    f64 unknown480;
    u8 unknown488[0x10];
    u8 unknown498[0x34];
    f32 unknown4cc; /* the highest peak of its submixers (0xee7055) */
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
    Scope00f0ab60
        scope; /* +0x4f0: the scope its crossfaders' variables are read in (FUN_00ede120) */
};

/* derived names: the markers a track plays between (negative for the
 * sequence's own end); the third word is a command's third operand
 * (0xee26db), the last one 0 */
struct Range00ee0d50 { /* derived name */
    s32 first;         /* +0x0 */
    s32 last;          /* +0x4 */
    s32 unknown8;      /* +0x8 */
    s32 unknownc;      /* +0xc */
};

/* derived names: the key FUN_00efb300 looks a sound up by in an object */
struct SoundKey00ee5950 { /* derived name */
    u16 unknown0;         /* 1 for a sound of the object, 0 for a MIDI one (0xee4b1c, 0xee4b83) */
    u16 first;
    u16 note;     /* +0x4: the sound's own is taken from it (0xedc39b) */
    u16 velocity; /* +0x6: 0x4000 leaves the sound's volume alone (0xedc360) */
};

/* derived names: what a player of kind 0 plays */
struct WaveformSource00edbff0 { /* derived name */
    u32 unknown0;               /* 0 (0xedc1d9, 0xee4a1b) */
    u8 unknown4[0x4];
    u32 index; /* +0x8 */
    u8 unknownc[0x1c];
};

/* derived names: what a track is started with (FUN_00ee0d50) */
struct SequenceSource00ee0d50 { /* derived name */
    s32 kind;                   /* 0 a sequence of the object, 1 MIDI messages sent to it */
    u32 index;                  /* +0x4 */
};

/* derived names: what every setup of a player begins with; what follows it
 * at +0x28 is by `kind`, and `size` tells the whole (FUN_00edf320 keeps one
 * of 0x30 bytes in its frame, at rbp-0x78) */
struct PlayerSetupHead00edbff0 { /* derived name */
    u64 size;                    /* +0x0: 0x50 for kind 0, 0x30 for the others */
    u32 id;                      /* +0x8 */
    f32 fade;                    /* +0xc */
    u32 unknown10;               /* +0x10: the player's +0xa8 */
    u8 unknown14;                /* +0x14: the player's +0xb0 */
    u8 kind;                     /* +0x15: which of the runtime's pools the player comes from */
    /* +0x16: 0x80 the player's +0xb3, 0x400 its +0xb2, bits 13 and 14 its
     * +0xb1 */
    u16 flags;
    u64 unknown18;              /* +0x18 */
    const Range00ee0d50 *range; /* +0x20: may be null */
};

/* derived name: the setup of a player that plays a request by its index */
struct RequestSetup00edf320 : PlayerSetupHead00edbff0 { /* derived name */
    u32 request;                                        /* +0x28 */
};

/* derived name: what a player is made from (FUN_00edd0c0); FUN_00edbff0
 * takes the kinds from 0x80 on, which name a request, and makes the others
 * from them */
struct PlayerSetup00edd0c0 : PlayerSetupHead00edbff0 { /* derived name */

    union {                              /* +0x28: by `kind` */
        WaveformSource00edbff0 waveform; /* 0 */
        SequenceSource00ee0d50 sequence; /* 1 */
        u32 request;                     /* 0x80 and 0x83: the request's index */
        const char *name;                /* 0x81: the request's name (0xedc0d1) */
        SoundKey00ee5950 key;            /* 0x82 */
    };
};

static_assert(sizeof(PlayerSetup00edd0c0) == 0x50, "the size of kind 0's");
static_assert(sizeof(RequestSetup00edf320) == 0x30, "the size of a request's");
static_assert(sizeof(PlayerSetupHead00edbff0) == 0x28, "what is played follows");

/* derived names: a player's functions; only the one FUN_00edd500 calls is
 * traced */

struct PlayerOps00edd500 { /* derived name */
    u32 kind;              /* +0x0: the pool of its players (FUN_00edbb70) */
    u8 unknown4[0x4];
    /* +0x8: takes its players from the arena and gives back the table, one's
     * size and their count; negative when it fails (FUN_00edbb70) */
    int (*initialize)(SndxArena *arena, void *config, void **players, u64 *stride, u32 *count);
    /* +0x10: gives a pool's players back; may be null (FUN_00edbf60) */
    void (*finalize)(void *players, u64 stride, u32 count);
    /* +0x18: may be null; a negative result gives the player back (FUN_00edd0c0) */
    int (*create)(Player00edd500 *player, const PlayerSetup00edd0c0 *setup);
    void (*stop)(Player00edd500 *player); /* +0x20: may be null (FUN_00edc860) */
    void (*setParameter)(Player00edd500 *player, u32 id, f32 value); /* +0x28: may be null */
    f32 (*getParameter)(Player00edd500 *player, u32 id);             /* +0x30: may be null */
    /* +0x38: told a pair of words by FUN_00eddfb0; may be null */
    void (*unknown38)(Player00edd500 *player, u32 first, u32 second);
    u8 unknown40[0x10];
    /* +0x50: told the rate handed down the tree (FUN_00ede020); may be null */
    int (*rateSet)(Player00edd500 *player, f32 rate);
    u8 unknown58[0x18];
    /* +0x70: asked something by another player (FUN_00ededb0); may be null */
    int (*ask)(Player00edd500 *player, Player00edd500 *asker, int unknown2, s32 question,
               void *data);
};

/* derived names: one of a player's four slots set by the parameters 0x1000
 * to 0x1017; the fields' meanings are not traced */
struct Slot00edd500 { /* derived name */
    u8 unknown0;      /* parameter 0x1000 */
    u8 unknown1;      /* parameter 0x1004 */
    u8 unknown2[0x2];
    f32 unknown4;  /* parameter 0x1008 */
    f32 unknown8;  /* parameter 0x100c */
    f32 unknownc;  /* parameter 0x1010; 1 at first */
    u16 unknown10; /* parameter 0x1014; 1000 at first */
    /* +0x12: a random value drawn when the phase turns (kinds 5 and 6;
     * FUN_00ede120) */
    u16 unknown12;
    f32 phase; /* +0x14: derived name: turns of [0, 1) (FUN_00ede120) */
};

/* derived names: the players' pool (a player's +0x88): the free players
 * and the count of those in use */
struct PlayerPool00edc860 { /* derived name */
    void *players;          /* +0x0: `count` of them, `stride` bytes each (FUN_00edbb70) */
    u64 stride;             /* +0x8 */
    u32 count;              /* +0x10 */
    u8 unknown14[0x4];
    const PlayerOps00edd500 *ops; /* +0x18 */
    PlayerLink00edc860 free;      /* +0x20 */
    s32 used;                     /* +0x38 */
};

/* derived names: the runtime's state at D_5a8e010: the pools of the players
 * (FUN_00edbb70 fills them, FUN_00edbf60 empties them), every player, the
 * ramps not in use and the count of those in use (FUN_00eddac0) */
struct RampPool00eddac0 { /* derived name */
    u8 unknown0[0x8];
    PlayerPool00edc860 *pools; /* +0x8: one for each kind of player (FUN_00edd0c0) */
    u32 poolCount;             /* +0x10 */
    u8 unknown14[0x4];
    PlayerLink00edc860 players; /* +0x18: every player (FUN_00edd7f0; each one's link at +0x28) */
    u8 unknown30[0x10];
    RampLink00eddac0 free; /* +0x40 */
    s32 active;            /* +0x58 */
};

extern RampPool00eddac0 *D_5a8e010; /* derived name */

/* derived names: a player (sndx_player.c, named by the file's report
 * FUN_00edcfe0); leaf_00edcf70.cpp, leaf_00eddfb0.cpp and
 * tlg_sndx_node00ede520.h hold other views of it, and Track00ee5770
 * (leaf_00ee21e0.cpp) begins with one */
struct Player00edd500 {     /* derived name */
    Owner00edd500 *owner;   /* +0x0 */
    Player00edd500 *parent; /* +0x8: the player whose id names its resource, when there is one */
    /* +0x10: on its parent's list of children (FUN_00ede120 and FUN_00edd740
     * step from a child by it); on its pool's list of free players once
     * stopped (FUN_00edc860) */
    PlayerLink00edc860 link;
    /* +0x28: on the runtime's list of every player (FUN_00ee5950 walks
     * D_5a8e010's by it); FUN_00edc860 takes it off */
    PlayerLink00edc860 sibling;
    PlayerLink00edc860 children;  /* +0x40 */
    RampLink00eddac0 ramps;       /* +0x58: its parameters' ramps */
    PlayerLink00edc860 unknown70; /* a third list's head, emptied by FUN_00edbb70 */
    PlayerPool00edc860 *pool;     /* +0x88 */
    const PlayerOps00edd500 *ops; /* +0x90 */
    /* +0x98: FUN_00ee5950 sets the players of the caller's own id */
    u32 id;
    u8 unknown9c[0x4];
    Object00efb0a0 *object; /* +0xa0: the object of the resource it plays, one user of it */
    u32 unknowna8;          /* +0xa8: a key FUN_00edd7f0 chooses players by */
    u32 sound;              /* +0xac: the kind and index of what it plays (FUN_00ee5950) */
    u8 unknownb0; /* +0xb0: a track's channel as FUN_00ee5650 chooses by it (FUN_00edd7f0) */
    u8 unknownb1;
    u8 unknownb2; /* +0xb2: set for a sequence whose flags have bit 2 (FUN_00ee0d50) */
    u8 unknownb3;
    u16 unknownb4; /* +0xb4: cleared when it stops */
    u8 unknownb6[0x2];
    /* +0xb8: bit 0: state 3 is not taken, bit 1: state 3 stops at it
     * (FUN_00edd740) */
    u32 flags;
    Parameters00edb7d0 parameters; /* +0xbc */
    u32 slotsSet;                  /* +0x248: one bit per slot that has its first values */
    Slot00edd500 slots[4];         /* +0x24c */
    u8 xfadersSet;                 /* +0x2ac: one bit per crossfader that is set */
    u8 unknown2ad;                 /* +0x2ad: FUN_00edcf70 clears it */
    u8 unknown2ae; /* +0x2ae: one bit per value at +0x2b0 that is set (controls 0x100c to 0x100f) */
    u8 unknown2af; /* +0x2af: one bit per value at +0x2c0 (controls 0x1010 to 0x1013) */
    f32 unknown2b0[4]; /* +0x2b0 */
    f32 unknown2c0[4]; /* +0x2c0 */
    f32 unknown2d0;    /* +0x2d0: control 21 */
    /* +0x2d4, +0x2d8: 0 at first. +0x2d4 is a float: a submixer's step stores its peak
     * there (0xee705d). FUN_00edd0c0 stores +0x2d0, +0x2d4, +0x2d8, +0x3e4, +0x3e0 and
     * +0x3e8 one by one (0xedd2a8 to 0xedd2df), none merged; why is open */
    f32 unknown2d4;
    f32 unknown2d8;
    u8 unknown2dc[0x4];
    Xfader00f0d330 xfaders[8]; /* +0x2e0 */
    /* +0x3e0, +0x3e4, +0x3e8: floats (leaf_00eddfe0.cpp's callback reads
     * them): 0, 0 and 1 at first (FUN_00edd0c0) */
    f32 unknown3e0;
    f32 unknown3e4;
    f32 unknown3e8;
};

static_assert(sizeof(Player00edd500) == 0x3f0, "a track's own fields follow the player");

/* derived name: the state FUN_00ede020 sets: 8 bytes of its frame (the state
 * at rbp-0x20 under the guard at rbp-0x18, the rate kept at rbp-0x24), of
 * which the state alone is written; what the other four hold is not traced */
struct SndxStateChange00ede020 { /* derived name */
    int state;
    int unknown4;
};

/* derived names: what is done to each player a key chooses (FUN_00edd7f0):
 * `data` is the callback's own record: a state (FUN_00edd740), a pair of
 * words (FUN_00eddfb0), a count to raise (FUN_00eddfe0) or a control change
 * (FUN_00eddac0) */
typedef int (*PlayerApply00edd7f0)(Player00edd500 *player, void *data, u32 flags);

int FUN_00edd740(Player00edd500 *player, void *data, u32 flags); /* derived name */
int FUN_00eddfb0(Player00edd500 *player, void *data, u32 flags); /* derived name */
int FUN_00eddfe0(Player00edd500 *player, void *data, u32 flags); /* derived name */
int FUN_00ededb0(Player00edd500 *player, void *data, u32 flags); /* derived name */

/* derived names: what FUN_00ededb0 asks a player's kind, for the player that asks (0xee618b) */
struct Question00ededb0 { /* derived name */
    Player00edd500 *asker;
    s32 question;
    void *data;
};

/* derived names: the words FUN_00eddfb0 hands to a player's kind */
struct Words00eddfb0 { /* derived name */
    u32 first;
    u32 second;
};

/* derived names: what FUN_00eddfe0 counts the players with */
struct Waiting00eddfe0 { /* derived name */
    f32 elapsed;
    int count;
};

/* derived names: a control type's row of the tables at 0x1521780 and
 * 0x1521900 */
struct ControlType00ee5c10 { /* derived name */
    s32 parameter;           /* +0x0: negative for a type that is not supported */
    f32 scale;               /* +0x4 */
};

/* derived names (leaf_00edd500.cpp): a control change applied to a player,
 * and one handed to the players a key and the flags choose */
int FUN_00eddac0(Player00edd500 *player, void *data, u32 flags); /* derived name */
int FUN_00edd7f0(Player00edd500 *player, u32 key, PlayerApply00edd7f0 apply, void *data,
                 u32 flags); /* derived name */

#endif
