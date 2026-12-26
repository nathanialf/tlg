#ifndef TLG_GAME_DISTANCE_H
#define TLG_GAME_DISTANCE_H

#include "tlg_game_vector.h"

/* derived name: the distance between two places, both taken by value
 * (point_distance.cpp) */
float pointDistance(Float4A from, Float4A to);

/* derived name: the product of two vectors' first three lanes, both taken by
 * value (point_distance.cpp) */
float dotProduct(Float4A a, Float4A b);

#endif
