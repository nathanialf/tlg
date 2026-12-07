/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: fills a holder's counted reference (+0x8) with a copy of a
 * source object, then lowers the holder's int at +0x18 by one. With no
 * source, or with the flag 2 at +0x2c of the source's type set, the
 * reference is emptied; else FUN_00cb8ac0 makes the copy from the type, 1,
 * the source and the next value of the counter D_5945a14 (`lock xadd; inc
 * ecx`), as leaf_00811730.cpp makes its own. */
struct Holder008a9440 { /* derived name */
    u8 unknown0[0x8];
    AtomicRef0045c470<Object016b9108> reference; /* +0x8 */
    u8 unknown10[0x8];
    int pending; /* +0x18 */
};

extern int D_5945a14; /* derived name: a counter of the objects made */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

void FUN_008a9440(Object016b9108 *source, Holder008a9440 *holder) /* derived name */
{
    Object016b9108 *made = 0;
    if (source) {
        const Type00503fb0 *type = source->type;
        if (!(type->flags & 2))
            made = FUN_00cb8ac0(type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    }
    holder->reference.set(made);
    __sync_fetch_and_sub(&holder->pending, 1);
}
