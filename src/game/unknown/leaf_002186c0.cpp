/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

/* derived names: a property switch the registry at 0x57ca270 visits (the
 * script function "PropertySwitch_ReverseApply", leaf_001b5740.cpp): its
 * flags at +0x34 (bit 2: none reversed, bit 4: the empty name selects it),
 * the names that select it (+0x38) and the objects it applies (+0x58) */
struct Object002186c0 { /* derived name */
    u8 unknown0[0x34];
    u32 flags; /* +0x34 */                 /* derived name */
    Array05943280<Name> names; /* +0x38 */ /* derived name */
    u8 unknown50[0x8];
    Array05943280<Ref00503fb0<Object016b9108>> sources; /* +0x58 */ /* derived name */
};

/* derived name: made from a source of the type, for the object a name
 * names, with the made-objects counter (as FUN_00cb8ac0) */
void FUN_00cb8d50(const Type00503fb0 *type, int unknown1, Object016b9108 *object,
                  Object016b9108 *source, int serial, int unknown5,
                  int unknown6); /* derived name */

/* derived name: the visitor of "PropertySwitch_ReverseApply": a switch the
 * name selects (an empty name the switches with flag 4) and whose reversal
 * flag 2 is clear has each of its sources made again, through
 * FUN_00cb8d50, for the object the source's name at +0x10 names, when this
 * thread may use that object; returns 1 to go on. */
// NONMATCHING: 33/132 single-unit, 493 bytes as the base (two compiles; 51/131 in a mini with
// func_00cbb000.cpp): every block the base's; left: the name table's address kept in r14 across the
// loop (the base forms it again with `lea rcx` at each use), and the thread flag read in shape B
// (`movzx r14d, word [r15 + 0x16]` before the flag's address) where the base tests the object's
// byte first (`test byte [r15 + 0x16], 4; jne`, cookbook 1704 shape A) though the test is written
// in the condition.
int FUN_002186c0(Object002186c0 *self, const Name &name) /* derived name */
{
    const Name key(name);
    u32 selected;
    if (key.index == 0)
        selected = self->flags & 4;
    else
        selected = self->names.indexOf(key) >= 0;
    if (selected && !(self->flags & 2)) {
        for (const Ref00503fb0<Object016b9108> *it = self->sources.begin(),
                                               *last = self->sources.end();
             it != last; ++it) {
            const Ref00503fb0<Object016b9108> source(it->get());
            if (Object016b9108 *held = source.get()) {
                Object016b9108 *object =
                    static_cast<Object016b9108 *>(D_17ac870[held->name10.index].record18);
                if (object && ((object->flags16 & 4) || D_16dc098))
                    FUN_00cb8d50(held->type, 1, object, held, __sync_add_and_fetch(&D_5945a14, 1),
                                 1, 1);
            }
        }
    }
    return 1;
}
