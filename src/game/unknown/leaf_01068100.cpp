/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_node.h"

/* derived names: what a clip plays: its frame count at +0x94 */
struct Data01068100 { /* derived name */
    u8 unknown0[0x94];
    u32 frameCount; /* +0x94 */
};

struct Tracks01068100; /* derived name: the clip's +0x120, not traced */

/* derived names: a counted clip: bit 0 of +0x30 loops it, its first and
 * last frames at +0x38 and +0x3c (negative: the data's first and last),
 * its data at +0x60 and what the pose reads at +0x120 */
struct Clip01068100 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x24];                  /* from +0xc, the counted base's tail */
    u32 flags;                          /* +0x30 */
    u8 unknown34[0x4];
    int firstFrame; /* +0x38 */
    int lastFrame;  /* +0x3c */
    u8 unknown40[0x20];
    Data01068100 *data; /* +0x60 */
    u8 unknown68[0xb8];
    Tracks01068100 *tracks120[1]; /* +0x120 */
};

/* derived names: the clip's data, its tracks, the time in seconds and in
 * frames (30 a second) */
struct Pose01068100 { /* derived name */
    Data01068100 *data;
    Tracks01068100 **tracks;
    float time;
    float frame;
};

/* derived names: the player of a clip (+0x380) at the time +0x388 points
 * at */
class Player01068100 /* derived name */
{
  public:
    void getPose(Pose01068100 &pose) const; /* derived name */

  private:
    u8 unknown0[0x380];
    Clip01068100 *clip;   /* +0x380 */
    const float *time388; /* +0x388 */
};

/* derived name: the pose of the clip at the player's time, the time
 * wrapped into the clip's frames when it loops and held at its ends when
 * it does not; nothing without a clip or data */
// NONMATCHING: draft, 3 compiles (round 1493D), 7/114, 397 bytes against 439. The base reads +0x388
// before the count's raise, selects the frame bounds with cmovns and converts both before the length
// test, keeps a phi of the wrap's quotient against 1.0 (0x14dc9bc) and floors it only when looping,
// and calls the release's slot 2 and FUN_00c14bc0 without a tail call (an alloca alive at
// TailCallElim, not traced).
void Player01068100::getPose(Pose01068100 &pose) const
{
    Ref00503fb0<Clip01068100> clip(this->clip);
    if (!clip.get()) {
        pose = Pose01068100();
        return;
    }
    Data01068100 *data = clip.get()->data;
    if (!data) {
        pose = Pose01068100();
        return;
    }
    u32 first = clip.get()->firstFrame >= 0 ? clip.get()->firstFrame : 0;
    u32 last = clip.get()->lastFrame >= 0 ? clip.get()->lastFrame : data->frameCount - 1;
    float start = first / 30.0f;
    float end = last / 30.0f;
    float length = end - start;
    float time = 0.0f;
    if (length != 0.0f) {
        time = *time388;
        bool loops = clip.get()->flags & 1;
        if (time >= end) {
            if (loops) {
                float over = time - start;
                time = start + (over - floorf(over / length) * length);
            } else {
                time = end;
            }
        } else if (time < start) {
            if (loops) {
                float under = start - time;
                time = end - (under - floorf(under / length) * length);
            } else {
                time = start;
            }
        }
    }
    pose.data = data;
    pose.tracks = clip.get()->tracks120;
    pose.time = time;
    pose.frame = time * 30.0f;
}
