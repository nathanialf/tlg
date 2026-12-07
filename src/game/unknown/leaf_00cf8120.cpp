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
/* The object is kept in a register across the call and the null object given a
 * call of its own (0xcf81da) because the link sees FUN_00ce2470's body and knows
 * it does not write the reference: equal in a module with leaf_00ce2470.cpp. */
void FUN_00cf8120(Object016b9108 *object) /* derived name */
{
    FUN_00ce2470(D_5938c40->collector,
                 Ref00503fb0<Node00ce2470>(static_cast<Node00ce2470 *>(object)));
}
