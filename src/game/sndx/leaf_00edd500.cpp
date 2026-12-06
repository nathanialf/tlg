/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c2eca[]; /* the source file's path (sndx_player.c) */
extern const char D_15c2f21[]; /* "Invalid parameter type (%d)\n" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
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

struct Player00edd500;

/* derived names: what a player's first pointer leads to, as FUN_00edd500
 * reads it */
struct Owner00edd500 { /* derived name */
    u8 unknown0[0xd0];
    u8 flags; /* +0xd0: 0x20: its players' crossfaders are left alone */
};

/* derived names: a player's functions; only the one FUN_00edd500 calls is
 * traced */
struct PlayerOps00edd500 { /* derived name */
    u8 unknown0[0x28];
    void (*setParameter)(Player00edd500 *player, u32 id, f32 value); /* +0x28: may be null */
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
    u16 unknown12;
    u32 unknown14;
};

/* derived names: a player (sndx_player.c, named by the file's report
 * FUN_00edcfe0) as FUN_00edd500 reads it; leaf_00edcf70.cpp and
 * leaf_00edd740.cpp hold other views of it */
struct Player00edd500 {     /* derived name */
    Owner00edd500 *owner;   /* +0x0 */
    Player00edd500 *parent; /* +0x8: the player whose id names its resource, when there is one */
    u8 unknown10[0x80];
    const PlayerOps00edd500 *ops; /* +0x90 */
    u32 id;                       /* +0x98 */
    u8 unknown9c[0x20];
    Parameters00edb7d0 parameters; /* +0xbc */
    u8 unknowne4[0x164];
    u32 slotsSet;          /* +0x248: one bit per slot that has its first values */
    Slot00edd500 slots[4]; /* +0x24c */
    u8 xfadersSet;         /* +0x2ac: one bit per crossfader that is set */
    u8 unknown2ad;         /* +0x2ad: FUN_00edcf70 clears it */
    u8 unknown2ae[0x32];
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
    slot->unknown14 = 0;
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
