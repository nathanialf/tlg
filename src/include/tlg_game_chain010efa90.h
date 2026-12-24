/* src/include/tlg_game_chain010efa90.h: the chain of segments FUN_010efa90
 * measures and FUN_013e7a70 poses, and the curves FUN_01445ff0 fits to its
 * frames. Every name here is derived. */
#ifndef TLG_GAME_CHAIN010EFA90_H
#define TLG_GAME_CHAIN010EFA90_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_object016d4d28.h"

/* derived names: an 80-byte curve over the chain's poses (FUN_01445ff0
 * writes one): a cubic's four points from the first pose to the seventh, then
 * the seventh pose's rotation */
struct Curve01445ff0 {   /* derived name */
    Float4A start;       /* +0x0 */
    Float4A control1;    /* +0x10 */
    Float4A control2;    /* +0x20 */
    Float4A end;         /* +0x30 */
    Float4A endRotation; /* +0x40 */
};

/* derived names: a chain of segments, a track class over Object016d4d28
 * (FUN_010ddf10 calls its slot 0 with a frame before measuring it,
 * 0x10df0d4): each set's first frame is a segment's offset, measured into
 * the values at +0x80; FUN_013e7a70 poses the chain from the frame at +0x60
 * into the frames at +0x40; then the first seven lengths against their rest
 * lengths */
class Chain010efa90 : public Object016d4d28 /* derived name */
{
  public:
    void FUN_010efa90(); /* derived name */
    /* the records are the 384-byte elements FUN_0113e450 makes: FUN_0112bcd0 makes seven so and hands them over
     * (0x11306c8, 0x11308f5) */
    void FUN_01431450(int pose, const Array05943280<Element016d5cb0> &segments); /* derived name */
    void FUN_014362f0(int pose);                                                 /* derived name */
    void FUN_01445ff0(int index);                                                /* derived name */

    /* derived name: the frame the first key stands under, copied whole by FUN_0112bcd0 (0x113066a to 0x1130680) */
    const Frame016c1128 &root() const
    {
        return frame60;
    }

    /* derived name: a key's bone of the skeleton, INFERRED from its use as the index of a bone in FUN_0112bcd0 (0x112ebdf,
     * 0x112fc20, 0x11308b8: widened with its sign) */
    int bone(int key) const
    {
        return values10.at(key);
    }

    /* derived name: a key's frame in a pose, under the key before it (0x112ec93, 0x112ed0b) */
    const Frame016c1128 &local(int key, int pose) const
    {
        return sets28.at(key).frames.at(pose);
    }

    /* derived names: the number of keys and a key's frame in a pose, to write (0x1133040 to 0x1133097: both read anew at
     * each key) */
    unsigned keyCount() const
    {
        return count;
    }

    Frame016c1128 &frame(int key, int pose)
    {
        return sets28.at(key).frames.at(pose);
    }

  protected:
    void measure(int segment) /* derived name */
    {
        const Float4A &offset = sets28.at(segment).frames.at(0).unknown0;
        values80.at(segment) =
            sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    }

    /* derived name: each of the first seven lengths over its rest length,
     * and the whole after the first over its rest (1 where a rest is zero) */
    void updateStretches() /* derived name */
    {
        total = 0.0f;
        for (int i = 0; i < 7; ++i) {
            total += values80.at(i);
            stretches[i] = restLengths[i] < 1e-10f ? 1.0f : values80.at(i) / restLengths[i];
        }
        total -= values80.at(0);
        stretch = restTotal < 1e-10f ? 1.0f : total / restTotal;
    }

    float total;   /* +0x9c: the lengths after the first */
    float stretch; /* +0xa0: total over restTotal */
    u8 unknowna4[0x4];
    Curve01445ff0 *curves; /* +0xa8 */
    u8 unknownb0[0x18];
    float *restLengths; /* +0xc8 */
    u8 unknownd0[0x10];
    float restTotal; /* +0xe0 */
    u8 unknowne4[0x1c];
    float *stretches; /* +0x100 */
    u8 unknown108[0xa0];
    Array05943280<Element016d5cb0> segments; /* +0x1a8 */
};

#endif
