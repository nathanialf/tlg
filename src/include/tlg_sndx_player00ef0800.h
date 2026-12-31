/* src/include/tlg_sndx_player00ef0800.h: a player's four groups of slots
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_SNDX_PLAYER00EF0800_H
#define TLG_SNDX_PLAYER00EF0800_H

#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: a player's four groups (FUN_00eeaed0 passes a group of 0 to
 * 3), each a list of inclusive ranges of slots given as two ends in either
 * order; a slot's four group bits are a nibble of the table at +0x988, eight
 * to a word. FUN_00ef0800 sets or clears one group's bit in every slot its
 * ranges cover, walking them with an iterator of a range and a step. */
struct Range00ef0800 { /* derived name */
    s16 first;
    s16 last;
};

/* derived names: the states FUN_00eeaed0 steps a group through */
enum GroupState00ef0800 {                     /* derived name */
                          GROUP_IDLE = -3497, /* its bits clear */
                          GROUP_RELEASE =
                              -3491,           /* on by its condition, and for `release` after it */
                          GROUP_TIMED = -3486, /* on for the time its text gives */
                          GROUP_WAIT = -3480   /* waits for its condition */
};

/* derived names: a group, 72 bytes. Its text (a place in the player's
 * object, 0 for none) is evaluated each step: a condition the group is on
 * by, or, when `timed`, the time it stays on for. */
struct Group00ef0800 {       /* derived name */
    bool active;             /* +0x0: cleared when a timed group ends */
    bool on;                 /* +0x1: what the condition gave */
    bool set;                /* +0x2: its bits are set in its slots */
    bool timed;              /* +0x3 */
    s32 state;               /* +0x4: a GroupState00ef0800, or -1 */
    u32 rangeCount;          /* +0x8 */
    Range00ef0800 ranges[9]; /* +0xc */
    s64 text;                /* +0x30 */
    f32 release;             /* +0x38: how long it stays on after its condition */
    f32 offTime;             /* +0x3c: how long its condition has been off */
    f32 time;                /* +0x40: how long a timed group has been on */
    u8 unknown44[0x48 - 0x44];
};

/* derived names: one of the frames a text is evaluated in, 16 bytes (not
 * traced) */
struct Frame00eeaed0 { /* derived name */
    u8 unknown0[0x10];
};

/* derived names: what a text is evaluated for (the owner FUN_00f0f1a0 and
 * its kin take), 72 bytes: the object and scope its names are read in, the
 * function its calls go to (FUN_00f0fe30 calls it with `context`, 0xf10493),
 * two tables of float variables and their counts (FUN_00f0fe30 reads +0x18
 * below +0x30 and +0x20 below +0x34, 0xf10028 and 0xf100df), and the frame
 * in use at +0x28. FUN_00ee0620 fills one on its stack. */
struct Evaluator00eeaed0 {  /* derived name */
    Object00efb0a0 *object; /* +0x0 */
    Scope00f0ab60 *scope;   /* +0x8 */
    /* +0x10: the context, the call's id, its name, its arguments (a count, then
     * their address at +0x8: 0xf1046f, 0xee5d63), the count again (0xf10447; that
     * it is handed on is not shown) and its result, the sixth (0xf1045c, 0xee5d38) */
    int (*function)(void *context, u32 id, const char *name, void *arguments, u32 unknown4,
                    void *result);
    f32 *globals;         /* +0x18 */
    f32 *locals;          /* +0x20 */
    Frame00eeaed0 *frame; /* +0x28 */
    u32 globalCount;      /* +0x30 */
    u32 localCount;       /* +0x34 */
    /* +0x38: not traced; not an array (FUN_00ee0620's result, whose address
     * it passes, is the nearer of the two to the stack guard: an evaluator
     * holding an array would be put there, 0xee0691) */
    u32 frameCount; /* the dword FUN_00ee7b70 writes (0xee7da8) */
    u32 unknown3c;
    void *context; /* +0x40 */
};

/* derived names (leaf_00f0f040.cpp): the number, the whole number, or the
 * flag, a text evaluates to; none writes its result when the evaluation
 * fails */
