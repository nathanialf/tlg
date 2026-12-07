/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"

// NONMATCHING: FUN_01496920 47/69, 222 B of 222 (round 1353S: the data's words a u32, which also gave ClearDepthStencil's header), first difference at instruction 17; earlier (round 1106S, 32/69): the base loads the cursor (+0x70) before the end (+0x68) for the room check and keeps it in rcx.
/* derived name: slot 27 of JsComputeContext's vtable: the data's words and
 * the alignment's words and a two-word NOP packet reserved; the NOP's body
 * pads the data to its alignment (the marker 0x6875 with the alignment in
 * bits 12 to 15, as FUN_01303a20's label) and the data's address is returned */
u64 JsComputeContext::allocateVolatile(u32 sizeInBytes, u32 alignment)
{
    return reinterpret_cast<u64>(commands.allocateFromCommandBuffer(sizeInBytes, alignment));
}
