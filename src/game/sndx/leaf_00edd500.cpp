/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_types.h"

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c2eca[]; /* the source file's path (sndx_player.c) */
extern const char D_15c2f21[]; /* "Invalid parameter type (%d)\n" */
extern const char D_15c2f00[]; /* "Empty fader count (%d,%f,%d,%X)\n" */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
int FUN_00edcfe0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c2eca, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived name: the file's warning report (mask bit 1), the shape of
 * FUN_00edcfe0 */
static int FUN_00edee40(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 2) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 2, code, D_15c2eca, line, format, args);
        va_end(args);
    }
    return code;
}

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

/* derived names: the runtime's state at D_5a8e010 (leaf_00ee5950.cpp,
 * leaf_00edbf60.cpp) as FUN_00eddac0 reads it: the ramps not in use and the
 * count of those in use */
struct RampPool00eddac0 { /* derived name */
    u8 unknown0[0x40];
    RampLink00eddac0 free; /* +0x40 */
    s32 active;            /* +0x58 */
};

extern RampPool00eddac0 *D_5a8e010; /* derived name */

/* derived names: what a player's first pointer leads to, as FUN_00edd500
 * reads it */
struct Owner00edd500 { /* derived name */
    u8 unknown0[0xd0];
    u8 flags; /* +0xd0: 0x20: its players' crossfaders are left alone */
    u8 unknownd1[0x4f0 - 0xd1];
    Scope00f0ab60
        scope; /* +0x4f0: the scope its crossfaders' variables are read in (FUN_00ede120) */
};

/* derived names: a player's functions; only the one FUN_00edd500 calls is
 * traced */
struct PlayerOps00edd500 { /* derived name */
    u8 unknown0[0x20];
    void (*stop)(Player00edd500 *player); /* +0x20: may be null (FUN_00edc860) */
    void (*setParameter)(Player00edd500 *player, u32 id, f32 value); /* +0x28: may be null */
    f32 (*getParameter)(Player00edd500 *player, u32 id);             /* +0x30: may be null */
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
    u8 unknown0[0x20];
    PlayerLink00edc860 free; /* +0x20 */
    s32 used;                /* +0x38 */
};

/* derived names: a player (sndx_player.c, named by the file's report
 * FUN_00edcfe0) as FUN_00edd500 reads it; leaf_00edcf70.cpp and
 * leaf_00edd740.cpp hold other views of it */
struct Player00edd500 {      /* derived name */
    Owner00edd500 *owner;    /* +0x0 */
    Player00edd500 *parent;  /* +0x8: the player whose id names its resource, when there is one */
    PlayerLink00edc860 link; /* +0x10: on its pool's list of free players once stopped */
    PlayerLink00edc860 sibling;  /* +0x28: on its parent's list of children */
    PlayerLink00edc860 children; /* +0x40 */
    RampLink00eddac0 ramps;      /* +0x58: its parameters' ramps */
    u8 unknown70[0x18];
    PlayerPool00edc860 *pool;     /* +0x88 */
    const PlayerOps00edd500 *ops; /* +0x90 */
    u32 id;                       /* +0x98 */
    u8 unknown9c[0x4];
    Object00efb0a0 *object; /* +0xa0: the object of the resource it plays, one user of it */
    u8 unknowna8[0xc];
    u16 unknownb4; /* +0xb4: cleared when it stops */
    u8 unknownb6[0x6];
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
    u8 unknown2d4[0xc];
    Xfader00f0d330 xfaders[8]; /* +0x2e0 */
};

/* derived name: a slot's first values */
static inline void slotReset(Slot00edd500 *slot) /* derived name */
{
    slot->unknown0 = 0;
    slot->unknown1 = 0;
    slot->unknown4 = 0.0f;
    slot->unknown8 = 0.0f;
    slot->unknownc = 1.0f;
    slot->unknown10 = 1000;
    slot->unknown12 = 0;
    slot->phase = 0.0f;
}

/* derived name: a parameter of a player set: one of the 107 of its table
 * (FUN_00edb7d0), a slot's (0x1000 to 0x1017, six kinds of four; line 1351
 * reports another kind), a crossfader's crossfade by key (0x1100 to 0x1107)
 * or its position (0x1108 to 0x110f), or else one the player's own function
 * takes */
