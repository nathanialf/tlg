/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_markerevent00ad3090.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016aa320.h"
#include "tlg_types.h"

/* derived names: the player's target (+0x18 of the soldiers' targets,
 * tlg_game_holder004b6fe0.h, at +0x50 of the record at +0x900 of the object
 * at +0x38 of the object the pointer at 0x57c9390 holds): unless
 * FUN_004ba970 says so of it or its names at +0x508 hold the one at
 * 0x582c768, the player it holds is asked for the control command at
 * 0x582c76c. A marker's handler (FUN_00ad3090's second table): it takes the
 * event and does not read it. */
struct Member057c9390_38_900_50 { /* derived name */
    u8 unknown0[0x18];
    SoldierTargetPlayer *unknown18; /* +0x18 */
};

struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x50];
    Member057c9390_38_900_50 *unknown50; /* +0x50 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Member057c9390_38_900 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern Name D_582c768;
extern Name D_582c76c;

void FUN_00ad1c10(MarkerEvent00ad3090 *) /* derived name */
{
    SoldierTargetPlayer *target = D_57c9390->unknown38->unknown900->unknown50->unknown18;
    if (!target || FUN_004ba970(target))
        return;
    if (target->names508.indexOf(D_582c768) >= 0)
        return;
    if (Object016a96d0 *player = static_cast<Object016a96d0 *>(target->reference4e0.get()))
        player->requestCtrlCmd(D_582c76c);
}
