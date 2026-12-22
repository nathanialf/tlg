/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8c00.h"

/* derived names: whether this object is the owner of the block its second
 * argument points to, as an int: the owner the table at 0x5943280 gives for
 * the index in the 16-byte header before the block when the header's tag is
 * 0xa, else null (compared too: the `jne` lands on the compare with rcx 0); a
 * null block is read at 0 (`cmove`). Slot 7 of the vtable at 0x16b8c00 (its
 * pointer at 0x16b8c48), the vtable of Object016b8c00 (leaf_00ca24c0.cpp). */
int FUN_00ca2510(const Object016b8c00 *self, const void *block) /* derived name */
{
    const BlockHeader05943280 *header =
        block ? static_cast<const BlockHeader05943280 *>(block) - 1 : 0;
    const Owner05943280 *owner = header->tag == 0xa ? D_5943280[header->owner].get() : 0;
    return self == owner;
}
