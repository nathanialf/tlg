/* src/include/tlg_game_soundlistenerext.h: the registered class
 * "SoundListenerExt" (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_SOUNDLISTENEREXT_H
#define TLG_GAME_SOUNDLISTENEREXT_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_float2.h"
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
    /* a place's side and front in the frame: the place through the rows'
     * first and third floats, as one pair. FUN_00eb6be0 holds the two as
     * the lanes of one register at its three sites (0xeb7831 to 0xeb7898,
     * 0xeb8fab to 0xeb900f, 0xeb905c to 0xeb90c0); no body of its own is
     * found in the executable (INFERRED: in line at every site) */
    Float2 sideAndFront(float x, float y, float z) const; /* derived name */

    Float4 rows[4]; /* +0x20 */
    Float4 offset;  /* +0x60 */
    /* +0x70: three floats FUN_00eb6be0 adds to the offset's for the place one step on
     * (`vaddss xmm2, xmm2, [rdx+0x70]` at 0xeb8c65, `[rdx+0x74]` at 0xeb8c6a, `[rdx+0x78]`
     * at 0xeb8c52); that they are a Float4 is INFERRED from the sixteen bytes */
    Float4 unknown70;

    /* +0x80: FUN_00eb6be0 reads it where the emitter's slot 13 answers
     * below 0 (`vmovss xmm0, [rax+0x80]` at 0xeb8f76): the radius the frame
     * holds for an emitter without one (INFERRED from that use) */
    float unknown80;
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
 * there and kept ([rsp+0x200]) for the reads listed above, and five of the
 * registered fields, each a float by the instruction that reads it:
 * "gamespeed_script" at +0x5c (`vmovss xmm0, [rax+0x5c]` at 0xeb8503),
 * "volume_bgm" at +0x68 (`vmulss xmm2, xmm2, [rcx+0x68]` at 0xeb85f4),
 * "volume_se" at +0x6c (0xeb85d7), "volume_voice" at +0x70 (0xeb8a47) and
 * "spell_rate" at +0x80 (`vmovss xmm0, [r14+0x80]` at 0xebac3a);
 * the other registered fields are not written yet. The sixteen bytes between
 * EntityExt's end and the word at +0x48 are not traced: the class's vtable
 * and constructor are not found yet, so nothing is said of them (the emitter
 * has its link there; that the listener has one too is not shown by any byte
 * read). unknown48 and the five floats are public from one outside function
 * only (FUN_00eb6be0, the sites above): INFERRED, no second one is found. */
class SoundListenerExt : public Object01343880
{
    u8 unknown38[0x10]; /* +0x38 */

  public:
    SoundListenerFrame *unknown48; /* +0x48 */

  private:
    u8 unknown50[0x8]; /* +0x50: registered "cutoffRadius" and "gain"; not read yet */

  public:
    /* +0x58: registered "direction" (a fact: the type's registration names
     * the field and its offset, 0x58); FUN_00eb6be0 reads it
     * as an int and compares it with 1 (`mov ebx, [rax+0x58]` at 0xeb92a8,
     * `cmp ebx, 1` at 0xeb92cc) */
    int direction;
    float gamespeed_script; /* +0x5c: registered */

  private:
    u8 unknown60[0x8]; /* +0x60: registered "gamespeed_spell" and "sound_mode"; not read yet */

  public:
    float volume_bgm;   /* +0x68: registered */
    float volume_se;    /* +0x6c: registered */
    float volume_voice; /* +0x70: registered */

  private:
    u8 unknown74[0xc]; /* +0x74: registered "room1", "room2" and "scene"; not read yet */

  public:
    float spell_rate; /* +0x80: registered */

  private:
    u8 unknown84[0x10]; /* +0x84: registered from "lift_rate" to "depth_camera"; not read yet */

  public:
    /* +0x94 and +0x98: registered; FUN_00eb6be0 gives one of them to the
     * owner's id at +0x48 (`vmovss xmm0, [rax+0x94]` at 0xeba95e, `[rax+0x98]`
     * at 0xeba8e3) */
    float depth_boy;
    float depth_condor;

  private:
    u8 unknown9c[0x4]; /* +0x9c: not read yet */
};

/* 0xa0 bytes by the registration (0xd5f286) */
static_assert(offsetof(SoundListenerExt, unknown48) == 0x48 &&
                  offsetof(SoundListenerExt, gamespeed_script) == 0x5c &&
                  offsetof(SoundListenerExt, volume_bgm) == 0x68 &&
                  offsetof(SoundListenerExt, spell_rate) == 0x80 &&
                  sizeof(SoundListenerExt) == 0xa0,
              "SoundListenerExt");

#endif
