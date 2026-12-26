/* src/game/sndx/soundlistenerframe.cpp: a sound emitter's place in the
 * listener's frame (game region; docs/TARGETS.md). */
#include "tlg_game_direction.h"
#include "tlg_game_distance.h"
#include "tlg_game_object016ba7f8.h"
#include "tlg_game_soundlistenerext.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* The angle of a place seen from the listener's frame: the place through the
 * rows' first and third floats, with the fourth row added, gives its side and
 * its front. The radius is slot 13's answer, or the frame's where that is
 * below 0; the width, where it is asked for, becomes the way's length over
 * the radius for a place inside it. No body of its own is found in the
 * executable: FUN_00eb6be0 holds it in line at three sites (0xeb781a to
 * 0xeb78a4, 0xeb8f55 to 0xeb901f, 0xeb9031 to 0xeb9152), and at the first two
 * slot 13 is asked with its answer read by nothing. That one body with a
 * width that may be left out stands behind the three is INFERRED from that.
 * The place comes by value: its three floats are read behind slot 13's calls
 * (0xeb8f9b, 0xeb8fa3, 0xeb8fd3; 0xeb9043, 0xeb904b, 0xeb9084), while the
 * caller holds its own point in parts and not in memory (0xeb8b28, 0xeb8b30,
 * 0xeb8b44). The unit is one built without -ffast-math, as this directory's
 * are: at all three sites the sums stand in the text's order, the first
 * product plus the second, then the third, the place ahead of the row in
 * each (0xeb7854 to 0xeb7883, 0xeb8fcb to 0xeb8fff, 0xeb907c to 0xeb90b0) */
float Object016ba7f8::angleIn(const SoundListenerFrame *frame, Float4A place,
                              float *width) /* derived name */
{
    const float radius = FUN_000790c0() >= 0.0f ? FUN_000790c0() : frame->unknown80;
    float side =
        place.x * frame->rows[0].x + place.y * frame->rows[1].x + place.z * frame->rows[2].x;
    float front =
        place.x * frame->rows[0].z + place.y * frame->rows[1].z + place.z * frame->rows[2].z;
    side += frame->rows[3].x;
    front += frame->rows[3].z;
    const float angle = atan2f(side, -front);
    if (width && radius > 0.0f) {
        const float square = side * side + front * front;
        if (square < radius * radius)
            *width = sqrtf(square) / radius;
    }
    return angle;
}

/* The sound's speed (343.2 at 0x14da10c) over that speed with the way the distance to a
 * place grows in one step. No body of its own is found in the executable: FUN_00eb6be0
 * holds it in line at one place (0xeb8c1e to 0xeb8d21), where the frame's pointer is kept
 * for its reads of +0x60 to +0x78 (0xeb8c3f to 0xeb8c6a). The frame's place one step on
 * is made ahead of the present length (0xeb8c52, 0xeb8c65, 0xeb8c6a; 0xeb8ca1 to 0xeb8cd9),
 * the later length behind it (0xeb8ce9 to 0xeb8d15). The sum stands in the text's order
 * (0xeb8d19, 0xeb8d1d), as this unit's do. */
float SoundListenerFrame::dopplerRatio(Float4A place, Float4A way) const /* derived name */
{
    const Float4A apart = offset - place;
    const Float4A next = offset + unknown70; /* derived name */
    const float now = sqrtf(dotProduct(apart, apart));
    const float later = pointDistance(next, place + way);
    return 343.2f / (later + 343.2f - now);
}
