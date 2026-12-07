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
// NONMATCHING: in a mini with leaf_0139e0d0.cpp (currentHeapIndex) 124/147, 665 bytes for 665: the
// width converted before the size compares as the base (round 1614C); left: the height's copy for its
// conversion (`mov edi, edx`) scheduled after the compares into eax, and the simulation's zero stores
// in the members' order where the base stores +0x150 first, then the references, +0x158, +0x1c0, +0x248
// and +0x268, then the buffers (MemCpyOpt's memsets made at the scan's end: the references' stores in
// the scan's block in the base, a memset of their own in place here)
int Object016b54b8::slot10()
{
    if (unknown50)
        unknown50 = 0;
    const unsigned oldWidth = unknown54;
    const unsigned oldHeight = unknown58;
    const float columns = std::max(tessellation[0], 4.0f);
    const float rows = std::max(tessellation[1], 4.0f);
    const unsigned width = powerOfTwoAtLeast((unsigned)columns - 1);
    const unsigned height = powerOfTwoAtLeast((unsigned)rows - 1);
    const float columnsUsed = (float)width;
    const bool resized = width != oldWidth || height != oldHeight;
    tessellation[0] = columnsUsed;
    tessellation[1] = (float)height;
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
