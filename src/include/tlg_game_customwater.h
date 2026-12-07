/* src/include/tlg_game_customwater.h: the water modifiers registered as
 * "CustomWaterModifier" and "CustomWaterInteractionLayer" (game region;
 * docs/TARGETS.md). The class and field names are the registrations'
 * (FUN_008f61f0); the rest is derived. */
#ifndef TLG_GAME_CUSTOMWATER_H
#define TLG_GAME_CUSTOMWATER_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_vertexcluster.h"

/* derived names: one ripple handed to the simulation (FUN_00b21930 copies
 * it in under the simulation's lock), 0x24 bytes */
struct Ripple008f2f80 { /* derived name */

    /* every value taken before the first store (0x8f30c7 to 0x8f3104,
     * after the random phase's call) */
    Ripple008f2f80(float force_, float size_, float x_, float z_, float phase_, float inverse_,
                   float width_, float height_, float scale_)
        : force(force_), size(size_), x(x_), z(z_), phase(phase_), inverse(inverse_), width(width_),
          height(height_), scale(scale_)
    {
    }

    float force;   /* +0x0 */
    float size;    /* +0x4 */
    float x;       /* +0x8 */
    float z;       /* +0xc */
    float phase;   /* +0x10 */
    float inverse; /* +0x14 */
    float width;   /* +0x18 */
    float height;  /* +0x1c */
    float scale;   /* +0x20 */
};

/* derived names: the member at +0x108 of CustomWaterModifier: the
 * simulation, whose lock word is at +0x294 (FUN_00b21930) */
struct Simulation00b21930; /* derived name */

struct SimulationRef00b21930 { /* derived name */
    Simulation00b21930 *simulation;
};

/* a ripple added to the simulation under its lock (not written) */
void FUN_00b21930(SimulationRef00b21930 *self, const Ripple008f2f80 *ripple); /* derived name */

/* "CustomWaterModifier" (FUN_008f61f0 at 0x8f8168, size 0x110, parent
 * Modifier): the two ints at +0x54 and +0x58 are not registered (both
 * tested non-zero before a ripple is added) */
struct CustomWaterModifier : Modifier {
    int unknown54;                    /* +0x54 */
    int unknown58;                    /* +0x58 */
    u8 unknown5c[0xac];               /* +0x60 "tessellation" to +0xf8 the caustics */
    SimulationRef00b21930 simulation; /* +0x108: derived name */
};

/* "CustomWaterInteractionLayer" (FUN_008f61f0 at 0x8fa149, size 0x140,
 * parent CustomWaterModifier) */
struct CustomWaterInteractionLayer : CustomWaterModifier {
    u8 unknown110[0x28]; /* +0x110 "areaPosition" (kind 7), +0x130 "areaSize" (kind 5) */
    float applyForce;    /* +0x138 */
    u8 unknown13c[0x4];
};

static_assert(offsetof(CustomWaterModifier, simulation) == 0x108 &&
                  offsetof(CustomWaterInteractionLayer, applyForce) == 0x138 &&
                  sizeof(CustomWaterInteractionLayer) == 0x140,
              "CustomWaterInteractionLayer");

#endif
