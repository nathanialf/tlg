/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_clipapply013f9e20.h"
#include "tlg_game_clamp.h"
#include "tlg_game_readlock.h"

/* derived names: a key of a curve: how the stretch to the next key is
 * followed (2 a Hermite spline, 1 a line, else the key's value), the
 * indices of its value and of its two tangents, and its frame */
struct CurveKey01331a00 { /* derived name */
    u16 kind;
    u16 value;      /* +0x2 */
    u16 tangentIn;  /* +0x4 */
    u16 tangentOut; /* +0x6 */
    float frame;    /* +0x8 */
};

/* derived names: a curve as FUN_01331a00 reads it: the keys, the frames per
 * value of a curve with no keys, the last frame, the key the last reading
 * ended at, the reader count, the values and the tangents; the rest is not
 * traced */
struct Curve01331a00 { /* derived name */
    u8 unknown0[0x28];
    CurveKey01331a00 *keys; /* +0x28 */
    u32 keyCount;           /* +0x30 */
    u8 unknown34[0xc];
    float rate;               /* +0x40 */
    float length;             /* +0x44 */
    u32 cursor;               /* +0x48 */
    ReadLock01331c10 readers; /* +0x4c */
    float *values;            /* +0x50 */
    u32 valueCount;           /* +0x58 */
    u8 unknown5c[0xc];
    float *tangents; /* +0x68 */
};

/* derived name: the curve's value at a frame, read under its reader count:
 * a curve with no keys holds a value per step of its rate; one with keys is
 * followed from the key the last reading ended at */
// NONMATCHING: 37/138 at 526 of 516: the blocks, their layout (the three index cases, the shared load, the drop and the return, then the walk and the three kinds) and the tests are the base's. LEFT, in the function's order: (1) the frame is in xmm1 in the base, xmm3 here (follows from the rest); (2) the curve with no keys: the base stores the length right after the division (0x1331a92), this build after the conversion; (3) the walk: the base keeps the key (rdx) and the next key (rax) as two pointers after it (`lea rdx, [rax - 0xc]` on the walk's exits, next's fields read as [rax + 8], [rax + 2], [rax + 4]); here the next key is the key plus one ([rax + 0x14]): InstCombine folds a phi of three `gep x, 1` into one; three source forms give this same object (while with the key taken after; the key carried in the walk; for with a break), so the base's walk leaves the next key's exit value something other than a `gep x, 1` on one edge; (4) the spline's arithmetic: the base has no constants 3 and 2: inverse = 1 / (t1 - t0), t = d * inverse, 2t made as d * (inverse + inverse), a = t2 - t, b = 2t - t2, h01 = (b - a) * t, h00 = 1 - h01, h10 = (a - t) * t + t, h11 = a * t (0x1331b3b..0x1331bab): the fast-math factoring of another spelling of the four weights (an IR search over the spellings is the next step: e1687/irsearch.py's method). Settled by compiles: the index of a curve with no keys through the game's clampTo (its select reaches the integer: `cmovae`); the line's arm written before the spline's (the switch tests 2 first when the line's block follows it); the key's value index copied to a local before the kind is read (0x1331b19: this also gives the base's layout).
float FUN_01331a00(Curve01331a00 *curve, float frame)
{
    FUN_01331c10(&curve->readers);
    float value = 0.0f;
    if (curve->valueCount != 0) {
        const u32 keyCount = curve->keyCount;
        if (keyCount == 0) {
            const float rate = curve->rate;
            curve->length = curve->valueCount / rate;
            const float position = rate * frame;
            const float last = curve->valueCount - 1;
            const int index = u32(clampTo(position, 0.0f, last) + 0.5f);
            value = curve->values[index];
        } else {
            CurveKey01331a00 *keys = curve->keys;
            if (frame <= 0.0f || keyCount == 1) {
                value = curve->values[keys[0].value];
            } else if (frame >= curve->length) {
                value = curve->values[keys[keyCount - 1].value];
            } else {
                CurveKey01331a00 *key = &keys[curve->cursor % keyCount];
                if (frame < key->frame) {
                    curve->cursor = 0;
                    key = keys;
                }
                CurveKey01331a00 *end = keys + keyCount;
                CurveKey01331a00 *next = key + 1;
                for (; next < end; ++next) {
                    if (frame <= next->frame)
                        break;
                    ++curve->cursor;
                }
                key = next - 1;
                const u16 from = key->value;
                if (key->kind == 1) {
                    const float t = (frame - key->frame) / (next->frame - key->frame);
                    value = (1.0f - t) * curve->values[from] + t * curve->values[next->value];
                } else if (key->kind == 2) {
                    const float inverse = 1.0f / (next->frame - key->frame);
                    const float t = (frame - key->frame) * inverse;
                    const float t2 = t * t;
                    const float t3 = t2 * t;
                    const float h01 = 3.0f * t2 - 2.0f * t3;
                    value = (1.0f - h01) * curve->values[from] + h01 * curve->values[next->value] +
                            (t3 - 2.0f * t2 + t) * curve->tangents[key->tangentOut] +
                            (t3 - t2) * curve->tangents[next->tangentIn];
                } else {
                    value = curve->values[from];
                }
            }
        }
    }
    __sync_fetch_and_sub(&curve->readers.count, 1);
    return value;
}
