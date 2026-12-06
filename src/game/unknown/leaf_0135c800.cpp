/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object016cb260.h"

/* derived name: the records made, the float at +0x410 made 1 and the arrays
 * empty, then the body in the base's order (0x135cf32 to 0x135d000): twelve
 * weights made 1, the last record's 0, the aligned values and the words
 * between them cleared, four weights made 0 last */
Member0135c800::Member0135c800()
    : entry0(1, 1), entry38(5, 0.2f), entry70(5, 0.2f), entrya8(5, 0.2f), entrye0(5, 0.2f),
      entry118(5, 0.2f), entry150(5, 0.2f), entry188(5, 0.2f), entry1c0(5, 0.2f), entry1f8(5, 0.2f),
      entry230(5, 0.2f), entry268(5, 0.2f), entry2a0(5, 0.2f), entry2d8(5, 0.2f), entry310(5, 0.2f),
      entry348(5, 0.2f), entry380(5, 0.2f), entry3b8(5, 0.2f), unknown410(1)
{
    entry0.weight = 1;
    entry38.weight = 1;
    entry70.weight = 1;
    entry268.weight = 1;
    entry230.weight = 1;
    entry1f8.weight = 1;
    entry1c0.weight = 1;
    entry188.weight = 1;
    entry150.weight = 1;
    entry118.weight = 1;
    entrye0.weight = 1;
    entrya8.weight = 1;
    entry380.weight = 1;
    entry3b8.weight = 0;
    unknown3f0 = 0;
    memset(&unknown400, 0, sizeof(unknown400));
    unknown414 = 0;
    unknown418 = 0;
    memset(&unknown420, 0, sizeof(unknown420));
    entry348.weight = 0;
    entry310.weight = 0;
    entry2d8.weight = 0;
    entry2a0.weight = 0;
}
