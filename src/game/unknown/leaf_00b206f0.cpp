/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016b54b8.h"

/* derived name: the least power of two not below v, 1 for 0 */
static inline unsigned powerOfTwoAtLeast(unsigned v) /* derived name */
{
    if (v == 0)
        return 1;
    v--;
    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    return v + 1;
}

/* derived names: CustomWaterModifier's slot 10 (vtable 0x16b54b8, kept by
 * 0x16b0788 and 0x16b0808): the modifier made inactive, the tessellation (at
 * least 4 cells each way) rounded to powers of two and kept as the grid's
 * sizes, the caustics made when they are on and either reference is empty;
 * an existing simulation brought up to date (rebuilt when a size changed),
 * else one made and, with cells, set up; active when it is ready */
// NONMATCHING: 665 bytes for 665, 121/147 in a mini (round 2730C). Left: the height's copy for its
// conversion (`mov edi, edx`, 0xb207a1), here behind the compares in eax; the order of the simulation's
// zero stores: the base has +0x150, the references, +0x158, +0x1c0, +0x248, +0x268, then the buffers
// (0xb20831 to 0xb208c2), here the references stand behind +0x248 and the buffers behind +0x158
int Object016b54b8::slot10()
{
    if (unknown50)
        unknown50 = 0;
    const unsigned oldWidth = unknown54;
    const unsigned oldHeight = unknown58;
    const float columns = std::max(tessellation.x, 4.0f);
    const float rows = std::max(tessellation.y, 4.0f);
    const unsigned width = powerOfTwoAtLeast((unsigned)columns - 1);
    const unsigned height = powerOfTwoAtLeast((unsigned)rows - 1);
    const float columnsUsed = (float)width;
    const bool resized = width != oldWidth || height != oldHeight;
    tessellation.x = columnsUsed;
    tessellation.y = (float)height;
    unknown54 = width;
    unknown58 = height;
    if ((unknown5c & 0x10) && (!unknownc0.held30.get() || !unknownc0.held38.get()))
        unknownc0.FUN_00b1fdb0();
    if (!simulation) {
        simulation = new Object01392d50;
        if (unknown54 * unknown58 != 0) {
            simulation->FUN_00b240a0(this, true);
            unknown50 = 1;
        }
    } else if (FUN_00b21c00(&simulation, this, resized)) {
        unknown50 = 1;
    }
    return unknown50;
}
