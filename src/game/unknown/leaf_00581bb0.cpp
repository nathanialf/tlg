/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: the value a node of the walk keeps in the lists FUN_00581bb0
 * copies between, 0x148 bytes: copied member by member (the first 16 bytes
 * and the last 32 each in one move, the names and the arrays of names by
 * their assignments) */
struct Record00581bb0 { /* derived name */
    float unknown0[4];
    Name name10;                    /* +0x10 */
    Name name14;                    /* +0x14 */
    void *unknown18;                /* +0x18 */
    Array05943280<Name> names20[9]; /* +0x20 */
    Array05943280<Name> namesF8;    /* +0xf8 */
    Array05943280<Name> names110;   /* +0x110 */
    u8 unknown128[0x20];            /* +0x128 */
};

/* derived names: a handler (its table not traced): the node made the
 * current one of both of the owner's lists; when it has a value in each,
 * the second list's state byte takes the first's, the second's value takes
 * the first's and the node's child is dispatched. Returns 0. Handler
 * unknown. FUN_005839e0 is the same without the value and the child. */
int FUN_00581bb0(FrameOwner583950 *self, Node583950 *node)
{
    char *from = self->cursor.select(node) ? self->cursor.value() : 0;
    char *to = self->cursor190.select(node) ? self->cursor190.value() : 0;
    if (from && to) {
        const u8 *state = self->selectState(node);
        *self->cursor190.selectState(node) = state ? *state : 0;
        *reinterpret_cast<Record00581bb0 *>(to) = *reinterpret_cast<const Record00581bb0 *>(from);
        self->dispatch(node->child);
    }
    return 0;
}
