/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_drawcontext.h"
#include "tlg_libc.h"

/* derived names: the context and the surface ClearHtileSurface is given (by
 * FUN_01310920, twice), as far as it reads them: the surface's flag bit 5
 * of its byte at +0x7 */
struct Context0131cc50; /* derived name */

struct Surface0131cc50 /* derived name */
{
    u8 unknown0[7];
    u8 flags7; /* +0x7 */
};

void FUN_0131d690(Context0131cc50 *context, Surface0131cc50 *surface, u32 value); /* derived name */

/* ClearHtileSurface (the name from its assertion messages): a depth in 0..1
 * checked as the clear's minimum and maximum (two reports, one test), turned
 * into the 14-bit fixed point of the surface's HTILE word: with bit 5 of the
 * flags the minimum rounded down at bit 4 and the maximum rounded up at bit
 * 18, else the depth rounded down at bit 18; the surface cleared to it by
 * FUN_0131d690 */
// NONMATCHING: 71/87, size equal, two classes: before each second report
// the base reloads the depth's double from its slot first (`vmovsd xmm0,
// [rbp-0x30]` before the format's `lea`), the build last, before the call;
// and with bit 5 the base rounds down first into rdx and ORs the rounded-up
// part into it: written floor-part first that order holds with the two
// registers swapped, written as here the registers are the base's with the
// ceiling computed first (the two roundings as named locals, the minimum
// first, is the lead)
void ClearHtileSurface(Context0131cc50 *context, Surface0131cc50 *surface, float z)
{
    u32 value;
    if (surface->flags7 & 0x20) {
        GNM_ASSERT_MSG(DEVICE_CONTEXT_FILE, 287, z >= 0.0f && z <= 1.0f,
                       "minZ value of %f is not between 0 and 1", z);
        GNM_ASSERT_MSG(DEVICE_CONTEXT_FILE, 288, z >= 0.0f && z <= 1.0f,
                       "maxZ value of %f is not between 0 and 1", z);
        value = u32(ceilf(z * 16383.0f)) << 18 | (u32(floorf(z * 16383.0f)) << 4 & 0x3fff0);
    } else {
        GNM_ASSERT_MSG(DEVICE_CONTEXT_FILE, 297, z >= 0.0f && z <= 1.0f,
                       "minZ value of %f is not between 0 and 1", z);
        GNM_ASSERT_MSG(DEVICE_CONTEXT_FILE, 298, z >= 0.0f && z <= 1.0f,
                       "maxZ value of %f is not between 0 and 1", z);
        value = u32(floorf(z * 16383.0f)) << 18;
    }
    FUN_0131d690(context, surface, value);
}
