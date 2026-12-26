/* src/include/tlg_game_step007755e0.h: a character's step (game region; docs/TARGETS.md): the record's constructor, which reads the
 * character. The record itself stands beside the slots that are handed it, in tlg_game_object00774560.h. Every name here is derived. */
#ifndef TLG_GAME_STEP007755E0_H
#define TLG_GAME_STEP007755E0_H

#include "tlg_game_object00774560.h"
#include "tlg_game_object016ac7c8.h"

inline Pose0077bac0::Pose0077bac0(Object016ac7c8 *character, float elapsed)
    : Start00774760(character, elapsed)
{
    rotation.xyzw = character->unknown14d0.unknown280;
    position = character->unknown14d0.unknown290;
    ground = 0;
    result1a0 = character->result1b20;
    posDelta = character->posDelta;
    rotDelta = character->rotDelta;
}

#endif
