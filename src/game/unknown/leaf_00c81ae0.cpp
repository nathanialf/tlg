/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1608.h"

/* derived names: the constructor of Object016d1608, called out of line by
 * its creator FUN_00c81980: the base built from the name, the vptr, the
 * names cleared and the vector set, then each joint's name taken from a
 * name made once (a function-local static, the table copying the string)
 * with its factor after it. */
Object016d1608::Object016d1608(const Name &name) : Object016b9108(name)
{
    unknown40 = _mm_set_ss(0.5f);
    unknown24 = 1;
    unknown28 = 0.6f;
    unknown2c = 1.0f;
    unknown30 = 0;
    static Name D_593a8f8("jt_Spine2", false);
    joints[0] = D_593a8f8;
    factors[0] = 1.3f;
    static Name D_593a908("jt_Neck", false);
    joints[1] = D_593a908;
    factors[1] = 1.5f;
    static Name D_593a918("jt_Neck4", false);
    joints[2] = D_593a918;
    factors[2] = 1.4f;
    static Name D_593a928("jt_Slip_Pelvis", false);
    joints[3] = D_593a928;
    factors[3] = 1.2f;
}
