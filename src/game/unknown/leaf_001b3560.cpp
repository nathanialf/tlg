/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_name.h"
#include "tlg_hks.h"

/* derived names: the trophy counters of the record at +0x30 of the
 * perpetual data (+0x108 of the object at 0x57c9390), as
 * leaf_00ad11a0.cpp's FUN_00ad2cf0 raises its own */
struct Counts001b3560 { /* derived name */
    u8 unknown0[0xc0];
    int tailRescues; /* +0xc0, derived name */
    int cacheEats;   /* +0xc4, derived name */
};

struct TreasureHolder057c9390 { /* derived name */
    u8 unknown0[0x30];
    Counts001b3560 *counts; /* +0x30, derived name */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    TreasureHolder057c9390 *unknown108;
};

/* the thresholds of the trophies (leaf_00ad11a0.cpp's) */
struct Thresholds001b3560 { /* derived name */
    u8 unknown0[0x48];
    int cacheEats;   /* +0x48, derived name */
    int tailRescues; /* +0x4c, derived name */
};

struct
    Trophies00cb5f90; /* derived name: what the object at 0x5938c40 holds at +0xf68 (leaf_00cb5f90.cpp) */

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xf68];
    Trophies00cb5f90 *unknownf68; /* +0xf68 */
};

/* the two statistics' names and the two trophies' */
extern const char D_155d81f[22];
extern const char D_155d835[24];
extern const char D_15a3e6d[21];
extern const char D_15a3e54[25];

extern Object057c9390 *D_57c9390;
extern Object05938c40 *D_5938c40;

Thresholds001b3560 *FUN_00a285e0();                              /* derived name */
void FUN_00cb5f90(Trophies00cb5f90 *trophies, const char *name); /* derived name */
void FUN_00a1cd10(const char *name, int progress);               /* derived name */
void FUN_00a26130(TreasureHolder057c9390 *member);               /* derived name */

/* the script C function "Trophy_StatIncrement" (FUN_001bd010 registers it):
 * with exactly one argument, the name of a statistic: the condor's cache
 * eaten and its tail rescue (each name a static of the function made on its
 * first use) raise their trophy's count; at the threshold the trophy is
 * unlocked (FUN_00cb5f90); the progress is reported (FUN_00a1cd10) and the
 * data saved (FUN_00a26130), as FUN_00ad2cf0 does. Returns 0. */
int FUN_001b3560(lua_State *state) /* derived name */
{
    if (argumentCount(state) != 1)
        return 0;
    Name stat = nameArgument(state, 1);
    static const Name D_57c9138(D_155d81f, false);
    if (stat == D_57c9138) {
        Counts001b3560 *counts = D_57c9390->unknown108->counts;
        int count = ++counts->cacheEats;
        if (count >= FUN_00a285e0()->cacheEats)
            FUN_00cb5f90(D_5938c40->unknownf68, D_15a3e6d);
        FUN_00a1cd10(D_15a3e6d, counts->cacheEats);
        FUN_00a26130(D_57c9390->unknown108);
    } else {
        static const Name D_57c913c(D_155d835, false);
        if (stat == D_57c913c) {
            Counts001b3560 *counts = D_57c9390->unknown108->counts;
            int count = ++counts->tailRescues;
            if (count >= FUN_00a285e0()->tailRescues)
                FUN_00cb5f90(D_5938c40->unknownf68, D_15a3e54);
            FUN_00a1cd10(D_15a3e54, counts->tailRescues);
            FUN_00a26130(D_57c9390->unknown108);
        }
    }
    return 0;
}
