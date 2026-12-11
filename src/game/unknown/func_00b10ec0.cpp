/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: FUN_00b10ec0 is this file's static initializer (5458
 * bytes, not written yet beyond the list below). Among its objects, a list
 * of four names at 0x5831c30: three guide sets, each the name of a function's
 * own static built on its first use (guards at 0x5832820, 0x5832828 and
 * 0x5832830, the names at 0x58327b8, 0x58327bc and 0x58327c0, each
 * registered with Name's destructor), copied into the list, and the empty
 * name; the list is destroyed by the array destructor the compiler writes
 * for it, FUN_00b12420 (registered at 0xb111f3). What reads the list is not
 * traced. */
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

// NONMATCHING: the initializer FUN_00b10ec0 is not written beyond this list (round 850E)
Name D_5831c30[] = {guideSetBasicThrow(), guideSetBasicLet(), guideSetBasicPut(), Name()};

/* derived names: the 23 guide sets at 0x5831c40, 0x68 bytes each: the set's name and six
 * 16-byte pairs of a function's address and a zero word (pointers to member functions, the
 * adjustment 0: leaf_00b100a0.cpp), at +0x8 to +0x58. The initializer copies each name from
 * its function's static and stores the functions (leaf_00b0ffe0.cpp to leaf_00b10d80.cpp);
 * only the names are written here. The array is destroyed by FUN_00b12520 (registered at
 * 0xb1236a), which releases each set's name from the last to the first. */
struct Guide00b10ec0; /* derived name */

struct GuideSet00b10ec0 { /* derived name */
    Name name;
    void (Guide00b10ec0::*unknown8)();
    void (Guide00b10ec0::*unknown18)();
    void (Guide00b10ec0::*unknown28)();
    void (Guide00b10ec0::*unknown38)();
    void (Guide00b10ec0::*unknown48)();
    void (Guide00b10ec0::*unknown58)();
};

// NONMATCHING: the initializer FUN_00b10ec0 again: the sets' functions are not written (round 896E)
// Round 1711E: each function's static is named by its address in the base (guards 0x5832820 to
// 0x58328e8, the names 0x58327b8 to 0x583281c, read from FUN_00b10ec0's bytes). The base has 26, not
// 23: the sets' Throw, Let and Put (entries 17 to 19) are their own statics at 0x5832808, 0x583280c
// and 0x5832810 (guards 0x58328c0, 0x58328c8, 0x58328d0; built at 0xb11ecc, 0xb11fb1, 0xb12068),
// apart from the list's three at 0x58327b8 to 0x58327c0: a static for each use, not for each name.
// Round 1717E: the three are written (setBasicThrow, setBasicLet, setBasicPut): 26 statics.
GuideSet00b10ec0 D_5831c40[] = {
    {guideSetOPMove()},
    {guideSetBasicMove()},
    {guideSetBasicCamera()},
    {guideSetBasicMoveOnLedgeHang()},
    {guideSetBasicMoveOnLedge()},
    {guideSetBasicMoveChain()},
    {guideSetGestureCallCondor()},
    {guideSetGestureAll()},
    {guideSetBasicGestureJump()},
    {guideSetATPushBox()},
    {guideSetATAttack()},
    {guideSetBasicApSpear()},
    {guideSetBasicPullSpear()},
    {guideSetBasicCatchObj()},
    {guideSetBasicPullObj()},
    {guideSetBasicPushPull()},
    {guideSetBasicPull()},
    {setBasicThrow()},
    {setBasicLet()},
    {setBasicPut()},
    {guideSetBasicReleaseLedge()},
    {guideSetBasicReleaseCondor()},
    {guideSetChangeSprayColor()},
};
