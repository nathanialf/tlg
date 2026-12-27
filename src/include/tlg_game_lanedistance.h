/* src/include/tlg_game_lanedistance.h: how far one point is from another, for callers that hold the
 * lanes (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LANEDISTANCE_H
#define TLG_GAME_LANEDISTANCE_H

/* derived name (end_distance.cpp) */
float distanceBetweenPoints(float fromX, float fromY, float fromZ, float toX, float toY, float toZ);

#endif
