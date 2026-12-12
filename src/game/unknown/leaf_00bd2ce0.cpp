/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_defines00bd31e0.h"

/* the base's own strings: the options' names */
extern const char D_15b5e3d[5];
extern const char D_15b0612[11];
extern const char D_15b061d[11];
extern const char D_15b5e4d[4];
extern const char D_15b0628[13];
extern const char D_15b0635[6];
extern const char D_15b063b[12];
extern const char D_15b0647[8];
extern const char D_15b064f[14];

/* derived names: the definitions of the post effects' options set in the
 * flags (SSAO, SCATTERING, FOG_VOLUME, SSR, LIGHT_VOLUME, BLOOM,
 * CAMERA_BLUR, TMSRGBL, TWO_PASS_POST), each defined as D_15b303f */
void FUN_00bd2ce0(Defines00bd31e0 *defines, u32 flags) /* derived name */
{
    if (flags & 1)
        defines->add(D_15b5e3d, D_15b303f);
    if (flags & 2)
        defines->add(D_15b0612, D_15b303f);
    if (flags & 4)
        defines->add(D_15b061d, D_15b303f);
    if (flags & 8)
        defines->add(D_15b5e4d, D_15b303f);
    if (flags & 0x10)
        defines->add(D_15b0628, D_15b303f);
    if (flags & 0x20)
        defines->add(D_15b0635, D_15b303f);
    if (flags & 0x40)
        defines->add(D_15b063b, D_15b303f);
    if (flags & 0x80)
        defines->add(D_15b0647, D_15b303f);
    if (flags & 0x100)
        defines->add(D_15b064f, D_15b303f);
}
