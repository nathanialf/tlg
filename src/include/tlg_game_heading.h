/* src/include/tlg_game_heading.h: directions on the ground, a Float4's x and z
 * (game region; docs/TARGETS.md). Every name here is derived; the "XZ" is a
 * script function's, "Ai2GetNormalizeXZ". They are functions of a file of
 * their own (heading.cpp), held in line by the link at every use seen: at the
 * unit stage a caller only stores its operands for the call (an axis copied as
 * integers, 0x2ee633; the scale not factored out of a caller's sum, 0x2ee55f,
 * where Reassociate runs at the unit stage alone). */
#ifndef TLG_GAME_HEADING_H
#define TLG_GAME_HEADING_H

#include "tlg_math.h"

/* x and z made of unit length together, zero when they have none */
void normalizeXZ(Float4 &v); /* derived name */

/* the angle in degrees between two directions of unit length in x and z */
float degreesBetweenXZ(const Float4 &a, const Float4 &b); /* derived name */

/* the same of all three lanes: FUN_0034c480 (0x34c708 to 0x34c768) and func_0045f8f0.cpp's three uses. At the link too:
 * FUN_0043c7b0 tests a flag again behind it (0x43ff68) that the link would know had the unit put the body in line */
float degreesBetweenXYZ(const Float4A &a, const Float4A &b); /* derived name */

#endif
