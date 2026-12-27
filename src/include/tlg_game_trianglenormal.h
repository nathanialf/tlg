/* src/include/tlg_game_trianglenormal.h: the plane of a triangle (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_TRIANGLENORMAL_H
#define TLG_GAME_TRIANGLENORMAL_H

#include "tlg_game_array01368c90.h"
#include "tlg_math.h"

/* derived name: the plane of the triangle a, b, c: its unit normal, zero for one without area, and in w its
 * distance. The base holds its body in line at four sites: FUN_0021e410 (0x21e541 to 0x21e624) and
 * FUN_013398d0 (0x133a96b to 0x133aa4e, and one for each triangle of a pair, from 0x133b73e and 0x133b837,
 * their distances at 0x133b98a to 0x133b9bb). That it is a function of a file of its own, taken in line at the
 * link, is inferred: at each site the points' last lanes had a use beside their copies until then (0x21e521:
 * eight floats in one move, where a lane that is only copied is an int). The points by value: the third is not
 * one move (0x21e527 to 0x21e53c), and the edges are made in them (triangle_normal.cpp).
 * Its normal is scaled by the vector's normalize() */
Vector01063ac0 trianglePlane(Float4Data a, Float4Data b, Float4Data c);

/* a corner added to a point in place, the point's last lane kept. A triangle's middle is its first corner with the
 * other two added so, one behind the other, at two sites: FUN_00208ba0 (0x209087 to 0x2090cf) and FUN_0021d210
 * (0x21d3c8 on). That it is a function of a file of its own, taken in line at the link, is inferred from the first:
 * the first corner's lanes are loaded and the second's added to them, where a unit that sees the whole sum adds
 * the first to the second. Which file is not known: it stands beside the triangle's plane */
Float4A &operator+=(Float4A &sum, const Vector01063ac0 &by);

/* derived name: a record's direction as it is, or turned about, its w kept (0xa69cc6 to 0xa69cfc, 0xa69d2b to
 * 0xa69d71, 0xa6a4b3 to 0xa6a4e6 and 0xa6a517 to 0xa6a53b in FUN_00a698e0; 0xa71914 to 0xa7195b and 0xa7196c to
 * 0xa719b8 in FUN_00a710f0). That it is a function of another file than FUN_00a698e0, taken in line at the link, is
 * inferred: its lanes are joined as integers. Which file is not known: it stands beside the sum above */
Float4A towards(const Float4Data &direction, bool asItIs);

#endif
