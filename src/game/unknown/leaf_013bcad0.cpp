/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the object as FUN_013bcad0 sees it: an int at +0x30
 * tested non-zero; the rest is not traced */
struct Object013bcad0 : Object016b9108 { /* derived name */
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
};

/* FUN_013bcad0: a reference to the object appended to the array (the
 * append in line) when its int at +0x30 is set; returns 1. Its address is
 * handed to FUN_00cb8790 by FUN_00d37e50 (twice) and FUN_00d8f350, with
 * the type of the objects walked, as FUN_013b7280 and FUN_013b7530 are. */
// module-only (round 1274C): equal in a mini with func_00c14bc0.cpp (raiseReference, which the
// link inlines): the append is pushOwned(), its growth looking the block's owner up through the
// header's tag with a null default (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa; jne`)
int FUN_013bcad0(Object013bcad0 *object,
                 Array05943280<Ref00503fb0<Object013bcad0>> *objects) /* derived name */
{
    if (object->unknown30)
        objects->pushOwned(Ref00503fb0<Object013bcad0>(object));
    return 1;
}