void FUN_00edd500(Player00edd500 *player, u32 id, f32 value) /* derived name */
{
    if (id <= 106) {
        FUN_00edb7d0(&player->parameters, id, value);
        return;
    }
    if (id - 0x1000 <= 0x17) {
        const u32 index = id & 3;
        Slot00edd500 *slot = &player->slots[index];
        if (!(player->slotsSet & (1 << index))) {
            slotReset(slot);
            player->slotsSet |= 1 << index;
        }
        switch (id & ~3) {
        case 0x1000:
            slot->unknown0 = static_cast<int>(value);
            break;
        case 0x1004:
            slot->unknown1 = static_cast<int>(value);
            break;
        case 0x1008:
            slot->unknown4 = value;
            break;
        case 0x100c:
            slot->unknown8 = value;
            break;
        case 0x1010:
            slot->unknownc = value;
            break;
        case 0x1014:
            slot->unknown10 = static_cast<int>(value);
            break;
        default:
            FUN_00edcfe0(-7, 0, 1351, D_15c2f21, id);
            break;
        }
        return;
    }
    if ((id & ~15) == 0x1100) {
        if (player->owner->flags & 0x20)
            return;
        const u32 index = id & 7;
        switch (id & ~7) {
        case 0x1100: {
            Player00edd500 *named = player->parent ? player->parent : player;
            if (FUN_00f0d120(&player->xfaders[index], named->id, 0, static_cast<u32>(value), 0) >=
                0) {
                player->xfadersSet |= 1ull << index;
                player->unknown2ad = 1;
            }
            break;
        }
        case 0x1108: {
            const u32 position = static_cast<u32>(value);
            Xfader00f0d330 *xfader = &player->xfaders[index];
            xfader->position = position > 0x8000 ? 0x8000 : position;
            break;
        }
        }
        return;
    }
    if (player->ops->setParameter)
        player->ops->setParameter(player, id, value);
}

/* derived name: the player's ramp of the parameter, if it has one, ended at
 * once (its last value set) and given back to the pool */
static void rampFinish(Player00edd500 *player, u32 id) /* derived name */
{
    for (Ramp00eddac0 *ramp = player->ramps.prev->ramp; ramp; ramp = ramp->link.prev->ramp) {
        if (ramp->id == id) {
            if (ramp->player)
                FUN_00edd500(ramp->player, id, ramp->to);
            RampPool00eddac0 *pool = D_5a8e010;
            linkMove(&pool->free, &ramp->link);
            --pool->active;
            return;
        }
    }
}

/* derived name: a parameter's value as FUN_00edd500 left it: a table
 * parameter's default until it is first set */
static f32 parameterValue(Player00edd500 *player, u32 id) /* derived name */
{
    f32 value = 0.0f;
    if (id <= 106)
        return player->parameters.value(id);
    if (id - 0x1000 <= 0x17) {
        const u32 index = id & 3;
        Slot00edd500 *slot = &player->slots[index];
        if (!(player->slotsSet & (1 << index)))
            slotReset(slot);
        switch (id & ~3) {
        case 0x1000:
            value = slot->unknown0;
            break;
        case 0x1004:
            value = slot->unknown1;
            break;
        case 0x1008:
            value = slot->unknown4;
            break;
        case 0x100c:
            value = slot->unknown8;
            break;
        case 0x1010:
            value = slot->unknownc;
            break;
        case 0x1014:
            value = slot->unknown10;
            break;
        }
        return value;
    }
    if ((id & ~15) == 0x1100) {
        const u32 index = id & 7;
        switch (id & ~7) {
        case 0x1100:
            value = -1.0f;
            break;
        case 0x1108:
            if (player->xfadersSet & (1ull << index)) {
                const u16 position = player->xfaders[index].position;
                if (position != 0xffff)
                    value = position;
            }
            break;
        }
        return value;
    }
    if (player->ops->getParameter)
        value = player->ops->getParameter(player, id);
    return value;
}

