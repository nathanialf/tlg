/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_target013d02c0.h"
#include "tlg_types.h"

/* derived names: calls FUN_007a4c40 with the target at +0x8, the point, the
 * list and the count of the pair its second argument points to, and its
 * third and fourth arguments, as a tail call; slot 6 of the vtable at
 * 0x16d3798 (its pointer at 0x16d37d8); slot 6 of the vtable at 0x16d3c08 (its
 * pointer at 0x16d3c48); and 1 more pointers. Class and method unknown. */
struct Pair013d02c0 { /* derived name */
    const int *skipped;
    unsigned count; /* +0x8 */
};

struct Object013d02c0 { /* derived name */
    u8 unknown0[8];
    Target013d02c0 *unknown8;
};

bool FUN_013d02c0(Object013d02c0 *self, const Float4 *point, const Pair013d02c0 *pair, int *index,
                  int *end) /* derived name */
{
    return FUN_007a4c40(self->unknown8, point, pair->skipped, pair->count, index, end);
}
