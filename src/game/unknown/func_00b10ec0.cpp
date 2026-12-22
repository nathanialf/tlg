/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_guide00b10ec0.h"
#include "tlg_game_name.h"
#include "tlg_game_record01390030.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b10ec0 is this file's static initializer: the
 * vectors of tlg_game_vector.h, two names, a list of four names at 0x5831c30
 * (three guide sets, each the name of a function's own static built on its
 * first use, and the empty name; destroyed by the array destructor the
 * compiler writes for it, FUN_00b12420, registered at 0xb111f3), the table of
 * the guide sets and the record of the objects the conditions read. */
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58327b0(D_15cb5dd, false);
Name D_58327b4(D_15cb5e6, false);

static const Name &guideSetBasicThrow() /* derived name */
{
    static const Name D_58327b8("GuideSet_Basic_Throw", false);
    return D_58327b8;
}

static const Name &guideSetBasicLet() /* derived name */
{
    static const Name D_58327bc("GuideSet_Basic_Let", false);
    return D_58327bc;
}

static const Name &guideSetBasicPut() /* derived name */
{
    static const Name D_58327c0("GuideSet_Basic_Put", false);
    return D_58327c0;
}

static const Name &guideSetOPMove() /* derived name */
{
    static const Name D_58327c4("GuideSet_OP_Move", false);
    return D_58327c4;
}

static const Name &guideSetBasicMove() /* derived name */
{
    static const Name D_58327c8("GuideSet_Basic_Move", false);
    return D_58327c8;
}

static const Name &guideSetBasicCamera() /* derived name */
{
    static const Name D_58327cc("GuideSet_Basic_Camera", false);
    return D_58327cc;
}

static const Name &guideSetBasicMoveOnLedgeHang() /* derived name */
{
    static const Name D_58327d0("GuideSet_Basic_MoveOnLedgeHang", false);
    return D_58327d0;
}

static const Name &guideSetBasicMoveOnLedge() /* derived name */
{
    static const Name D_58327d4("GuideSet_Basic_MoveOnLedge", false);
    return D_58327d4;
}

static const Name &guideSetBasicMoveChain() /* derived name */
{
    static const Name D_58327d8("GuideSet_Basic_MoveChain", false);
    return D_58327d8;
}

static const Name &guideSetGestureCallCondor() /* derived name */
{
    static const Name D_58327dc("GuideSet_Gesture_CallCondor", false);
    return D_58327dc;
}

static const Name &guideSetGestureAll() /* derived name */
{
    static const Name D_58327e0("GuideSet_Gesture_All", false);
    return D_58327e0;
}

static const Name &guideSetBasicGestureJump() /* derived name */
{
    static const Name D_58327e4("GuideSet_Basic_Gesture_Jump", false);
    return D_58327e4;
}

static const Name &guideSetATPushBox() /* derived name */
{
    static const Name D_58327e8("GuideSet_AT_PushBox", false);
    return D_58327e8;
}

static const Name &guideSetATAttack() /* derived name */
{
    static const Name D_58327ec("GuideSet_AT_Attack", false);
    return D_58327ec;
}

static const Name &guideSetBasicApSpear() /* derived name */
{
    static const Name D_58327f0("GuideSet_Basic_ApSpear", false);
    return D_58327f0;
}

static const Name &guideSetBasicPullSpear() /* derived name */
{
    static const Name D_58327f4("GuideSet_Basic_PullSpear", false);
    return D_58327f4;
}

static const Name &guideSetBasicCatchObj() /* derived name */
{
    static const Name D_58327f8("GuideSet_Basic_CatchObj", false);
    return D_58327f8;
}

static const Name &guideSetBasicPullObj() /* derived name */
{
    static const Name D_58327fc("GuideSet_Basic_PullObj", false);
    return D_58327fc;
}

static const Name &guideSetBasicPushPull() /* derived name */
{
    static const Name D_5832800("GuideSet_Basic_PushPull", false);
    return D_5832800;
}

static const Name &guideSetBasicPull() /* derived name */
{
    static const Name D_5832804("GuideSet_Basic_Pull", false);
    return D_5832804;
}

/* the sets' own statics of the three names the list above also holds: a static for each use
 * (0x5832808, 0x583280c and 0x5832810, built at 0xb11ecc, 0xb11fb1 and 0xb12068) */
static const Name &setBasicThrow() /* derived name */
{
    static const Name D_5832808("GuideSet_Basic_Throw", false);
    return D_5832808;
}

static const Name &setBasicLet() /* derived name */
{
    static const Name D_583280c("GuideSet_Basic_Let", false);
    return D_583280c;
}

static const Name &setBasicPut() /* derived name */
{
    static const Name D_5832810("GuideSet_Basic_Put", false);
    return D_5832810;
}

static const Name &guideSetBasicReleaseLedge() /* derived name */
{
    static const Name D_5832814("GuideSet_Basic_ReleaseLedge", false);
    return D_5832814;
}

static const Name &guideSetBasicReleaseCondor() /* derived name */
{
    static const Name D_5832818("GuideSet_Basic_ReleaseCondor", false);
    return D_5832818;
}

