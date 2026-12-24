/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object013d6840.h"

/* derived names: the complete destructor of Object013d6840
 * (tlg_game_object013d6840.h): it stores the vtable and releases the block
 * the pointer at +0x18 holds. The destructor is the class's key function, so
 * this file emits the vtable; the deleting one is the compiler's. */
Object013d6840::~Object013d6840() {}

/* setSize() and not resize(): inferred from the copies of this function in
 * line at 0x13d3c23, 0x13d49cb and 0x13dcb0b, whose growth has no test of the
 * block's tag (ownerOfBlock(), tlg_game_block.h) */
void Object013d6840::reset()
{
    values18.setSize(72);
    for (unsigned i = 0; i < values18.size(); ++i)
        values18[i] = 0;
}
