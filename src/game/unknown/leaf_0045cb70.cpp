/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component00469b70.h"
#include "tlg_game_object004b63a0.h"

extern Name D_57d7890; /* derived name: the empty name (func_004b0100.cpp) */

/* derived name: the type of SoldierTargetItem (leaf_004b60b0.cpp) */
extern Type00503fb0 *D_57d8258;

/* derived name: the object of the source held by the part's slot whose
 * index is the ended one: the holder must have taken the source (+0x87),
 * the source's component be named `name` (any for 0), the source be of the
 * type D_57d8258 points to (SoldierTargetItem: its check
 * FUN_004b63e0 asked) and its object lie within 0.5 of the component
 * (the squared distance at most 0.25); else null */
// NONMATCHING: 313 bytes against 313 in a mini with func_00503fb0.cpp (round 1103E, 2 compiles), 70/78:
// only the squared distance's order: the base sums x and z first, then y (loads x, z, y); here the
// unit's -O2 stage gives (z*z + x*x) + y*y but the module's object sums x and y first (loads x, y, z),
// the same object for the source orders x, y, z and x, z, y (float arithmetic: the order is not the
// source's): the link's IR holds the base's order, the code generation sorts the three loads by offset
// (round 2204C)
// Refuted (round 2994D, r869): the ground part summed into a value of its own ahead of the height: the same object
Object016b9108 *FUN_0045cb70(Component00469b70 *component, unsigned name) /* derived name */
{
    Object00abc3b0 *part = component->part;
    const int index = part->endedIndex();
    SoldierTargetInfo *held = 0;
    for (int i = 0; i < 2; ++i) {
        Slot00abc3b0 &slot = part->slots[i];
        if (slot.state24 && slot.index == index && (held = slot.held10.get()))
            break;
    }
    if (held && held->taken87) {
        if (SoldierTarget *source = held->soldierTarget.get()) {
            if (name &&
                (source->component.get() ? source->component.get()->name58 : D_57d7890).index !=
                    name)
                return 0;
            if (source->isKindOf(D_57d8258) &&
                FUN_004b63e0(static_cast<SoldierTargetItem *>(source))) {
                if (Object016b85e0 *object = source->entity.get()) {
                    /* the distance across the ground, then the height */
                    const float dx = object->unknown120.x - component->position.x;
                    const float dz = object->unknown120.z - component->position.z;
                    const float dy = object->unknown120.y - component->position.y;
                    if (dx * dx + dz * dz + dy * dy <= 0.25f)
                        return object;
                }
            }
        }
    }
    return 0;
}
