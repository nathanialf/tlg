/* src/include/tlg_game_value016cb108.h: the constructor of a name table
 * entry's value (tlg_game_parameters01358c30.h), apart from the class because
 * it copies the unit's VECTOR_W, one of the constants tlg_game_vector.h
 * gives each file that includes it (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_VALUE016CB108_H
#define TLG_GAME_VALUE016CB108_H

#include "tlg_game_parameters01358c30.h"
#include "tlg_game_vector.h"

/* derived name: an S32 value, the other kinds' members at their defaults
 * (0x57ca3d: the two halves of VECTOR_W split into its four lanes) */
inline Value016cb108::Value016cb108(int value)
    : vector(0.0f, 0.0f, 0.0f, 0.0f), rotation(VECTOR_W), f32(0.0f), s32(value), boolean(0)
{
}

#endif
