/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_581fa40; /* derived name: the water target's class (leaf_008f3510.cpp) */
extern Type00503fb0 *D_5948180; /* derived name: the renderable's class */

class Renderable008f3650; /* derived name */

/* derived names: the water target as its script functions see it: slot 5
 * takes the renderable it draws with, by a counted reference passed by
 * value (the caller makes and releases the copy: `lea rsi, [rbp-0x80];
 * call [rax+0x28]` at 0x8f377f) */
class WaterTarget008f3650 : public Object016b9108 /* derived name */
{
  public:
    virtual void setRenderable(Ref00503fb0<Renderable008f3650> renderable); /* derived name */
};

/* derived names: the renderable: the water target it belongs to held at
 * +0x98 by an atomic reference (the exchange at 0x8f3810) */
class Renderable008f3650 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x74];
    AtomicRef0045c470<WaterTarget008f3650> waterTarget; /* +0x98 */
};

/* the script C function "CustomWaterTarget_SetupRenderable" (registered at
 * 0x9007c1 with its usage "CustomWaterTarget_SetupRenderable(waterTarget,
 * renderable)"): with at least two arguments, the first of the water
 * target's class and the second of the renderable's, the water target is
 * given the renderable and the renderable the water target; pushes true and
 * returns 1, else 0. The C function's own name is unknown. */
// NONMATCHING: in a mini with func_00503fb0.cpp (isKindOf) 27/179, 694 bytes against 669: the base
// zeroes the result's register at entry and after the first read (`xor r15d, r15d` at 0x8f366b and
// 0x8f36ba, FUN_008f3510's class) and builds the reference with no null test on either exit of the
// walk, where the build tests on the walk's loop exit (0x8f3762 one block in the base). Read through
// an inline objectArgument(state, argument, type) per object: 669 bytes and the entry's zero, but the
// readers share one slot (frame 0x38 against 0x58: the base's readers live at once, -0x50 and -0x70,
// with one object slot, -0x78); round 1260C, 3 compiles
int FUN_008f3650(lua_State *state) /* derived name */
{
    if (argumentCount(state) >= 2) {
        Object016b9108 *object;
        ArgumentReader00c8c290 first(state);
        FUN_00c8c290(&first, &object);
        if (object && object->isKindOf(D_581fa40)) {
            WaterTarget008f3650 *waterTarget = static_cast<WaterTarget008f3650 *>(object);
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8c290(&second, &object);
            if (object && object->isKindOf(D_5948180)) {
                Renderable008f3650 *renderable = static_cast<Renderable008f3650 *>(object);
                waterTarget->setRenderable(Ref00503fb0<Renderable008f3650>(renderable));
                renderable->waterTarget.set(waterTarget);
                pushBoolean(state, true);
                return 1;
            }
        }
    }
    return 0;
}
