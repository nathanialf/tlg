/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba0e8.h"

/* derived names: the samples made again: emptied, then one for each element
 * with a weight (not -1): the argument's value for the element's index, the
 * index, the element's own index, the point between its two at its weight
 * (the first one's word kept), its words and its component's node,
 * appended (the block grown through the owner its header names). Slot 11
 * of the class (FUN_00d1f5d0) calls it */
// NONMATCHING: 2 compiles (round 1509D), 621 bytes for 691. The base has no stack canary (here the local
// sample's word array gives one), copies the four words as two qwords kept in r10/r11 and stored as four dwords
// (here one vmovups through the frame), loads every field of the element before the count's raise (here the
// lerp is computed between loads), and asks the growth for an alignment of 0x10 (the sample is 16-aligned in
// the base; here 8). Lead: the words as four int fields, no array in the sample
void FUN_00d1ebf0(Object016ba0e8 *self, Argument00d1f5a0 *argument)
{
    self->samples.removeAll();
    for (unsigned i = 0; i < self->indices.size(); ++i) {
        const Element00d1e230 &element = self->elements[i];
        const float weight = element.weight;
        if (weight == -1.0f)
            continue;
        Sample00d1ebf0 sample;
        const int index = self->indices[i];
        sample.value = argument->values[index];
        sample.index = index;
        sample.element = i;
        sample.position.x = element.from.x + (element.to.x - element.from.x) * weight;
        sample.position.y = element.from.y + (element.to.y - element.from.y) * weight;
        sample.position.z = element.from.z + (element.to.z - element.from.z) * weight;
        sample.position.word = element.from.word;
        sample.words = element.words;
        sample.node = element.held.get()->node;
        self->samples.pushOwned(sample);
    }
}