/* derived name: the value a control asks for (added to the current one
 * with flag bit 0), kept in its parameter's range */
static f32 controlTarget(const Control00ee5c10 *control, f32 current, u32 flags) /* derived name */
{
    const u32 id = control->parameter;
    f32 value = control->value;
    if (flags & 1)
        value = current + value;
    if (id - 0x1000 <= 0x17) {
        switch (id & ~3) {
        case 0x1008:
            return clampValue(value, -1.0f, 1.0f);
        case 0x100c:
            return clampValue(value, 0.0f, 1.0f);
        case 0x1010:
            return clampValue(value, 0.0f, 4.0f);
        case 0x1014:
            return value > 1.0f ? value : 1.0f;
        }
        return value;
    }
    if ((id & ~15) == 0x1100) {
        if ((id & ~7) == 0x1108)
            return clampValue(value, 0.0f, 32768.0f);
        return value;
    }
    if (id <= 106) {
        const ParameterInfo00edb7d0 *info = &D_1520fb0[id];
        if (info->kind == 4)
            return wrapValue(value);
        return clampValue(value, info->min, info->max);
    }
    return value;
}

// NONMATCHING: 1263 bytes for 1254; the loop, the pool and the getter's table and slot paths have
// the base's shape with player/control/flags in r14/r12/r15 for r12/r15/r14. The base re-reads the
// parameter after the getter's call alone (PRE: one unavailable predecessor) and keeps it in esi
// through the slot reset's stores; here the re-read stays at the merge (the reset's stores clobber
// it, -fno-strict-aliasing), so `and esi` where the base copies (`mov edx, esi`). A local id keeps
// it in r13 instead (compiled). Lead: what makes the reset's stores not clobber control+0
/* derived name: a control change applied to a player (FUN_00edd7f0's
 * callback): a ramp of the same parameter finished at once, then the value
 * (added to the current one with flag bit 0) set at once when the control
 * is already done, else a ramp from the current value started; line 1552
 * reports that no ramp is free */
int FUN_00eddac0(Player00edd500 *player, const Control00ee5c10 *control,
                 u32 flags) /* derived name */
{
    rampFinish(player, control->parameter);
    const f32 current = parameterValue(player, control->parameter);
    const f32 value = controlTarget(control, current, flags);
    const f32 time = control->time;
    const f32 fade = control->fade;
    if (fade >= time) {
        FUN_00edd500(player, control->parameter, value);
        return 0;
    }
    RampPool00eddac0 *pool = D_5a8e010;
    Ramp00eddac0 *ramp = pool->free.prev->ramp;
    if (!ramp) {
        FUN_00edd500(player, control->parameter, value);
        return FUN_00edee40(-4, 0, 1552, D_15c2f00, control->parameter, control->time,
                            control->value, flags);
    }
    linkRemove(&ramp->link);
    ramp->player = player;
    ramp->id = control->parameter;
    ramp->from = current;
    ramp->to = value;
    ramp->fade = fade;
    ramp->time = time;
    ramp->rate = 1.0f / time;
    linkInsert(&player->ramps, &ramp->link);
    ++pool->active;
    return 0;
}

/* derived name: a player stopped: its children first (the last one each
 * time, each taking itself off the list), its own function at +0x20 of its
 * functions, its object let go, its ramps ended at their last values and
 * given back (the last first), the crossfaders that are set let go, then the
 * player itself put on its pool's free list and off its parent's */
// NONMATCHING: equal with an external constant count (cookbook 13540), held: user question
int FUN_00edc860(Player00edd500 *player) /* derived name */
{
    while (Player00edd500 *child = player->children.prev->player)
        FUN_00edc860(child);
    if (player->ops->stop)
        player->ops->stop(player);
    if (player->object) {
        sndxObjectRelease(player->object);
        player->object = 0;
    }
    while (Ramp00eddac0 *ramp = player->ramps.prev->ramp) {
        if (ramp->player)
            FUN_00edd500(ramp->player, ramp->id, ramp->to);
        RampPool00eddac0 *pool = D_5a8e010;
        linkMove(&pool->free, &ramp->link);
        --pool->active;
    }
    const u8 xfadersSet = player->xfadersSet;
    if (xfadersSet) {
        for (int i = 0; i < 8; ++i)
            if (xfadersSet & (1ull << i))
                FUN_00f0d330(&player->xfaders[i]);
    }
    player->unknownb4 = 0;
    PlayerPool00edc860 *pool = player->pool;
    linkMove(&pool->free, &player->link);
    linkRemove(&player->sibling);
    --pool->used;
    return 0;
}

