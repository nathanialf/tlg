/* src/include/tlg_game_soundlistenerext.h: the registered class
 * "SoundListenerExt" (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_SOUNDLISTENEREXT_H
#define TLG_GAME_SOUNDLISTENEREXT_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_object01343880.h"

/* The class the executable registers as "SoundListenerExt" under
 * "EntityExt" and no other parent (FUN_00d5d260 at 0xd5f286: 0xa0 bytes; its
 * registered fields run from "cutoffRadius" at +0x50). Written only as far
 * as FUN_00eb6be0 reads it: the word at +0x48 (0xeb6ddb), tested for null
 * there; what it points to is not traced, and the fields from +0x50 are not
 * written yet. The sixteen bytes between EntityExt's end and that word are
 * not traced: the class's vtable and constructor are not found yet, so
 * nothing is said of them (the emitter has its link there; that the listener
 * has one too is not shown by any byte read). unknown48 is public from one
 * outside site only (0xeb6ddb): INFERRED, no second site is found. */
class SoundListenerExt : public Object01343880
{
    u8 unknown38[0x10]; /* +0x38 */

  public:
    void *unknown48; /* +0x48 */
};

static_assert(offsetof(SoundListenerExt, unknown48) == 0x48, "SoundListenerExt");

#endif
