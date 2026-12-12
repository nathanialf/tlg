/* src/include/tlg_game_curve01463d70.h: the twelve-point line FUN_0119aa00
 * keeps on its stack and walks from its seventh point (game region;
 * docs/TARGETS.md). Every name here is derived; only the member FUN_01463d70
 * reads is modelled. */
#ifndef TLG_GAME_CURVE01463D70_H
#define TLG_GAME_CURVE01463D70_H

#include "tlg_types.h"
#include "tlg_math.h"

class Curve01463d70 /* derived name */
{
  public:
    /* the point `distance` along the line from point 6, measured on the
     * ground (x and z): toward point 0 for a positive distance, toward point
     * 11 for the others; returns the index of the segment's far point (the
     * end's own index past the last segment) */
    int FUN_01463d70(float distance, Float4A *out) const;

  private:
    u8 unknown0[0xc0];
    const Float4A *points; /* +0xc0: twelve points */
};

#endif