void FUN_00f0f1a0(void *owner, const char *text, f32 *out, u64 *length, f32 fallback);
void FUN_00f0f370(void *owner, const char *text, s32 fallback, s32 *out, u64 *length);
void FUN_00f0f700(void *owner, const char *text, bool fallback, bool *out, u64 *length);

/* derived names (leaf_00f0a310.cpp): a variable of a resource written and
 * read in a scope, and a global variable written and read by its id */
int FUN_00f0a310(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id, const char *text,
                 float value);
int FUN_00f0a6f0(u32 id, const char *name, const char *text, float value);
void FUN_00f0a510(Scope00f0ab60 *scope, Object00efb0a0 *object, u32 id, float *value);
void FUN_00f0a840(u32 id, float *value);

/* derived names: what a value is at first and how a new amount joins one
 * that is set (FUN_00ef01f0), 24 bytes; the table at 0x1521f00 has one for
 * each value. The other members are not traced. */
struct Rule00ef01f0 { /* derived name */
    u8 unknown0[4];
    int kind;      /* +0x4: 0 multiplies, 1 adds, any other leaves the value */
    float initial; /* +0x8: what a value that is not set reads as (FUN_00ef0280) */
    float min;     /* +0xc */
    float max;     /* +0x10 */
    u8 unknown14[4];
};

extern const Rule00ef01f0 D_1521f00[];

struct Bits00ef01f0 { /* derived name */

    bool test(unsigned index) const
    {
        return (words[index >> 5] & (1 << (index & 31))) != 0;
    }

    void set(unsigned index, bool on)
    {
        words[index >> 5] =
            (words[index >> 5] & ~(1 << (index & 31))) | ((unsigned)on << (index & 31));
    }

    unsigned words[2];
};

/* derived names: values written by index, each with its bit in two sets
 * (one of them cleared where they are applied: not traced) */
struct Object00ef01f0 {   /* derived name */
    Bits00ef01f0 changed; /* +0x0 */
    Bits00ef01f0 set;     /* +0x8 */
    float values[1];      /* +0x10: one for each rule */

    /* derived name: the value of `index` written and its bit raised in both
     * sets (FUN_00ef0050) */
    void write(unsigned index, float value)
    {
        values[index] = value;
        const u32 word = index >> 5;
        const u32 bit = index & 31;
        changed.words[word] = (changed.words[word] & ~(1u << bit)) | (1u << bit);
        set.words[word] = (set.words[word] & ~(1u << bit)) | (1u << bit);
    }

    /* derived name: the value of `index`, its rule's first value while it
     * is not set (FUN_00ef0280) */
    float read(unsigned index) const
    {
        return set.test(index) ? values[index] : D_1521f00[index].initial;
    }
};

/* derived names: a track of the player, 0x130 bytes, its values at +0x1c */
struct Track00ef0050 { /* derived name */
    char name[0x10];   /* +0x0: "Track%d" */
    u8 unknown10;
    u8 unknown11[0x3];
    s32 unknown14;
    u8 unknown18[0x4];
    Object00ef01f0 values; /* +0x1c */
    u8 unknown30[0x12c - 0x30];
    s32 unknown12c;
};

struct Node00ef0050;

/* derived names: a link of the player's list of nodes (the three words of
 * the runtime's links, tlg_sndx_player.h): the node that holds it, 0 in
 * the list's own head */
struct NodeLink00ef0050 {   /* derived name */
    NodeLink00ef0050 *next; /* +0x0 */
    NodeLink00ef0050 *prev; /* +0x8 */
    Node00ef0050 *node;     /* +0x10 */
};

/* derived names: a node of the player's list, its id at +0x42 and its
 * values at +0x100 */
struct Node00ef0050 {      /* derived name */
    NodeLink00ef0050 link; /* +0x0 */
    u8 unknown18[0x38 - 0x18];
    u32 key; /* +0x38: what the low half of a ramp's id names it by (FUN_00ef0280) */
    u8 unknown3c[0x42 - 0x3c];
    u16 id; /* +0x42 */
    u8 unknown44[0x100 - 0x44];
    Object00ef01f0 values;        /* +0x100 */
    u8 unknown118[0x210 - 0x118]; /* a node is 0x210 bytes (0xee77aa, 0xee799d) */
};

