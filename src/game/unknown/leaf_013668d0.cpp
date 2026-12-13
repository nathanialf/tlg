/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record01361d60.h"
#include "tlg_game_object016c7020.h"

extern const char D_1595794[18];
extern const char D_1594052[6];
extern const char D_15a2f8b[11];
extern const char D_15a2f96[11];
extern const char D_15a2fa1[11];
extern const char D_15a2fac[12];
extern const char D_15a2fb8[13];
extern const char D_15a2fc5[11];
extern const char D_15a2fd0[13];
extern const char D_15a2fdd[15];
extern const char D_15a301f[10];
extern const char D_15a3029[14];

/* derived name: a table of flag names as leaf_006e1cc0.cpp's at 0x5814670,
 * read once here for every list */
extern Object016c7020 *D_5945e00; /* derived name */

/* derived names: a member of Object016b4ac0 at +0x57d0 and again at +0x5930
 * (its constructor calls this one for each, 0x709e04 and 0x709e10), 0x160
 * bytes: a name, the bits of eleven flag names and of three more on their
 * own, a Record01361d60 and a counted reference. What reads them is not
 * traced. */
struct Member013668d0 { /* derived name */
    Member013668d0();

    void *unknown0;                            /* +0x0 */
    Name name8;                                /* +0x8 */
    u32 flagsc;                                /* +0xc */
    Record01361d60 record10;                   /* +0x10 */
    u8 unknown138[0x8];                        /* +0x138 */
    AtomicRef0045c470<Object016b9108> held140; /* +0x140 */
    u8 unknown144[0x4];                        /* +0x144 */
    float distance148;                         /* +0x148 */
    u32 flags14c;                              /* +0x14c */
    u32 flags150;                              /* +0x150 */
    u32 flags154;                              /* +0x154 */
    u8 unknown158[0x8];                        /* +0x158 */
};

/* FUN_013668d0: the name set (a copy of the string, literal false), the
 * flag bits looked up by name, the reference emptied and the distance the
 * largest float */
// NONMATCHING: 154/164, 702 bytes as the base's: only the two strings kept across the calls (0x15a2fb8,
// 0x15a2fc5) are in r13 and r12 where the base has r12 and r13 (the same in a mini with the callees' units)
Member013668d0::Member013668d0()
{
    unknown0 = 0;
    name8 = Name(D_1595794, false);
    Object016c7020 *const flags = D_5945e00;
    flagsc = 0;
    flagsc |= flags->bits(D_1594052);
    flagsc |= flags->bits(D_15a2f8b);
    flagsc |= flags->bits(D_15a2f96);
    flagsc |= flags->bits(D_15a2fa1);
    flagsc |= flags->bits(D_15a2fac);
    flagsc |= flags->bits(D_15a2fb8);
    flagsc |= flags->bits(D_15a2fc5);
    flagsc |= flags->bits(D_15a2fd0);
    flagsc |= flags->bits(D_15a301f);
    flagsc |= flags->bits(D_15a3029);
    flagsc |= flags->bits(D_15a2fdd);
    flags14c = flags->bits(D_15a2fac);
    flags150 = flags->bits(D_15a2fb8);
    flags154 = flags->bits(D_15a2fc5);
    held140.clear();
    distance148 = FLT_MAX;
}
