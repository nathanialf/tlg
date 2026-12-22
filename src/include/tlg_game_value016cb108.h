/* src/include/tlg_game_value016cb108.h: the constructors of a name table
 * entry's value (tlg_game_parameters01358c30.h), apart from the class because
 * they copy the unit's VECTOR_W, one of the constants tlg_game_vector.h
 * gives each file that includes it (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_VALUE016CB108_H
#define TLG_GAME_VALUE016CB108_H

#include "tlg_game_parameters01358c30.h"
#include "tlg_game_vector.h"

/* derived names: an S32 value, the other kinds' members at their defaults,
 * as in each constructor here. The members are assigned in turn: VECTOR_W is
 * read whole, its two halves split into the four lanes, before any lane is
 * stored (0x57ca3d), and FUN_005b2010's 434 entries read it again only every
 * seventh entry, which a lane by lane copy into the member does not give. */
inline Value016cb108::Value016cb108(int value)
{
    vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    rotation = VECTOR_W;
    f32 = 0.0f;
    s32 = value;
    boolean = 0;
}

/* derived name: an F32 value (1.0f, 0.5f: FUN_005b2010) */
inline Value016cb108::Value016cb108(float value)
{
    vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    rotation = VECTOR_W;
    f32 = value;
    s32 = 0;
    boolean = 0;
}

/* derived name: a Bool value, kept as a word (`mov dword [0x5808e58], 1` at
 * 0x5c07f6) */
inline Value016cb108::Value016cb108(bool value)
{
    vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    rotation = VECTOR_W;
    f32 = 0.0f;
    s32 = 0;
    boolean = value;
}

/* derived name: no value given: every kind's default, what the one Vector4
 * entry read holds (0x5b5269) */
inline Value016cb108::Value016cb108()
{
    vector = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    rotation = VECTOR_W;
    f32 = 0.0f;
    s32 = 0;
    boolean = 0;
}

#endif
