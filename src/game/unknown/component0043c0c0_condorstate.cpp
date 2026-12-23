/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component0043c0c0.h"

/* the state (+0x48 of the part) to go to: in the modes other than 7 only 3, once the time at +0x2c
 * is above 4. The base holds it at no address: its link took it in line in FUN_00463a90
 * (0x464895 to 0x46499b), its one caller, whose unit had compiled a call: the part's state and the
 * far limit are read again behind it (0x46489c, 0x464a09) */
int Component0043c0c0::nextCondorState(const Part016a9a38_388 *part,
                                       bool noticed) const /* derived name */
{
    const int state = part->unknown48;
    const State00abf750 *mode = modes->mode;
    if (!mode || mode->kind != 7)
        return part->unknown2c > 4.0f ? 3 : 0;
    if (unknown368 == 9)
        return 0;
    if (part->unknown2c > 4.0f)
        return 3;
    if (unknown499)
        return 1;
    if (state390 && state390->unknown3a)
        return 1;
    if (unknown368 != 10 && noticed)
        return 1;
    switch (state) {
    case 3:
        return 0;
    case 1:
        if (part->unknown24 < 0.0f || part->unknown50 > 8.0f)
            return 0;
        return 1;
    case 0:
        if (part->unknown24 > 4.0f)
            return 1;
        return part->unknown28 <= 7.0f ? 0 : 2;
    default:
        return part->unknown28 > 2.0f ? state : 0;
    }
}
