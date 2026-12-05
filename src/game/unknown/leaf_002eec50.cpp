/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8260.h"

/* derived name: the constructor: the base Object016b2560 built from the
 * name (0xa83f20), its Name at +0x580 set to "Condor", interned as a
 * reference (`mov ecx, 1`), then slot 48 called through the vtable (the
 * words from +0x584 cleared) as a tail call */
Object016a8260::Object016a8260(const Name &name) : Object016b2560(name)
{
    name580 = Name("Condor", true);
    slot48();
}
