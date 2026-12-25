/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d3628.h"

/* FUN_013ccbf0: the base built from the marker's name, the message's first
 * name and the empty name, then the number's text made the third name */
Object016d3628::Object016d3628(const Object016a7620 &message, const char *marker, int number)
    : Object016a7620(Name(String01331840("SoundMarker.%s", marker)), message.first(), Name())
{
    String01331840 text("%d", number);
    unknown14 = Name(text);
}
