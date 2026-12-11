/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object012ada80.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* the append, compiled in its own unit (leaf_00f2b690.cpp) and called here
 * (`call 0xf2b690` for each of the three arrays) */
extern template void
Array05943280<Ref00503fb0<Value00f2b550>>::push(const Ref00503fb0<Value00f2b550> &);

extern Tables00c1ac70 D_5ada5f8;
extern Tables00c1ac70 D_5ada798;

/* derived names: the object of the second table's type (0x5ada7a0) named
 * "_PaObj_" and the name (0x15cb5d3), made when there is none; the name
 * is the caller's (its reference dropped after the object is made, 0x12f98ee) */
static Value00f2b550 *paObject(const Name &name) /* derived name */
{
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "_PaObj_%s", name.string());
    return static_cast<Value00f2b550 *>(
        objects->object(Name(text), reinterpret_cast<Type00503fb0 *>(D_5ada798.second)));
}

/* derived names: FUN_012adc80's body (leaf_012adc80.cpp) over this file's
 * tables: the object of the table at 0x5ada600 made once into the slot,
 * unnamed; then the "condorEndingA_stream" object (paObject) appended to
 * its arrays at +0x30, +0x60 and +0x78, each through a reference of its
 * own; the slot's object returned, null for no slot. */
Object012ada80 *FUN_012f97a0(Object012ada80 **slot) /* derived name */
{
    if (!slot)
        return 0;
    Object012ada80 *object = *slot;
    if (!object) {
        object = static_cast<Object012ada80 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ada5f8.second)));
        *slot = object;
    }
    Value00f2b550 *value = paObject(Name("condorEndingA_stream"));
    object->array30.push(Ref00503fb0<Value00f2b550>(value));
    object->array60.push(Ref00503fb0<Value00f2b550>(value));
    object->array78.push(Ref00503fb0<Value00f2b550>(value));
    return *slot;
}
