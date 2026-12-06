/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_block.h"

/* derived names: an owner made for one node, the node at +0xf8 (the
 * owners FUN_0052a540, FUN_00aec5d0 and FUN_00be81e0 keep in an array and
 * end one by one) */
struct NodeOwner00c05f70 : DeviceOwner583950 { /* derived name */
    Node583950 *node;                          /* +0xf8 */
};

/* derived names: the end of such an owner: its node made the list's
 * current one, the handler of the node's child at +0x58 run on the owner
 * with that child, and the owner's list released. */
void FUN_00c05f70(NodeOwner00c05f70 *self) /* derived name */
{
    Node583950 *node = self->node;
    self->select(node);
    self->dispatch(node->child58);
    FUN_00ebf3f0(self->cursor.list);
}
