/* src/include/tlg_game_trackingext.h: the component class whose type
 * registers as "TrackingExt" (game region; docs/TARGETS.md). The class and
 * field names in quotes are the registration's strings. */
#ifndef TLG_GAME_TRACKINGEXT_H
#define TLG_GAME_TRACKINGEXT_H

#include <stddef.h>

#include "tlg_game_node.h"

/* the class FUN_001bd010 registers (FUN_00cbb0e0 at 0x1d591f: the name
 * "TrackingExt", the parent "EntityExt", the size 0x38) with the field
 * record "Flags" at +0x34; the tracking's components are of it
 * (FUN_01340bf0) */
struct TrackingExt : Object01343880 {
    unsigned Flags; /* +0x34: "Flags"; bit 0 leaves the node alone (FUN_01340bf0) */
};

static_assert(offsetof(TrackingExt, Flags) == 0x34 && sizeof(TrackingExt) == 0x38, "TrackingExt");

#endif
