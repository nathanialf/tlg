/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

struct ScriptFunctions05938c40; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x40];
    ScriptFunctions05938c40 *functions;
};

extern Object05938c40 *D_5938c40;

void FUN_00c89a10(ScriptFunctions05938c40 *registry, const char *name); /* derived name */

/* The 36 script names this function hands to the registry, the base's own
 * string objects, in the order of the calls. */
extern const char D_159cb1c[14];
extern const char D_159cb3e[14];
extern const char D_159cb5c[15];
extern const char D_159cb80[15];
extern const char D_159cba0[16];
extern const char D_159cbc6[16];
extern const char D_159cbe8[18];
extern const char D_159cc12[18];
extern const char D_159cc38[20];
extern const char D_159cc67[20];
extern const char D_159cc96[20];
extern const char D_159ccc0[20];
extern const char D_159ccea[21];
extern const char D_159cd16[21];
extern const char D_159cdb0[15];
extern const char D_159d156[9];
extern const char D_159cdd0[17];
extern const char D_159ce2c[20];
extern const char D_159cdf4[21];
extern const char D_159ce62[19];
extern const char D_159ce8e[19];
extern const char D_159ceb6[20];
extern const char D_159cee4[20];
extern const char D_159cf0e[18];
extern const char D_159cf5c[19];
extern const char D_159cfa6[18];
extern const char D_159cfcf[20];
extern const char D_159cffc[21];
extern const char D_159d02b[23];
extern const char D_159d05e[14];
extern const char D_159d07c[27];
extern const char D_159d0b7[27];
extern const char D_159d0ef[27];
extern const char D_159d12c[15];
extern const char D_159d16c[21];
extern const char D_159d198[13];

/* derived name: FUN_008d2560 calls this when its object at +0x1c8 is set,
 * before releasing that object: each of 36 script names is handed in turn to
 * the script registry at +0x40 of D_5938c40 (FUN_00c89a10, the last a tail
 * call). The registry pointer is read again for every call. */
void FUN_008eb740() /* derived name */
{
    FUN_00c89a10(D_5938c40->functions, D_159cb1c);
    FUN_00c89a10(D_5938c40->functions, D_159cb3e);
    FUN_00c89a10(D_5938c40->functions, D_159cb5c);
    FUN_00c89a10(D_5938c40->functions, D_159cb80);
    FUN_00c89a10(D_5938c40->functions, D_159cba0);
    FUN_00c89a10(D_5938c40->functions, D_159cbc6);
    FUN_00c89a10(D_5938c40->functions, D_159cbe8);
    FUN_00c89a10(D_5938c40->functions, D_159cc12);
    FUN_00c89a10(D_5938c40->functions, D_159cc38);
    FUN_00c89a10(D_5938c40->functions, D_159cc67);
    FUN_00c89a10(D_5938c40->functions, D_159cc96);
    FUN_00c89a10(D_5938c40->functions, D_159ccc0);
    FUN_00c89a10(D_5938c40->functions, D_159ccea);
    FUN_00c89a10(D_5938c40->functions, D_159cd16);
    FUN_00c89a10(D_5938c40->functions, D_159cdb0);
    FUN_00c89a10(D_5938c40->functions, D_159d156);
    FUN_00c89a10(D_5938c40->functions, D_159cdd0);
    FUN_00c89a10(D_5938c40->functions, D_159ce2c);
    FUN_00c89a10(D_5938c40->functions, D_159cdf4);
    FUN_00c89a10(D_5938c40->functions, D_159ce62);
    FUN_00c89a10(D_5938c40->functions, D_159ce8e);
    FUN_00c89a10(D_5938c40->functions, D_159ceb6);
    FUN_00c89a10(D_5938c40->functions, D_159cee4);
    FUN_00c89a10(D_5938c40->functions, D_159cf0e);
    FUN_00c89a10(D_5938c40->functions, D_159cf5c);
    FUN_00c89a10(D_5938c40->functions, D_159cfa6);
    FUN_00c89a10(D_5938c40->functions, D_159cfcf);
    FUN_00c89a10(D_5938c40->functions, D_159cffc);
    FUN_00c89a10(D_5938c40->functions, D_159d02b);
    FUN_00c89a10(D_5938c40->functions, D_159d05e);
    FUN_00c89a10(D_5938c40->functions, D_159d07c);
    FUN_00c89a10(D_5938c40->functions, D_159d0b7);
    FUN_00c89a10(D_5938c40->functions, D_159d0ef);
    FUN_00c89a10(D_5938c40->functions, D_159d12c);
    FUN_00c89a10(D_5938c40->functions, D_159d16c);
    FUN_00c89a10(D_5938c40->functions, D_159d198);
}