struct Ramp00ef0280;

/* derived names: a link of a list of ramps: the ramp that holds it, 0 in a
 * list's own head */
struct RampLink00ef0280 {   /* derived name */
    RampLink00ef0280 *next; /* +0x0 */
    RampLink00ef0280 *prev; /* +0x8 */
    Ramp00ef0280 *ramp;     /* +0x10 */
};

/* derived names: a parameter of the player on its way to a value
 * (FUN_00ef0280); what the two times at +0x3c and +0x40 are is not traced */
struct Ramp00ef0280 {          /* derived name */
    RampLink00ef0280 link;     /* +0x0: on the player's list, a ramp's children or the free list */
    RampLink00ef0280 children; /* +0x18: the ramps started on top of it */
    u8 kind;                   /* +0x30: the parameter's letter */
    u8 flag;                   /* +0x31 */
    u8 unknown32[0x2];
    u32 id;          /* +0x34 */
    float elapsed;   /* +0x38: 0 at the start */
    float unknown3c; /* +0x3c */
    float unknown40; /* +0x40 */
    float from;      /* +0x44: the parameter's value at the start */
    float to;        /* +0x48 */
};

struct Player00ef0800;

/* derived names: a link of a list of these players (0xee8247) */
struct PlayerLink00ef0800 {   /* derived name */
    PlayerLink00ef0800 *next; /* +0x0 */
    PlayerLink00ef0800 *prev; /* +0x8 */
    Player00ef0800 *player;   /* +0x10 */
};

/* derived names: the object at 0x5a8e0a8: the nodes not in use at +0x0
 * (0xee82be), the ramps not in use at +0x18, 32 levels at +0x5c */
struct Bus05a8e0a8 {            /* derived name */
    NodeLink00ef0050 freeNodes; /* +0x0 */
    RampLink00ef0280 freeRamps; /* +0x18 */
    PlayerLink00ef0800 players; /* +0x30: the players started (0xee8118) */
    u8 unknown48[0x4];
    u32 playerCount;  /* +0x4c: how many players (0xee788c) */
    u32 trackCount;   /* +0x50: how many tracks a player has (0xee7e6d, 0xee7ef1) */
    u32 nodeCount;    /* +0x54: how many nodes (0xee789a) */
    u32 rampCount;    /* +0x58: how many ramps (0xee78a1) */
    float levels[32]; /* +0x5c */
};

extern Bus05a8e0a8 *D_5a8e0a8;

/* derived name: a ramp and the ramps started on top of it put on the list
 * `free` */
static inline void rampFree(RampLink00ef0280 *free, Ramp00ef0280 *ramp) /* derived name */
{
    while (Ramp00ef0280 *child = ramp->children.prev->ramp)
        linkMove(free, &child->link);
    linkMove(free, &ramp->link);
}

/* derived names: an action of a transition and a transition, as a resource holds them */
struct Action00ee7b70 { /* derived name */
    u32 flags;          /* +0x0: 2: its slot starts silent (0xee80e7) */
    u32 slot;           /* +0x4 */
};

struct Transition00ee7b70 { /* derived name */
    u32 flags;              /* +0x0: 2: its player stops at state 3 (0xee7c4d) */
    u8 unknown4[0x18];
    u32 actionCount; /* +0x1c */
    s32 actions[];   /* +0x20: each action's place, an offset from its own slot (0: none) */
};

/* derived name: a player's tempo; four of them, the first in use (0xee7f09) */
struct Tempo00ee7b70 { /* derived name */
    bool active;       /* +0x0 */
    f32 tempo;         /* +0x4: 120 */
    u32 beats;         /* +0x8: 4 */
    u32 unit;          /* +0xc: 4 */
    s64 beatTime;      /* +0x10: a beat at 120 in microseconds */
    u64 unknown18;
    u64 unknown20;
    u32 position[3]; /* +0x28: cleared as one block (0xee7f52) */
    u8 unknown34[0x4];
};

/* derived name: four of a player's, one each 0x58 bytes, only the first byte written (0xee8065) */
struct Unknown00ee7b70 { /* derived name */
    bool active;
    u8 unknown1[0x57];
};

