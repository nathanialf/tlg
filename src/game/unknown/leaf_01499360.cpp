/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object05adaaa8.h"

/* derived names: the table at 0x1525560 of alignments, one int for each
 * index (nine: 64 seven times, 128, 256) */
static const int D_1525560[9] = {
#include "gen/D_1525560.inc"
};

/* derived name: an allocation from the device's volatile memory, its
 * alignment the table's at the index the second argument gives (unsigned:
 * zero-extended), a tail call. The context itself is not read. */
u64 JsDeviceContext::allocateVolatile(u32 size, unsigned alignment)
{
    int value = D_1525560[alignment];
    return D_5adaaa8->volatileMemory->AllocateInArc(size, value);
}
