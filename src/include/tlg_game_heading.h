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

/* the square of the length by x and z. That it is a function is inferred:
 * FUN_0041c7c0 adds the square of x to that of z (0x41e9dc), the order
 * normalizeXZ() gives (0x41df20), where a sum written in the unit has x first;
 * the sum is kept over the angle's calls (0x41e9e8) */
float lengthSquaredXZ(const Float4 &v); /* derived name */

/* a direction laid level: x and z made of unit length together, y zero, its
 * own w kept. That it is a function is inferred: FUN_0041c7c0 takes the w out
 * beside x and z ahead of the test of the length (0x41eeb2) and stores the
 * four lanes one by one behind it (0x41ef16 to 0x41ef30) */
Float4A levelDirection(const Float4A &v); /* derived name */

/* the angle in degrees between two directions of unit length, by all three
 * lanes: of level ones too, whose y is zero (0x2ee6a9 to 0x2ee6b1, 0x41dfb9 to
 * 0x41dfd4, 0x41ea35 to 0x41ea3f). The axis measured from is the first */
float degreesBetweenXYZ(const Float4 &a, const Float4 &b); /* derived name */

/* the same of two aligned ones: FUN_0034c480 (0x34c708 to 0x34c768) and func_0045f8f0.cpp's three uses. At the link too:
 * FUN_0043c7b0 tests a flag again behind it (0x43ff68) that the link would know had the unit put the body in line */
float degreesBetweenXYZ(const Float4A &a, const Float4A &b); /* derived name */

/* the product of two directions by their three lanes. That it is a function of a file of its own is INFERRED from one
 * site: the walk that takes three such products is still a loop behind its unit's unrollers (0x1117b70 to 0x1117c9b in
 * FUN_01114f30), which a product in line in that unit is not */
float dotProductXYZ(const Float4A &a, const Float4A &b); /* derived name */

/* derived name: the same over the ground, x and z alone (0x79e62b to 0x79e651 in FUN_0079e430; the same two
 * lanes at 0x4d8451 to 0x4d846b in FUN_004d3fc0 and 0x1028081 to 0x102809f in FUN_01027740) */
float dotProductXZ(const Float4A &a, const Float4A &b);

#endif
