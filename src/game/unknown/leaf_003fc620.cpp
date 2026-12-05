/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a96d0.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object05945a38.h"

/* derived names: the types of the six objects the constructor makes (the
 * record read for each, `mov rsi, [0x57d3a88]` at 0x3fbdc2 and on) */
extern Type00503fb0 *D_57d3a88; /* derived name: "PlayerAI_instruction"'s */
extern Type00503fb0 *D_57d4298; /* derived name */
extern Type00503fb0 *D_57d4660; /* derived name */
extern Type00503fb0 *D_57d3448; /* derived name */
extern Type00503fb0 *D_57d3790; /* derived name */
extern Type00503fb0 *D_57d2a80; /* derived name */

/* derived names: the constructor (FUN_003fbc60): Object016b2930's, the
 * members set, then the references made (the first named
 * "PlayerAI_instruction", the one at +0x598 the world's), the two names
 * "Attachable" and "AttachableOrnament" set, "Soldier" added to the array
 * at +0x628 and slot 9 run */
Object016a96d0::Object016a96d0(const Name &name) : Object016b2930(name), names5a8()
{
    instruction570.set(D_5945a38->object(Name("PlayerAI_instruction"), D_57d3a88));
    held578.set(FUN_00cbc5a0(D_5945a38, D_57d4298, Name(), 0));
    held580.set(FUN_00cbc5a0(D_5945a38, D_57d4660, Name(), 0));
    held588.set(FUN_00cbc5a0(D_5945a38, D_57d3448, Name(), 0));
    held590.set(FUN_00cbc5a0(D_5945a38, D_57d3790, Name(), 0));
    held598.set(D_57c9390->world38->keeper8f0->unknown430);
    held5a0.set(FUN_00cbc5a0(D_5945a38, D_57d2a80, Name(), 0));
    name620 = Name("Attachable", false);
    name624 = Name("AttachableOrnament", false);
    names628.push(Name("Soldier", false));
    reset();
}

/* derived name: the complete destructor: no body, the members released,
 * last first, then Object016b2930's destructor (`jmp 0xa8c1d0`).
 * FUN_003fcc20 is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016a96d0::~Object016a96d0() {}
