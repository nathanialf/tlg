/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived name: how many references the tables of FUN_0094ca00's objects
 * hold (FUN_0094a290 and FUN_0094d230 call it; not traced) */
extern unsigned D_5821080;

/* derived names: an object whose table of counted references is at +0x28.
 * The rest is not traced. */
struct Table0094ca00 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<AtomicRef0045c470<Object016b9108>> items28; /* +0x28 */
};

/* derived names: the table closed up: each empty reference takes the next
 * one that holds an object, which is then emptied; the count becomes the
 * number of references that hold one */
// NONMATCHING: 37/150, 565 bytes for 565: the copy's first exchange alone (`cmove rax, r10; jmp` for
// the base's `sete al; je; test al, al; jne`, cookbook 17700). Equal in a probe whose reference
// assigns through compareAndSwap64 and compares integers, as AtomicRef0045c470::set does since
// round 918B: operator= in tlg_game_node.h is to take the same form (not changed in round 928B).
void FUN_0094ca00(Table0094ca00 *self) /* derived name */
{
    int kept = 0;
    for (unsigned i = 0; i < D_5821080; ++i) {
        if (self->items28.at(i).get()) {
            ++kept;
            continue;
        }
        for (unsigned j = i + 1; j < D_5821080; ++j) {
            if (self->items28.at(j).get()) {
                self->items28.at(i) = self->items28.at(j);
                self->items28.at(j).clear();
                ++kept;
                break;
            }
        }
    }
    D_5821080 = kept;
}
