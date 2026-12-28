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

/* derived name: slot 9 (FUN_003fcc60): the base's reset, then the fields
 * and the names cleared, the instruction restarted, the made objects'
 * fields set back and their references emptied, and the world's object's
 * slot 5 run (a tail call) */
void Object016a96d0::reset()
{
    Object016b2930::reset();
    virtualPadDir = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    names530.clear(0);
    unknown548 = 0;
    unknown550 = 0;
    unknown558 = 0;
    name55c = Name();
    unknown560 = 0;
    unknown568 = 0;
    unknown640 = 0;
    unknown644 = 0;
    name648.release();
    instruction570.get()->restart();
    Object016a9870 *params = held578.get();
    params->stamina.CurVal = 1.0f;
    params->stamina.AddVal = 0.0f;
    params->stamina.unknown10 = 0.0f;
    Value016a96d0_580 *value580 = held580.get();
    value580->unknown24 = 0;
    value580->unknown28 = 0;
    value580->name2c.release();
    value580->vector30 = Float4(0.0f, 1.0f, 1.0f, 1.0f);
    Value016a96d0_590 *value590 = held590.get();
    value590->unknown70 = 0;
    value590->heldc8.clear();
    value590->unknown100 = 0;
    value590->held108.clear();
    value590->unknown110 = 50.0f;
    value590->unknown114 = 0;
    value590->unknown118 = 0;
    held598.get()->slot5();
}
