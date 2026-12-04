/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the object as FUN_013b77b0 sees it: an int at +0x30; the
 * rest is not traced */
struct Object013b77b0 : Object016b9108 { /* derived name */
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
};

/* derived name: what FUN_013b77b0 appends to: an array of references at
 * +0x198; the rest is not traced */
struct Collector013b77b0 { /* derived name */
    u8 unknown0[0x198];
    Array05943280<Ref00503fb0<Object013b77b0>> objects; /* +0x198 */
};

/* FUN_013b77b0: a reference to the object appended to the collector's
 * array (the append in line: its only call) when its int at +0x30 is not
 * 0; returns 1. Its callers are not traced. */
// NONMATCHING: 33/94 in the whole module, 338 bytes for the base's 354 (round 617C): the append's
// growth looks the block's owner up through the header's tag with a null default (`xor edi, edi;
// cmp edx, 0xa; jne` at 0x13b7842) where this build reads the owner at once (tlg_game_block.h's
// reallocateBlock against reallocateOwnedBlock: the open split).
int FUN_013b77b0(Object013b77b0 *object, Collector013b77b0 *collector) /* derived name */
{
    if (object->unknown30)
        collector->objects.push(Ref00503fb0<Object013b77b0>(object));
    return 1;
}
