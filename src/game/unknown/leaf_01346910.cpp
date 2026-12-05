/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7250.h"

u32 Object016c7250::FUN_01346910(const Colour01346910 &colour) const
{
    unsigned index = 0xff;
    const PaletteEntry01346910 *palette = palette20;
    if (palette && palette[0].index != 0xff) {
        const int red = u8(colour.red * 255.0f);
        const int green = u8(colour.green * 255.0f);
        const int blue = u8(colour.blue * 255.0f);
        for (unsigned i = 0; palette[i].index != 0xff; ++i) {
            const PaletteEntry01346910 &entry = palette[i];
            if (entry.red >= red - 1 && entry.red <= red + 1 && entry.green >= green - 1 &&
                entry.green <= green + 1 && entry.blue >= blue - 1 && entry.blue <= blue + 1) {
                index = entry.index;
                break;
            }
        }
    }
    const u8 mask = (1 << field.width) - 1;
    return (index & mask) << field.shift;
}