int FUN_00f0d490(Xfader00f0d330 *xfader, Scope00f0ab60 *scope, float seconds); /* derived name */

/* derived name: the runtime's next random number: its seed stepped
 * (x * 1664525 + 1) by an exchange loop. The value read and the one written
 * are volatile as in sndxStepCallers: the seed is stepped by every thread
 * that draws, and each site keeps both in the frame (0xede3f2, 0xede3fe) */
static inline u32 sndxRandom() /* derived name */
{
    s32 *seed = &D_5a8e170->seed;
    /* volatile: the seed other threads step, as read (see above) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    do {
        current = *seed;
        next = current * 1664525 + 1;
    } while (sndxCompareAndSwap(seed, current, next) != current);
    return next;
}

/* derived name: the part of `value` past its whole turns, in [0, 1) */
static inline f32 turnFraction(f32 value) /* derived name */
{
    const f32 fraction = value - static_cast<int>(value);
    return value >= 0.0f ? fraction : fraction + 1.0f;
}

/* derived name: a player advanced by `seconds` (times its rate, parameter
 * 21, and its +0x2d0): its ramps moved on (each one done ended at its last
 * value and given back), its crossfaders that are set moved (one still
 * moving marks +0x2ad), its slots' phases turned (kind 6 by a random speed
 * redrawn as the phase passes a half or a whole turn, kind 5 a random value
 * redrawn at each whole turn), then its children with the same time */
// NONMATCHING: 1272 bytes for 1017 (round 1561D, one compile): the crossfaders' loop of 8 is unrolled
// by the unit's LoopUnroll, the base keeps it rolled (`inc r12; add rbx, 0x20; cmp r12, 8; jne`):
// FUN_00edc860's held class (a constant count; the bytes show no object holding 8)
void FUN_00ede120(Player00edd500 *player, f32 seconds) /* derived name */
{
    const f32 rate = player->parameters.isSet(21) ? player->parameters.unknown7c : 1.0f;
    const f32 step = rate * seconds * player->unknown2d0;
    for (Ramp00eddac0 *ramp = player->ramps.prev->ramp; ramp;) {
        const f32 fade = ramp->fade + step;
        ramp->fade = fade < ramp->time ? fade : ramp->time;
        FUN_00edd500(player, ramp->id,
                     ramp->from + ramp->fade * (ramp->to - ramp->from) * ramp->rate);
        Ramp00eddac0 *next = ramp->link.prev->ramp;
        if (ramp->fade >= ramp->time) {
            if (ramp->player)
                FUN_00edd500(ramp->player, ramp->id, ramp->to);
            RampPool00eddac0 *pool = D_5a8e010;
            linkMove(&pool->free, &ramp->link);
            --pool->active;
        }
        ramp = next;
    }
    const u8 xfadersSet = player->xfadersSet;
    if (xfadersSet) {
        int result = 0;
        for (int i = 0; i < 8; ++i) {
            if (xfadersSet & (1ull << i)) {
                if (FUN_00f0d490(&player->xfaders[i], &player->owner->scope, step) == 1)
                    result = 1;
            }
        }
        if (result == 1)
            player->unknown2ad = 1;
    }
    if (player->slotsSet) {
        for (int i = 0; i < 4; ++i) {
            if (!(player->slotsSet & (1 << i)))
                continue;
            Slot00edd500 *slot = &player->slots[i];
            if (slot->unknown8 == 0.0f)
                continue;
            f32 turn = step * slot->unknownc * (1000.0f / slot->unknown10);
            if (player->unknown2af & (1ull << i))
                turn *= player->unknown2c0[i];
            if (slot->unknown1 == 6) {
                const f32 last = slot->phase;
                slot->phase = last + turn * ((slot->unknown12 >> 8) * 0.5f / 256.0f + 0.75f);
                if (slot->phase > 1.0f || (last < 0.5f && slot->phase >= 0.5f))
                    slot->unknown12 = (sndxRandom() >> 12) & 0x7fff;
            } else {
                slot->phase += turn;
            }
            if (slot->phase >= 1.0f) {
                if (slot->unknown1 == 5)
                    slot->unknown12 = (sndxRandom() >> 12) & 0x3fff;
                slot->phase = turnFraction(slot->phase);
            }
        }
    }
    for (Player00edd500 *child = player->children.prev->player; child;) {
        Player00edd500 *next = child->link.prev->player;
        FUN_00ede120(child, step);
        child = next;
    }
}

/* derived names: what a control change carries: the control at +0x4 */
struct Event00ede5c0 { /* derived name */
    u8 unknown0[0x4];
    u32 control; /* +0x4 */
};

/* derived names: the object whose parameters a control falls back on when
 * there is no player */
struct Sound00ede5c0 { /* derived name */
    u8 unknown0[0x29c];
    Parameters00edb7d0 parameters; /* +0x29c */
};

/* derived names: where a control change goes: the sound, its player when it
 * has one, and the parameters the change is made to */
struct Context00ede5c0 {            /* derived name */
    Sound00ede5c0 *sound;           /* +0x0 */
    Player00edd500 *player;         /* +0x8 */
    Parameters00edb7d0 *parameters; /* +0x10 */
};

extern const s16 D_1521660[160]; /* derived name: each control's parameter, -1 for none */

/* derived name: a control's value applied to the parameter it is mapped to:
 * scaled, averaged with, added to or set over the current value as the
 * parameter wants; control 20 moves parameter 17 by a step the other
 * parameters give; the four values at +0x2b0 and at +0x2c0 and the one at
 * +0x2d0 go to the player; -15 for a control with no parameter */
// NONMATCHING: 145/147 single-unit, 583 bytes as the base (round 1463S, 3 compiles): one swap in the
// entry: the base forms the id's compare (`movzx ecx, si`) before the current value's 0
// (`vxorps xmm1`), this build the other way round (the range test inside value() gives the same)
int FUN_00ede5c0(const Event00ede5c0 *event, Context00ede5c0 *context, f32 value) /* derived name */
{
    const u32 control = event->control;
    if (control >= 160)
        return -15;
    u32 id = D_1521660[control];
    if (static_cast<s32>(id) < 0)
        return -15;
    Parameters00edb7d0 *parameters = context->parameters;
    f32 current = 0.0f;
    if (id <= 106)
        current = parameters->value(id);
    switch (id) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 22:
    case 23:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
        if (parameters->isSet(id))
            value = current * value;
        break;
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
        if (parameters->isSet(id))
            value = (current + value) * 0.5f;
        break;
    case 10:
    case 17:
        value = current + value;
        break;
    case 20: {
        const Parameters00edb7d0 *steps =
            context->player ? &context->player->parameters : &context->sound->parameters;
        const f32 base = parameters->isSet(17) ? parameters->unknown6c : 0.0f;
        const f32 step = steps->value(value < 0.0f ? 18 : 19);
        value = static_cast<int>(step * value) + base;
        id = 17;
        break;
    }
    case 21:
        if (context->player)
            context->player->unknown2d0 = value;
        return 0;
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
        break;
    case 0x100c:
    case 0x100d:
    case 0x100e:
    case 0x100f: {
        Player00edd500 *player = context->player;
        if (player) {
            const u32 index = id - 0x100c;
            player->unknown2ae |= 1ul << index;
            player->unknown2b0[index] = value;
        }
        return 0;
    }
    case 0x1010:
    case 0x1011:
    case 0x1012:
    case 0x1013: {
        Player00edd500 *player = context->player;
        if (player) {
            const u32 index = id - 0x1010;
            player->unknown2af |= 1ul << index;
            player->unknown2c0[index] = value;
        }
        return 0;
    }
    default:
        return 0;
    }
    FUN_00edb7d0(parameters, id, value);
    return 0;
}
