/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d6730.h"
#include "tlg_game_placeframe.h"

/* derived names: frame `index` of the keys' lists posed in the world: the
 * length of each key's position kept at +0x80, each key placed under the one
 * before, the first under the frame at +0x60; then the 26 lengths' sum but
 * the first at +0x134 and each one's share of its rest length at +0x138 (1
 * where the rest length is about 0) */
void Object016d6730::toWorld(int index)
{
    for (unsigned i = 0; i < count; ++i) {
        const Frame016c1128 *frames = &lists28.at(i).at(0);
        float &value = values80.at(i);
        value = length(frames[index].unknown0);
    }
    place(pairs40.at(0), frame60, lists28.at(0).at(index));
    for (unsigned i = 1; i < count; ++i)
        place(pairs40.at(i), pairs40.at(i - 1), lists28.at(i).at(index));
    length134 = 0.0f;
    for (int i = 0; i < 26; ++i) {
        length134 += values80.at(i);
        const float rest = restLengths()[i];
        shares()[i] = rest < 1e-5f ? 1.0f : values80.at(i) / rest;
    }
    length134 -= values80.at(0);
}
