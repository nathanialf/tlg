/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba0e8.h"

/* derived names: the samples made again: emptied, then one for each element
 * with a weight (not -1): the argument's value for the element's index, the
 * index, the element's own index, the point between its two at its weight
 * (the first one's word kept), its words and its component's node,
 * appended (the block grown through the owner its header names). Slot 11
 * of the class (FUN_00d1f5d0) calls it */
// NONMATCHING: not equal. Round 1509D read (2 compiles): the base has no stack canary, copies the element's
// vector as two qwords kept in r10/r11 and stored as four dwords, and loads every field of the element
// before the count's raise. Round 2610F (1 compile, its size in that round's result): the elements are
// the scene query's members (FUN_00719c40 makes them with FUN_013455b0), the sample's point and vector
// four aligned floats each: the growth is then asked for the base's alignment of 0x10. NOT WRITTEN: the
// sample's node (+0x30): the earlier draft read it by a cast of what the element's record holds at
// +0x78 to Object01343880; what that reference holds here is not known, and the cast is gone
void FUN_00d1ebf0(Object016ba0e8 *self, Object016d2178 *ragdoll)
{
    self->samples.removeAll();
    for (unsigned i = 0; i < self->indices.size(); ++i) {
        const Member013455b0 &element = self->elements[i];
        const float weight = element.record20.unknown10;
        if (weight == -1.0f)
            continue;
        Sample00d1ebf0 sample;
        const int index = self->indices[i];
        sample.value = ragdoll->parentIndices[index];
        sample.index = index;
        sample.element = i;
        sample.position.x =
            element.rotation0.x + (element.rotation10.x - element.rotation0.x) * weight;
        sample.position.y =
            element.rotation0.y + (element.rotation10.y - element.rotation0.y) * weight;
        sample.position.z =
            element.rotation0.z + (element.rotation10.z - element.rotation0.z) * weight;
        sample.position.w = element.rotation0.w;
        sample.unknown20 = element.record20.unknown0;
        self->samples.pushOwned(sample);
    }
}
