/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object012ada80.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* the append, compiled in its own unit (leaf_00f2b690.cpp) and called here
 * (`call 0xf2b690` for each of the fifteen appends) */
extern template void
Array05943280<Ref00503fb0<Value00f2b550>>::push(const Ref00503fb0<Value00f2b550> &);

/* the types FUN_012b4e20 registers: condor_lw_A_pa, whiteBoard,
 * homingForeFoot, animFace and animFing, each beside its instance type */
extern Tables00c1ac70 D_5ad9230;
extern Tables00c1ac70 D_5ada3e8;
extern Tables00c1ac70 D_5ad9ef8;
extern Tables00c1ac70 D_5ad93c8;
extern Tables00c1ac70 D_5ad98e8;

/* derived names: the object of the tables' second type named "_PaObj_" and
 * the name (0x15cb5d3), made when there is none (leaf_012adc80.cpp has it
 * over its one type); the type is read after the name is made (0x12b878e) */
static Value00f2b550 *paObject(const Name &name, const Tables00c1ac70 &tables) /* derived name */
{
    Object05945a38 *objects = D_5945a38;
    String01331840 text("_PaObj_%s", name.string());
    return static_cast<Value00f2b550 *>(objects->object(Name(text), tables.second));
}

/* derived names: condor_lw_A's function of FUN_012adc80's kind (the table at
 * 0x16c3458; FUN_012b83c0 empties what it makes): the object of the type at
 * 0x5ad9238 made once into the slot, unnamed; then the four actions' objects
 * appended to its arrays, each through a reference of its own: the white
 * board's to +0x30, +0x48 and +0x78, the others' to all four; the slot's
 * object returned, null for no slot. */
Object012ada80 *FUN_012b8680(Object012ada80 **slot) /* derived name */
{
    if (!slot)
        return 0;
    Object012ada80 *object = *slot;
    if (!object) {
        object = static_cast<Object012ada80 *>(D_5945a38->object(Name(), D_5ad9230.second));
        *slot = object;
    }
    Value00f2b550 *whiteBoard = paObject(Name("condor_lw_A_whiteBoard"), D_5ada3e8);
    object->array30.push(Ref00503fb0<Value00f2b550>(whiteBoard));
    object->array48.push(Ref00503fb0<Value00f2b550>(whiteBoard));
    object->array78.push(Ref00503fb0<Value00f2b550>(whiteBoard));
    Value00f2b550 *homingForeFoot = paObject(Name("condor_lw_A_homingForeFoot"), D_5ad9ef8);
    object->array30.push(Ref00503fb0<Value00f2b550>(homingForeFoot));
    object->array48.push(Ref00503fb0<Value00f2b550>(homingForeFoot));
    object->array60.push(Ref00503fb0<Value00f2b550>(homingForeFoot));
    object->array78.push(Ref00503fb0<Value00f2b550>(homingForeFoot));
    Value00f2b550 *animFace = paObject(Name("condor_lw_A_animFace"), D_5ad93c8);
    object->array30.push(Ref00503fb0<Value00f2b550>(animFace));
    object->array48.push(Ref00503fb0<Value00f2b550>(animFace));
    object->array60.push(Ref00503fb0<Value00f2b550>(animFace));
    object->array78.push(Ref00503fb0<Value00f2b550>(animFace));
    Value00f2b550 *animFing = paObject(Name("condor_lw_A_animFing"), D_5ad98e8);
    object->array30.push(Ref00503fb0<Value00f2b550>(animFing));
    object->array48.push(Ref00503fb0<Value00f2b550>(animFing));
    object->array60.push(Ref00503fb0<Value00f2b550>(animFing));
    object->array78.push(Ref00503fb0<Value00f2b550>(animFing));
    return *slot;
}
