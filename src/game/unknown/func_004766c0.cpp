/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a9d90.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004766c0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in declaration order, 6 lists,
 * each destroyed by the array destructor the compiler writes for it (0x477570,
 * 0x4775e0, 0x477650, 0x477870, 0x4778e0, 0x477950). FUN_00475070 reads all
 * but the third (D_57d6500). */

extern const char D_156d60e[13];
extern const char D_156d61b[29];
extern const char D_156d638[8];
extern const char D_156d640[17];
extern const char D_156d651[13];
extern const char D_156d65e[15];
extern const char D_156d66d[14];
extern const char D_156d67b[14];
extern const char D_156d689[19];
extern const char D_156d69c[18];
extern const char D_15b7c67[8];

static Name D_57d6290[] = {Name(D_156d60e, false),
                           Name(D_156d60e, false),
                           Name(D_156d60e, false),
                           Name(D_156d60e, false),
                           Name(D_156d60e, false),
                           Name(D_156d60e, false),
                           Name(D_156d60e, false),
                           Name(),
                           Name(),
                           Name(),
                           Name()};

static Name D_57d62c0[] = {
    Name(), Name(), Name(D_156d61b, false), Name(), Name(), Name(), Name(), Name(), Name(),
    Name(), Name()};

static Name D_57d6500[] = {Name(D_15b7c67, false), Name(D_156d638, false), Name(D_156d640, false),
                           Name(D_156d651, false), Name(D_156d65e, false), Name(D_156d66d, false),
                           Name(D_156d67b, false), Name(D_156d689, false), Name(D_156d69c, false)};

static Name D_57d62f0[][4] = {
    {Name(D_156d638, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d640, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d66d, false), Name(D_156d66d, false), Name(D_156d69c, false),
     Name(D_156d69c, false)},
    {Name(D_156d640, false), Name(D_156d640, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d651, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d65e, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d640, false), Name(), Name(D_156d689, false), Name(D_156d69c, false)},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()}};

static Name D_57d63a0[][4] = {
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d66d, false), Name(D_156d66d, false), Name(D_156d69c, false),
     Name(D_156d69c, false)},
    {Name(D_156d640, false), Name(D_156d640, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d689, false), Name(), Name(D_156d689, false), Name(D_156d69c, false)},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()}};

static Name D_57d6450[][4] = {
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d66d, false), Name(D_156d66d, false), Name(D_156d69c, false),
     Name(D_156d69c, false)},
    {Name(D_156d640, false), Name(D_156d640, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d67b, false), Name(D_156d67b, false), Name(D_156d689, false),
     Name(D_156d69c, false)},
    {Name(D_156d689, false), Name(), Name(D_156d689, false), Name(D_156d69c, false)},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()},
    {Name(), Name(), Name(), Name()}};

extern Type00503fb0 *D_57d23f0; /* derived name: the type "HitActionParams" registers */
/* derived names: the DeadMinSpeed and the four HitRange values of each of
 * the eleven objects, constants of this file: their loads pass the stores
 * before them (0x475b4d and 0x475b55, before 0x475b5d) */
static const float D_14efd90[11] = {
#include "gen/D_14efd90.inc"
};
static const float D_14efdc0[11][4] = {
#include "gen/D_14efdc0.inc"
};

/* FUN_00475070, the constructor: an object of the type "HitActionParams"
 * made under the empty name for each reference, the references' addresses
 * put in the list, and each object's fields set from the lists above. */
Object016a9d90::Object016a9d90(const Name &name) : Object016b9108(name)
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
        params->Sender = D_57d6290[i];
        params->DeadMinSpeed = D_14efd90[i];
        for (int j = 0; j < 4; ++j)
            params->setHitRange(j, D_14efdc0[i][j]);
        params->ForceSamplingAssetName = D_57d62c0[i];
        for (int j = 0; j < 4; ++j)
            params->RangeAction[j] = D_57d62f0[i][j];
        for (int j = 0; j < 4; ++j)
            params->RangeActionL[j] = D_57d63a0[i][j];
        for (int j = 0; j < 4; ++j)
            params->RangeActionHardType[j] = D_57d6450[i][j];
    }
}
