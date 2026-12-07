/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the object as FUN_013b73d0 sees it: flags at +0x24 and at
 * +0x238; the rest is not traced */
struct Object013b73d0 : Object016b9108 { /* derived name */
    u8 flags24;                          /* +0x24 */
    u8 unknown25[0x213];
    u8 flags238; /* +0x238 */
};

/* FUN_013b73d0: a reference to the object appended to the array (the
 * append in line: its only call) when bit 0 of its flags at +0x24 is set
 * and bit 1 of those at +0x238 is not; returns 1. Its callers are not
 * traced. */
// module-only (round 1274C): equal in a mini with func_00c14bc0.cpp (raiseReference, which the
// link inlines): the append is pushOwned(), its growth looking the block's owner up through the
// header's tag with a null default (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa; jne`)
int FUN_013b73d0(Object013b73d0 *object,
                 Array05943280<Ref00503fb0<Object013b73d0>> *objects) /* derived name */
{
    if ((object->flags24 & 1) && !(object->flags238 & 2))
        objects->pushOwned(Ref00503fb0<Object013b73d0>(object));
    return 1;
}
