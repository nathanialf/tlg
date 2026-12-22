/* src/include/tlg_game_playerinterest.h: the questions the player's states
 * ask about an interest object before it is approached (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PLAYERINTEREST_H
#define TLG_GAME_PLAYERINTEREST_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016a98a8.h"
#include "tlg_game_object016b85e0.h"

/* whether the interest may be used (leaf_00aba0f0.cpp) */
int FUN_00aba0f0(const Object016a96d0 *player, const Object00aabe40 *interest);
/* whether the interest is a helmet the player must leave (leaf_00aba730.cpp) */
int FUN_00aba730(const Object016a98a8 *sensor, const Object00aabe40 *interest);
/* the nodes a volume names whose interest the player may use with a button
 * (leaf_00aba730.cpp) */
void FUN_00aba840(Array05943280<Object016b85e0 *> *found, const Object016a96d0 *player,
                  const Object016a98a8 *sensor, const Name &volumeName, int button);

#endif
