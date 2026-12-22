/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00455630 (22/69, 257 bytes for 263): the base keeps the choice as a bool (`sete al; je` past the float test, `setae al`, then `test al, al`) and reads the point's first lane through the address both paths leave in r12; here JumpThreading branches on each test and the kept path reads +0x5b0 directly. Callees returning by value give the base's two temporaries (0x30 frame); the function itself is void (no `mov rax, r14`). */
#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the game's record at +0x900 of the record at +0x38 of the
 * object at 0x57c9390, seen from here: a float at +0x44 and the frame's
 * count at +0xe8 */
struct Record00455630_900 { /* derived name */
    u8 unknown0[0x44];
    float unknown44; /* +0x44 */
    u8 unknown48[0xa0];
    int frameE8; /* +0xe8 */
};

struct Record00455630_38 { /* derived name */
    u8 unknown0[0x900];
    Record00455630_900 *unknown900; /* +0x900 */
};

struct Game00455630 { /* derived name */
    u8 unknown0[0x38];
    Record00455630_38 *unknown38; /* +0x38 */
};

extern Game00455630 *D_57c9390;

/* derived name: the kind FUN_00455630 compares the part's with */
extern const Name D_57d5378;

/* derived names: the part at +0x340 of the soldier: a kind at +0x24 */
struct Part00455630 { /* derived name */
    u8 unknown0[0x24];
    int kind24; /* +0x24 */
};

/* derived names: the soldier (the component FUN_004553c0 is given): the
 * frame it was last looked at in at +0xc, the part at +0x340, a float at
 * +0x4cc and the point kept at +0x5b0 */
struct Soldier00455630 { /* derived name */
    u8 unknown0[0xc];
    int frameC; /* +0xc */
    u8 unknown10[0x330];
    Part00455630 *part340; /* +0x340 */
    u8 unknown348[0x184];
    float unknown4cc; /* +0x4cc */
    u8 unknown4d0[0xe0];
    Float4A point5b0; /* +0x5b0 */
};

/* the two ways of finding the point, each returned through the hidden
 * pointer (0x4553c0 and 0x43c530, not written) */
Float4A FUN_004553c0(Soldier00455630 *soldier, int unknown); /* derived name */
Float4A FUN_0043c530(Soldier00455630 *soldier, int unknown); /* derived name */

/* derived name: the soldier's point (called twice by FUN_01206720): kept at
 * +0x5b0 while the soldier's frame is the game's; otherwise found again,
 * by FUN_004553c0 when the part's kind is the one at 0x57d5378 or the float
 * at +0x4cc plus 0.1 reaches the game's at +0x44, else by FUN_0043c530 */
void FUN_00455630(Float4 *point, Soldier00455630 *soldier)
{
    if (!soldier || D_57c9390->unknown38->unknown900->frameE8 != soldier->frameC) {
        const bool near = soldier->part340->kind24 == D_57d5378.index ||
                          soldier->unknown4cc + 0.1f >= D_57c9390->unknown38->unknown900->unknown44;
        if (near)
            soldier->point5b0 = FUN_004553c0(soldier, 0);
        else
            soldier->point5b0 = FUN_0043c530(soldier, 0);
    }
    *point = soldier->point5b0;
}
