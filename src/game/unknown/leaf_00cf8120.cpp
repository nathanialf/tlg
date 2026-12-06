/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collector00ce2470.h"

/* derived names: the global record as far as this file reads it: the
 * collector at +0xb0 (the object tlg_game_object01388080.h knows as the
 * command queue) */
struct Record00cf8120 { /* derived name */
    u8 unknown0[0xb0];
    Collector00ce2470 *collector; /* +0xb0 */
};

extern Record00cf8120 *D_5938c40;

/* derived name: the object, held by a reference of its own for the call, is
 * handed to the global record's collector (FUN_00ce2470); FUN_00a05e80
 * passes each object it makes. The collector is read before the reference
 * is made (`mov rdi, [rax + 0xb0]` at 0xcf8148, the count raised after). */
// NONMATCHING: a MODULE-ONLY shape, not measured in the module. Single-unit (220 bytes for 231) the reference is
// read again after the call; the base keeps the object in r15 across it and gives the null object a call of its
// own (0xcf81da): the link knows FUN_00ce2470 does not write its argument. In a probe unit with that function's
// body (265 bytes) the start is the base's to the call; the unit stage there also learns the argument is not
// kept, so the two last calls become tail calls and the count is tested through rbx, where the base has plain
// calls and `cmp dword [r15 + 8]` (0xcf817b): what a unit that sees only the declaration should give.
void FUN_00cf8120(Object016b9108 *object) /* derived name */
{
    FUN_00ce2470(D_5938c40->collector,
                 Ref00503fb0<Node00ce2470>(static_cast<Node00ce2470 *>(object)));
}
