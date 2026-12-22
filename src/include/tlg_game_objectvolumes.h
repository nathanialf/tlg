/* src/include/tlg_game_objectvolumes.h: the object volumes of the
 * GameCamera (game region; docs/TARGETS.md). Every name here is derived but
 * the classes' registered ones. */
#ifndef TLG_GAME_OBJECTVOLUMES_H
#define TLG_GAME_OBJECTVOLUMES_H

#include "tlg_game_gamecamera.h"
#include "tlg_game_object0135f9e0.h"
#include "tlg_game_object016ac3a8.h"

/* derived name: the camera's list ("ObjectArray") of GcObjectVolume */
static inline Object0135f9e0 *volumesOf(const GameCamera *camera)
{
    return static_cast<Object0135f9e0 *>(camera->reference2188.get());
}

/* derived name: a list's volume at an index */
static inline Object016ac3a8 *volumeAt(const Object0135f9e0 *volumes, int index)
{
    return static_cast<Object016ac3a8 *>(volumes->objects.at(index).get());
}

/* derived names (leaf_0063dae0.cpp): each of the camera's volumes that
 * belongs to the root of the object's model made a child of the joint it
 * names, 1; 0 when there is no model, no root or no list */
int FUN_0063dae0(GameCamera *camera, Object016b9108 *object);

/* derived names (leaf_0063dae0.cpp): the camera's list replaced, each volume
 * made a child of its joint. Called by FUN_00618dc0 (0x618f96) */
void FUN_0063d780(GameCamera *camera, Object0135f9e0 *volumes);

#endif
