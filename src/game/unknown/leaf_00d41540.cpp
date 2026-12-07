/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the object as FUN_00d41540 sees it: flags at +0x24 and an
 * int at +0x23c; the rest is not traced */
struct Object00d41540 : Object016b9108 { /* derived name */
    u8 flags24;                          /* +0x24 */
    u8 unknown25[0x217];
    int unknown23c; /* +0x23c */
};

/* FUN_00d41540: a reference to the object appended to the array (the
 * append in line: its only call) when its int at +0x23c is not 0 and bit 0
 * of its flags at +0x24 is set; returns 1. Its callers are not traced. */
// module-only (round 1274C): equal in a mini with func_00c14bc0.cpp (raiseReference, which the
// link inlines): the append is pushOwned(), its growth looking the block's owner up through the
// header's tag with a null default (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa; jne`)
int FUN_00d41540(Object00d41540 *object,
                 Array05943280<Ref00503fb0<Object00d41540>> *objects) /* derived name */
{
    if (object->unknown23c && (object->flags24 & 1))
        objects->pushOwned(Ref00503fb0<Object00d41540>(object));
    return 1;
}
