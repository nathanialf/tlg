/* src/include/tlg_game_playerai2instruction.h: PlayerAi2Instruction (game
 * region; docs/TARGETS.md). The class and field names are the
 * registration's (facts). */
#ifndef TLG_GAME_PLAYERAI2INSTRUCTION_H
#define TLG_GAME_PLAYERAI2INSTRUCTION_H

#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* "PlayerAi2Instruction" (FUN_004080d0 registers it at 0x4128d0, the type
 * D_57d3a88, 0x800 bytes): "basePos" at +0x60, a vector (copied with
 * aligned vector moves by PointingCamera's FUN_00691620); the other
 * fields are not traced. PlayerAi2Ext holds one at +0x570 (its
 * registered "PlayerAi2Instruction"), which PointingCamera keeps at +0x528. */
class PlayerAi2Instruction : public Object016b9108
{
    u8 unknown24[0x3c];

  public:
    Float4A basePos; /* +0x60 */
    u8 unknown70[0x40];
    Float4A pointingPos; /* +0xb0 */
    u8 unknownc0[0x10];
    Float4A unknownd0; /* +0xd0: the same function's (0x69a357) */
};

static_assert(__builtin_offsetof(PlayerAi2Instruction, basePos) == 0x60,
              "PlayerAi2Instruction's registered offset");

#endif
