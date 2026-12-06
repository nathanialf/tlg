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
    static const Name name("GuideSet_Basic_Throw", false);
    return name;
}

static const Name &guideSetBasicLet() /* derived name */
{
    static const Name name("GuideSet_Basic_Let", false);
    return name;
}

static const Name &guideSetBasicPut() /* derived name */
{
    static const Name name("GuideSet_Basic_Put", false);
    return name;
}

// NONMATCHING: the initializer FUN_00b10ec0 is not written beyond this list (round 850E)
Name D_5831c30[] = {guideSetBasicThrow(), guideSetBasicLet(), guideSetBasicPut(), Name()};
