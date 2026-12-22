/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_clamp.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016c18c8.h"
#include "tlg_game_object016d4d28.h" /* offsetFrom, underParent */
#include "tlg_game_placeframe.h"

/* FUN_0144bdb0: the frame at +0xa0 taken into its parent's space, its x
 * axis turned part of the way toward the opposite of the context's
 * direction (up to 0.65, by the rate over 0.7 and what the blend leaves),
 * then placed by the parent again */
// NONMATCHING: 161/164, 899 bytes for 899 (round 2182C). Left: one register in three instructions, the
// placed rotation's address in r12 at 0x144bff6, 0x144c006 and 0x144c04f, here in r14
void Track016d6298::FUN_0144bdb0(const Frame016c1128 &parent, float rate, float blend)
{
    const float share = clampTo(rate / 0.7f, 0.0f, 1.0f) * (1.0f - blend);
    Frame016c1128 local = underParent(offsetFrom(framea0, parent), parent);
    const float lean = share * 0.65f;
    {
        const Float4A axis = axisX(local.unknown10.xyzw);
        const Float4A &away = context->unknown50;
        Float4A turn;
        FUN_01401f60(&turn, &axis, Float4(-away.x, -away.y, -away.z, away.w));
        Float4A scaled;
        FUN_013f33a0(&scaled, &turn, lean);
        turn = scaled;
        FUN_013cf1d0(&local.unknown10.xyzw, turn);
    }
    place(framea0, parent, local);
}
