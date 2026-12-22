/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7cb8.h"

/* slot 6 of 0x16c7cb8: with an object held at +0x28, every item its queue
 * gives up (FUN_0134d990, the held object read again for each) handed to
 * slot 7 with the argument; the item's reference dropped at the end */
// the item is read into a local before the call, so its load comes before the vtable's (the base's
// `mov rdx, [rbp-0x30]; mov rax, [rbx]`; a call's argument is evaluated after its callee is looked up)
void Object016c7cb8::slot6(void *argument)
{
    if (held28.get()) {
        Ref00503fb0<Object016a7620> item;
        while (FUN_0134d990(held28.get(), &item)) {
            Object016a7620 *message = item.get();
            slot7(argument, message);
        }
    }
}
