/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid0097bb30.h"

/* derived name: the settings' five lists made into the neck support's own five, each twice as long:
 * first every element but the first, last to first, mirrored in z (the two vectors' z and the first two
 * floats behind them turned), then all of them as they stand; then, with 1 at the settings' +0x174, the
 * bits of each element FUN_0097a650 answers 0 for made 7 and the one numbered by +0x488 */
void FUN_00977c60(Grid0097bb30 *self) /* derived name */
{
    if (!self->settings)
        return;
    for (int i = 0; i < 5; ++i) {
        const Array05943280<Item00977c60 *> &items = self->settings->items[i];
        Array05943280<Element0098ca30> &elements = self->elements[i];
        const unsigned count = items.size();
        elements.clear(count * 2);
        for (unsigned j = count - 1; j > 0; --j) {
            elements.push(items.at(j)->element);
            Element0098ca30 &last = elements.at(elements.size() - 1);
            last.unknown0.z = -last.unknown0.z;
            last.unknown10.z = -last.unknown10.z;
            last.unknown20[0] = -last.unknown20[0];
            /* the last element looked up again (0x977dc4 to 0x977dd1) */
            Element0098ca30 &again = elements.at(elements.size() - 1);
            again.unknown20[1] = -again.unknown20[1];
        }
        for (unsigned j = 0; j < count; ++j)
            elements.push(items.at(j)->element);
    }
    self->unknown97c = 0;
    if (self->settings->unknown174 == 1) {
        for (int i = 0; i < 5; ++i) {
            Array05943280<Element0098ca30> &elements = self->elements[i];
            const unsigned count = elements.size();
            for (unsigned j = 0; j < count; ++j) {
                Element0098ca30 &element = elements.at(j);
                element.bits4c = 0;
                if (!FUN_0097a650(self, &element)) {
                    element.bits4c |= 7;
                    element.bits4c |= 1 << self->unknown488;
                }
            }
        }
    }
}
