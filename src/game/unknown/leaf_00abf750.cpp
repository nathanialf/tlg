/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component0043c0c0.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_states00abf490.h"

/* 0xabf490: the states' pointers and the flags cleared, the owner kept, the
 * fourteen states made, the one of kind 1 between the kinds 7 and 8 */
Object00abf490::Object00abf490(Object016a9a38 *owner)
    : unknown8(0), unknown10(0), unknown18(0), unknown20(0), unknown28(0), unknown30(0),
      unknown38(0), unknown40(0), unknown48(0), unknown50(0), unknown58(0), unknown60(0),
      unknown68(0), unknown70(0), unknown78(0), flag80(0), unknown81(0)
{
    this->owner = owner;
    unknown8 = new Object016b3730(this);
    unknown18 = new Object016b3780(this);
    unknown20 = new Object016b37d0(this);
    unknown28 = new Object016b3820(this);
    unknown30 = new Object016b3640(this);
    unknown38 = new Object016b35a0(this);
    unknown40 = new Object016b3550(this);
    unknown10 = new Object016b3960(this);
    unknown48 = new Object016b35f0(this);
    unknown50 = new Object016b38c0(this);
    unknown58 = new Object016b36e0(this);
    unknown60 = new Object016b3910(this);
    unknown68 = new Object016b3870(this);
    unknown70 = new Object016b3690(this);
    unknown84 = -1;
}

/* FUN_00abf750 */
Object00abf490::~Object00abf490()
{
    owner = 0;
    delete unknown8;
    delete unknown10;
    delete unknown18;
    delete unknown20;
    delete unknown28;
    delete unknown30;
    delete unknown38;
    delete unknown40;
    delete unknown48;
    delete unknown50;
    delete unknown58;
    delete unknown60;
    delete unknown68;
    delete unknown70;
}

/* derived names for FUN_00abf840, the fields it reads. Its address follows
 * the destructor's (0xabf750, 0xef bytes, ends at 0xabf83f) and the
 * constructor's (0xabf490), and it reads the states the two keep (+0x10 to
 * +0x70), so it is written in the class's unit. */

/* a scene node as compared here: by its name */
typedef Object016b9108 Node00abf840; /* derived name */

/* what the game's record at +0x50 points at with +0x18: its node at +0x5b8 */
struct Target00abf840 { /* derived name */
    u8 unknown0[0x5b8];
    Node00abf840 *node5b8; /* +0x5b8 */
};

struct Holder00abf840 { /* derived name */
    u8 unknown0[0x18];
    Target00abf840 *target18; /* +0x18 */
};

/* the game's record at +0x900 of the object at +0x38 of the world */
struct Game00abf840 { /* derived name */
    u8 unknown0[0x50];
    Holder00abf840 *holder50; /* +0x50 */
    u8 unknown58[0xe8 - 0x58];
    Name playerName; /* +0xe8: compared with the owner's name */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Game00abf840 *game900; /* +0x900 */
};

struct Pad057c9390_b8 { /* derived name */
    u8 unknown0[0x60];
    u8 buttons60; /* +0x60: bit 1 and bit 2 tested */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
    u8 unknown40[0xb8 - 0x40];
    Pad057c9390_b8 *padb8; /* +0xb8 */
};

extern Object057c9390 *D_57c9390;

/* five names a controller's name at +0x4e8 is looked up in, func_0045f8f0.cpp's
 * list (an entry of 8 bytes, the name first) */
struct Listed00abf840 { /* derived name */
    Name name;          /* +0x0 */
    u32 unknown4;       /* +0x4 */
};

extern Listed00abf840 D_57d5340[5];

bool FUN_004590c0(const Component0043c0c0 *soldier); /* derived name */

/* whether the soldier is the game's player */
static inline bool isPlayer(const Component0043c0c0 *soldier,
                            const Game00abf840 *game) /* derived name */
{
    return soldier && game->playerName == soldier->name;
}

static inline bool isListed(const Name &name) /* derived name */
{
    for (int i = 0; i < 5; i++) {
        if (name == D_57d5340[i].name)
            return true;
    }
    return false;
}

/* whether a controller's kind is in the range (9 and 10) the state at +0x18 is for */
static inline bool isClimbing(int kind) /* derived name */
{
    return kind >= 9 && kind <= 10;
}

/* the owner's state, in the order of the tests: the owner busy (+0x47c), the
 * player, +0x9dc, the game's target on the owner's node, the first part's
 * controller of the wanted kind on that node with a listed name, the state
 * at +0x390 against the distance and the pad, the second part's kind, and
 * FUN_004590c0. The kinds 9 and 10 are the else of the others (the compare
 * kept `cmp 2; jae`: the arm laid out after them, cookbook 31580). The
 * parts' type tests are the link's inline walk (func_00503fb0.cpp). */
State00abf750 *Object00abf490::FUN_00abf840()
{
    Component0043c0c0 *soldier = static_cast<Component0043c0c0 *>(owner);
    if (soldier->unknown47c != 0)
        return unknown70;
    if (isPlayer(soldier, D_57c9390->unknown38->game900))
        return unknown30;
    if (soldier->unknown9dc)
        return unknown58;

    Object057c9390 *world = D_57c9390;
    Game00abf840 *game = world->unknown38->game900;
    Target00abf840 *target = game->holder50->target18;
    if (target && soldier->node && target->node5b8 && target->node5b8->name == soldier->node->name)
        return unknown60;

    const SoldierTargetInfo *info = soldier->targetInfo->target40;
    if (info && info->taken87 && info->soldierTarget.get()) {
        SoldierTargetPlayer *player = static_cast<SoldierTargetPlayer *>(info->soldierTarget.get());
        if (isA(player, D_57d84e0) && player->reference5c0.get() &&
            player->reference5c0.get()->name == soldier->node->name && isListed(player->name4e8))
            return unknown68;
    }

    State004590c0 *state = soldier->state390;
    if (state && (state->unknown38 || state->unknown39)) {
        if (soldier->time520 <= 5.0f && !(world->padb8->buttons60 & 2)) {
            unknown81 = 1;
            return unknown10;
        }
        if (unknown81) {
            if (world->padb8->buttons60 & 4)
                return unknown10;
            unknown81 = 0;
        }
    }

    info = soldier->targetInfo->target50;
    if (info && info->taken87 && info->soldierTarget.get()) {
        SoldierTargetPlayer *player = static_cast<SoldierTargetPlayer *>(info->soldierTarget.get());
        int kind = player->kind;
        if (!isClimbing(kind)) {
            if (kind == 0) {
                bool held = isA(player, D_57d84e0) && player->unknown5a8 != 0;
                if (world->unknown38->game900->playerName.index != 0)
                    return unknown48;
                if (!held && (soldier->unknown48e || soldier->unknown48f))
                    return unknown38;
                return unknown20;
            }
            if (kind == 1)
                return unknown40;
        } else {
            return unknown18;
        }
    }

    if (FUN_004590c0(soldier))
        return unknown50;
    return unknown10;
}
