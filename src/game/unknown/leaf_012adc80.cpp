/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object012ada80.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* the append, compiled in its own unit (leaf_00f2b690.cpp) and called here
 * (`call 0xf2b690` for each of the three arrays) */
extern template void
Array05943280<Ref00503fb0<Value00f2b550>>::push(const Ref00503fb0<Value00f2b550> &);

extern Tables00c1ac70 D_5ad8f08;
extern Tables00c1ac70 D_5ad90a8;

/* derived names: the object of the second table's type (0x5ad90b0) named
 * "_PaObj_" and the name (0x15cb5d3), made when there is none; the name
 * is the caller's (its reference dropped after the object is made, 0x12addce) */
static Value00f2b550 *paObject(const Name &name) /* derived name */
{
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "_PaObj_%s", name.string());
    return static_cast<Value00f2b550 *>(
        objects->object(Name(text), reinterpret_cast<Type00503fb0 *>(D_5ad90a8.second)));
}

/* derived names: the function beside "BhvModuleInitialize" in the table at
 * 0x16c32e0 (FUN_012adc70 beside "DeserializeObjects"): the object of the
 * table at 0x5ad8f10 made once into the slot, unnamed; then the
 * "condorArmorA_possession" object (paObject) appended to its arrays at
 * +0x30, +0x60 and +0x78, each through a reference of its own; the slot's
 * object returned, null for no slot. FUN_012f97a0 is the same over its own
 * tables and name. */
Object012ada80 *FUN_012adc80(Object012ada80 **slot) /* derived name */
{
    if (!slot)
        return 0;
    Object012ada80 *object = *slot;
    if (!object) {
        object = static_cast<Object012ada80 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ad8f08.second)));
        *slot = object;
    }
    Value00f2b550 *value = paObject(Name("condorArmorA_possession"));
    object->array30.push(Ref00503fb0<Value00f2b550>(value));
    object->array60.push(Ref00503fb0<Value00f2b550>(value));
    object->array78.push(Ref00503fb0<Value00f2b550>(value));
    return *slot;
}
