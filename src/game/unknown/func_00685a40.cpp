/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_jointpoint.h"
#include "tlg_game_name.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ac218.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00685a40 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, each
 * registered with Name's destructor (0x1331800), then a list of 3 names,
 * destroyed by the array destructor the compiler writes for it (0x685cd0),
 * in this order. The name at 0x58136b8 is read by FUN_0060dae0 and
 * FUN_00681b50; the list is read by
 * FUN_006854d0. */

extern const char D_158c94e[13];
extern const char D_15ca12f[10];
extern const char D_15ca367[8];
extern const char D_15ca7dc[12];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5813f40(D_15cb5dd, false);
Name D_5813f44(D_15cb5e6, false);
Name D_58136b8(D_158c94e);

static Name D_5813e30[] = {Name(D_15ca7dc), Name(D_15ca367), Name(D_15ca12f)};

/* FUN_006854d0: a step of a camera volume (tlg_game_object016ac218.h): its
 * life counted down, the times it was entered counted, and the ratio it is
 * used with made of its own: whole or none with bit 3 of the volume's flags,
 * none while its script's answer is awaited, and with bit 7 of validFlags
 * scaled by how far the creature's three joints of D_5813e30 are in it */
// NONMATCHING: 947 bytes for 865, 4 of 193 instructions equal in place, the lengths apart from the joints on (linked mini, round
// 2948D, r704). Left: the operands of the maximum at 0x6855e5, and the greatest of the three joints, which the base
// keeps as a value (vmaxss) and this text picks by address.
void Object016ac218::FUN_006854d0()
{
    previousRatio = refRatio;
    if (timer > 0.0f) {
        timer -= D_5938c40->unknown19c;
        if (timer < 0.0f) {
            slot36(1);
            ratio = 0.0f;
        }
    } else if ((validFlags & 2) && ratio > 0.0f) {
        timer = lifetime;
    }
    if (enterCt) {
        if (ratio > 0.0f && previousRatio == 0.0f) {
            ++ct;
        } else if (ratio == 0.0f && previousRatio > 0.0f && ct >= enterCt) {
            slot36(1);
            ratio = 0.0f;
        }
    }
    const bool used = ratio > 0.0f;
    if (used)
        validTimer = std::max(validTimer - D_5938c40->unknown19c, 0.0f);
    else
        validTimer = 0.0f;
    refRatio = ratio;
    if (unknown4f8 & 8) {
        if (ratio != 1.0f && previousRatio != 1.0f)
            refRatio = 0.0f;
        else if (ratio > 0.0f)
            refRatio = 1.0f;
    }
    if (!used)
        return;
    if (validTimer == 0.0f && name5a4.index && !enableFuncResult &&
        (!(validFlags & 0x10) || previousRatio <= 0.0f))
        refRatio = 0.0f;
    if (validFlags & 0x80) {
        Cameras057c9390 *cameras = D_57c9390->cameras40;
        if (cameras && cameras->objects1e8[1]) {
            float most = 0.0f;
            for (int i = 0; i < 3; ++i)
                most = std::max(Object016aed28::slot45(jointPoint(cameras, 1, D_5813e30[i])), most);
            refRatio *= most;
        } else {
            refRatio = 0.0f;
        }
    }
}
