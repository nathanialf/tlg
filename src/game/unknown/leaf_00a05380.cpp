/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: an object holding three counted references at +0x10,
 * +0x18 and +0x20 (called by FUN_00b02470); FUN_00a05f50 hands back the
 * object a reference should hold for a mode (its own when nothing changes) */
struct Holder00a05380 { /* derived name */
    u8 unknown0[0x10];
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    AtomicRef0045c470<Object016b9108> held20; /* +0x20 */
};

Object016b9108 *FUN_00a05f50(Object016b9108 *object, int mode); /* derived name */

/* derived name: each of the three references set to what FUN_00a05f50
 * makes of its object for the mode */
void FUN_00a05380(Holder00a05380 *holder, int mode)
{
    holder->held10.set(FUN_00a05f50(holder->held10.get(), mode));
    holder->held18.set(FUN_00a05f50(holder->held18.get(), mode));
    holder->held20.set(FUN_00a05f50(holder->held20.get(), mode));
}