static const Name &guideSetChangeSprayColor() /* derived name */
{
    static const Name D_583281c("GuideSet_ChangeSprayColor", false);
    return D_583281c;
}

Name D_5831c30[] = {guideSetBasicThrow(), guideSetBasicLet(), guideSetBasicPut(), Name()};

/* derived names: the 23 guide sets at 0x5831c40, 0x68 bytes each: the set's
 * name and six pointers to a guide's functions, the first two of them
 * conditions (al tested; the later ones only set and clear the files' flags),
 * those left out null (each null written: stored after the set's name and not
 * by a clear of the whole set first, 0xb11802 to 0xb1182a). The sets' names are statics of their own functions:
 * the list's three are made again for the sets (entries 17 to 19). The array
 * is destroyed by FUN_00b12520 (registered at 0xb1236a), which releases each
 * set's name from the last to the first. */
struct GuideSet00b10ec0 {
    Name name;
    bool (Guide00b10ec0::*unknown8)();  /* +0x8 */
    bool (Guide00b10ec0::*unknown18)(); /* +0x18 */
    void (Guide00b10ec0::*unknown28)(); /* +0x28 */
    void (Guide00b10ec0::*unknown38)(); /* +0x38 */
    void (Guide00b10ec0::*unknown48)(); /* +0x48 */
    void (Guide00b10ec0::*unknown58)(); /* +0x58 */
};

GuideSet00b10ec0 D_5831c40[] = {
    {guideSetOPMove(), 0, &Guide00b10ec0::FUN_00b0ffe0, 0, 0, 0, 0},
    {guideSetBasicMove(), 0, &Guide00b10ec0::FUN_00b0ffe0, 0, 0, 0, 0},
    {guideSetBasicCamera(), 0, &Guide00b10ec0::FUN_00b10040, 0, 0, 0, 0},
    {guideSetBasicMoveOnLedgeHang(), 0, &Guide00b10ec0::FUN_00b0ffe0, 0, 0, 0, 0},
    {guideSetBasicMoveOnLedge(), 0, &Guide00b10ec0::FUN_00b0ffe0, 0, 0, 0, 0},
    {guideSetBasicMoveChain(), 0, &Guide00b10ec0::FUN_00b0ffe0, 0, 0, 0, 0},
    {guideSetGestureCallCondor(), 0, 0, &Guide00b10ec0::FUN_00b100a0, &Guide00b10ec0::FUN_00b100b0,
     0, 0},
    {guideSetGestureAll(), &Guide00b10ec0::FUN_00b100c0, 0, 0, 0, 0, 0},
    {guideSetBasicGestureJump(), &Guide00b10ec0::FUN_00b100c0, 0, 0, 0, 0, 0},
    {guideSetATPushBox(), 0, 0, &Guide00b10ec0::FUN_00b10160, &Guide00b10ec0::FUN_00b10170, 0, 0},
    {guideSetATAttack(), &Guide00b10ec0::FUN_00b10180, 0, 0, 0, 0, 0},
    {guideSetBasicApSpear(), &Guide00b10ec0::FUN_00b10220, 0, 0, 0, 0, 0},
    {guideSetBasicPullSpear(), &Guide00b10ec0::FUN_00b10250, 0, 0, 0, 0, 0},
    {guideSetBasicCatchObj(), &Guide00b10ec0::FUN_00b10280, &Guide00b10ec0::FUN_00b10510, 0, 0, 0,
     0},
    {guideSetBasicPullObj(), &Guide00b10ec0::FUN_00b105c0, 0, 0, 0, 0, 0},
    {guideSetBasicPushPull(), &Guide00b10ec0::FUN_00b10610, 0, 0, 0, 0, 0},
    {guideSetBasicPull(), &Guide00b10ec0::FUN_00b10660, 0, 0, 0, 0, 0},
    {setBasicThrow(), &Guide00b10ec0::FUN_00b106c0, 0, 0, 0, &Guide00b10ec0::FUN_00b108b0,
     &Guide00b10ec0::FUN_00b108c0},
    {setBasicLet(), &Guide00b10ec0::FUN_00b108d0, 0, 0, 0, 0, 0},
    {setBasicPut(), &Guide00b10ec0::FUN_00b108e0, 0, 0, 0, 0, 0},
    {guideSetBasicReleaseLedge(), &Guide00b10ec0::FUN_00b10a30, &Guide00b10ec0::FUN_00b10bf0, 0, 0,
     0, &Guide00b10ec0::FUN_00b10c10},
    {guideSetBasicReleaseCondor(), &Guide00b10ec0::FUN_00b10c20, &Guide00b10ec0::FUN_00b10d20, 0, 0,
     0, &Guide00b10ec0::FUN_00b10d40},
    {guideSetChangeSprayColor(), &Guide00b10ec0::FUN_00b10d50, &Guide00b10ec0::FUN_00b10d80, 0, 0,
     0, 0},
};

Record01390030 D_5832598; /* derived name: its last five are 0x58325c0 to 0x58325e0 */
