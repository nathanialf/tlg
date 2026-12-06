/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: two references another thread may replace, at +0x10 and
 * +0x20; the rest and the referenced class are not traced */
struct Object00a055f0 /* derived name */
{
    void swap(); /* derived name */

    u8 unknown0[0x10];
    AtomicRef0045c470<Object016b9108> unknown10; /* +0x10 */
    u8 unknown18[0x8];
    AtomicRef0045c470<Object016b9108> unknown20; /* +0x20 */
};

/* FUN_00a055f0 exchanges the two through a copy of the first, written
 * out: the second's address is formed after the copy (`mov rcx, [rdi+0x20];
 * lea rdx, [rdi+0x10]; lea r15, [rdi+0x20]`), where tlg_game_node.h's
 * exchange() forms both before it (FUN_01391cd0's body otherwise). */
void Object00a055f0::swap()
{
    AtomicRef0045c470<Object016b9108> held(unknown10);
    unknown10 = unknown20;
    unknown20 = held;
}
