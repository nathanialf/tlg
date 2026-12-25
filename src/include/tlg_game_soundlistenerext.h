/* src/include/tlg_game_soundlistenerext.h: the registered class
 * "SoundListenerExt" (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_SOUNDLISTENEREXT_H
#define TLG_GAME_SOUNDLISTENEREXT_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived name, field names derived: what the listener's word at +0x48
 * points to, as FUN_00eb6be0 reads it and no further: four rows of four
 * floats from +0x20 (the first and third float of each read at 0xeb7831 to
 * 0xeb788d: +0x20 and +0x28, +0x30 and +0x38, +0x40 and +0x48, +0x50 and
 * +0x58), three floats at +0x60, +0x64 and +0x68 (0xeb77cb, 0xeb77d0,
 * 0xeb77fe) and one at +0x84 (0xeb854f). Its registration, vtable and
 * constructor are not found: the class is INFERRED from those reads alone,
 * and that the rows and the three floats are Float4 is INFERRED from their
 * sixteen-byte spacing. */
class SoundListenerFrame /* derived name */
{
    u8 unknown00[0x20];

  public:
    Float4 rows[4]; /* +0x20 */
    Float4 offset;  /* +0x60 */

  private:
    u8 unknown70[0x14];

  public:
    float unknown84; /* +0x84 */
};

static_assert(offsetof(SoundListenerFrame, rows) == 0x20 &&
                  offsetof(SoundListenerFrame, offset) == 0x60 &&
                  offsetof(SoundListenerFrame, unknown84) == 0x84,
              "SoundListenerFrame");

/* The class the executable registers as "SoundListenerExt" under
 * "EntityExt" and no other parent (FUN_00d5d260 at 0xd5f286: 0xa0 bytes; its
 * registered fields run from "cutoffRadius" at +0x50). Written only as far
 * as FUN_00eb6be0 reads it: the word at +0x48 (0xeb6ddb), tested for null
 * there and kept ([rsp+0x200]) for the reads listed above; the fields from
 * +0x50 are not written yet. The sixteen bytes between EntityExt's end and
 * that word are not traced: the class's vtable and constructor are not found
 * yet, so nothing is said of them (the emitter has its link there; that the
 * listener has one too is not shown by any byte read). unknown48 is public
 * from one outside site only (0xeb6ddb): INFERRED, no second site is found. */
class SoundListenerExt : public Object01343880
{
    u8 unknown38[0x10]; /* +0x38 */

  public:
    SoundListenerFrame *unknown48; /* +0x48 */
};

static_assert(offsetof(SoundListenerExt, unknown48) == 0x48, "SoundListenerExt");

#endif
