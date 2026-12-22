/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9958.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0042b390 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in declaration order, 6 lists,
 * each destroyed by the array destructor the compiler writes for it (0x42c310,
 * 0x42c380, 0x42c3f0, 0x42c460, 0x42c560, 0x42c5d0). FUN_00429e00 reads all
 * but the fourth (D_57d4870). */

extern const char D_156ac0e[184];
extern const char D_156acc6[24];
extern const char D_156acde[20];
extern const char D_156acf2[20];
extern const char D_156d61b[29];
extern const char D_15a6523[6];
extern const char D_15b7c67[8];
extern const char D_15c8db4[7];

/* an entry of 8 bytes, the name first: the initializer stores the name
 * only, and the destructor releases the name only (the second word not
 * traced) */
struct Entry0042b390 { /* derived name */

    Entry0042b390(const Name &name) : name(name) {}

    template <size_t N> Entry0042b390(const char (&string)[N], bool add = true) : name(string, add)
    {
    }

    Name name;    /* +0x0 */
    u32 unknown4; /* +0x4 */
};

static Name D_57d4680[] = {Name(D_156ac0e, false), Name(D_156ac0e, false), Name(D_156ac0e, false),
                           Name(D_156ac0e, false), Name(D_156ac0e, false), Name(D_156ac0e, false),
                           Name(D_156ac0e, false), Name(D_15c8db4, false), Name(D_15a6523, false),
                           Name(D_15c8db4, false), Name(D_15c8db4, false)};

static Name D_57d46b0[] = {Name(D_15c8db4, false),
                           Name(D_15c8db4, false),
                           Name(D_15c8db4, false),
                           Name(D_15c8db4, false),
                           Name(D_15c8db4, false),
                           Name(D_15c8db4, false),
                           Name(D_15c8db4, false),
                           Name(),
                           Name(),
                           Name(),
                           Name()};

static Name D_57d46e0[] = {
    Name(), Name(), Name(D_156d61b, false), Name(), Name(), Name(), Name(), Name(), Name(),
    Name(), Name()};

static Entry0042b390 D_57d4870[] = {
    {D_15b7c67, false}, {D_156acc6, false}, {D_156acde, false}, {D_156acf2, false}};

static Name D_57d4710[][4] = {{Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acc6, false), Name(D_156acc6, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acc6, false), Name(D_156acc6, false)},
                              {Name(D_156acf2, false), Name(D_156acf2, false),
                               Name(D_156acf2, false), Name(D_156acf2, false)},
                              {Name(D_156acf2, false), Name(D_156acf2, false),
                               Name(D_156acf2, false), Name(D_156acf2, false)}};

static Name D_57d47c0[][4] = {{Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acc6, false), Name(D_156acc6, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acde, false), Name(D_156acde, false)},
                              {Name(D_156acc6, false), Name(D_156acc6, false),
                               Name(D_156acc6, false), Name(D_156acc6, false)},
                              {Name(D_156acf2, false), Name(D_156acf2, false),
                               Name(D_156acf2, false), Name(D_156acf2, false)},
                              {Name(D_156acf2, false), Name(D_156acf2, false),
                               Name(D_156acf2, false), Name(D_156acf2, false)}};

extern Type00503fb0 *D_57d23f0; /* derived name: the type "HitActionParams" registers */
/* derived names: the DeadMinSpeed and the four HitRange values of each of
 * the eleven objects, constants of this file: their loads pass the stores
 * before them (0x42a949 and 0x42a951, before 0x42a959) */
static const float D_14efa70[11] = {
#include "gen/D_14efa70.inc"
};
static const float D_14efaa0[11][4] = {
#include "gen/D_14efaa0.inc"
};

/* FUN_00429e00, the constructor: an object of the type "HitActionParams"
 * made under the empty name for each reference, the references' addresses
 * put in the list, and each object's fields set from the lists above. */
Object016a9958::Object016a9958(const Name &name) : Object016b9108(name)
{
    params28.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params30.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params38.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params40.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params48.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params50.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params58.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params60.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params68.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params70.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));
    params78.set(static_cast<Object016a91c8 *>(FUN_00cbc5a0(D_5945a38, D_57d23f0, Name(), 0)));

    list[0] = &params28;
    list[1] = &params30;
    list[2] = &params38;
    list[3] = &params40;
    list[4] = &params48;
    list[5] = &params50;
    list[6] = &params58;
    list[7] = &params60;
    list[8] = &params68;
    list[9] = &params70;
    list[10] = &params78;

    for (int i = 0; i < COUNT; ++i) {
        AtomicRef0045c470<Object016a91c8> &params = *list[i];
        params->Sender = D_57d4680[i];
        params->EquipSoldierSender = D_57d46b0[i];
        params->DeadMinSpeed = D_14efa70[i];
        for (int j = 0; j < 4; ++j)
            params->setHitRange(j, D_14efaa0[i][j]);
        params->ForceSamplingAssetName = D_57d46e0[i];
        for (int j = 0; j < 4; ++j)
            params->RangeAction[j] = D_57d4710[i][j];
        for (int j = 0; j < 4; ++j)
            params->RangeActionL[j] = D_57d47c0[i][j];
    }
}