/* derived names: the player whose parameters FUN_00ef0050 sets and
 * FUN_00ef0280 ramps, and whose groups FUN_00eeaed0 steps. Its owner (the
 * scope at +0x4f0) and its object at +0xa0 are where Player00edd500
 * (tlg_sndx_player.h) has them; that it begins with one is not traced. */
struct Player00ef0800 {          /* derived name */
    SndxInstance05a8e008 *owner; /* +0x0 */
    u8 unknown8[0xa0 - 0x8];
    Object00efb0a0 *object; /* +0xa0 */
    u8 unknownA8[0x4];
    u32 sound; /* +0xac: the kind and index of what it plays */
    u8 unknownB0[0x8];
    u32 flags; /* +0xb8: bit 1: state 3 stops at it */
    u8 unknownBC[0x3f0 - 0xbc];
    PlayerLink00ef0800 link;     /* +0x3f0: taken off its list as it stops (FUN_00ee81b0) */
    s64 place;                   /* +0x408: its transition's place in the resource's data */
    Evaluator00eeaed0 evaluator; /* +0x410 */
    float levels[8];             /* +0x458 */
    Frame00eeaed0 frames[4];     /* +0x478 */
    u8 unknown4b8;
    bool stops;    /* +0x4b9: its transition's flag 2 */
    u8 trackCount; /* +0x4ba */
    u8 unknown4bb;
    u8 frame; /* +0x4bc: the frame in use */
    u8 unknown4bd;
    u16 unknown4be;
    s32 unknown4c0;
    s32 unknown4c4;
    NodeLink00ef0050 nodes;        /* +0x4c8 */
    RampLink00ef0280 ramps;        /* +0x4e0: the ramps in progress */
    Track00ef0050 *tracks;         /* +0x4f8 */
    Tempo00ee7b70 tempos[4];       /* +0x500 */
    Unknown00ee7b70 unknown5e0[4]; /* +0x5e0 */
    Group00ef0800 groups[4];       /* +0x740 */
    u64 unknown860;
    f32 unknown868[32];
    f32 unknown8e8[32];
    u32 silent[8];      /* +0x968: a bit for each index whose value is 0 */
    u32 slotGroups[32]; /* +0x988, a nibble per slot */

    /* derived names: what a text evaluates to in the frame in use. Six
     * sites of the base have this sequence (the result set to the fallback
     * that is also passed, the frame stored at +0x438, the call): 0xeeaf58
     * and 0xeeb07c in FUN_00eeaed0; in FUN_00ee83f0 0xee8bb6 (`mov byte
     * [rbp-0x150], 1`, `mov edx, 1`, FUN_00f0f700) and 0xee8e29 (the same);
     * in FUN_00eeb270 0xeeba34 (`mov byte [rbp-0x70], 0`, `xor edx, edx`,
     * FUN_00f0f700) and 0xeebd1e (`mov dword [rbp-0x70], 0`, `vxorps xmm0`,
     * FUN_00f0f1a0). Three of those four add the evaluator's second result
     * to their place in the text after the call (0xee8bd2, 0xeeba43,
     * 0xeebd58): it is the length read, which FUN_00eeaed0 does not use. */
    bool flag(const char *text, bool fallback)
    {
        bool value = fallback;
        u64 length;
        evaluator.frame = &frames[frame];
        FUN_00f0f700(&evaluator, text, fallback, &value, &length);
        return value;
    }

    f32 number(const char *text, f32 fallback)
    {
        f32 value = fallback;
        u64 length;
        evaluator.frame = &frames[frame];
        FUN_00f0f1a0(&evaluator, text, &value, &length, fallback);
        return value;
    }
};

void FUN_00ef0800(Player00ef0800 *player, u32 group, bool set);           /* derived name */
void FUN_00ef0050(Player00ef0800 *player, int kind, u32 id, float value); /* derived name */

/* derived name: a formatted line of a player's trace, after its owner's id
 * (leaf_00eeb160.cpp) */
void FUN_00eeb160(const Player00ef0800 *player, const char *format, ...);

#endif
