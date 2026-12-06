/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived names: four lanes read at a signed index (`shl 32; sar 30` of
 * the unsigned counter at 0x2a4a90) */
struct Lanes002a49d0 { /* derived name */

    float operator[](int index) const
    {
        return lanes[index];
    }

    float lanes[4];
};

/* derived names: whether the segment from `from` to `to` meets the box
 * from `min` to `max` (the slab test: on each of the three axes the
 * segment is rejected when both ends lie on one side, else the entry and
 * exit fractions of the slab narrow [0, the largest float]; an axis the
 * segment runs along within 1e-5 needs its start inside the slab). Three
 * callers: FUN_00231170, FUN_003073c0, FUN_0032faa0. */
// NONMATCHING: 56/78, 320 bytes both (four compiles; landed: the int return's `xor eax, eax`
// on each exit edge, the signed index of the direction's lanes, the 64-bit unsigned counter).
// Left: scheduling of the direction's set-up only: the base loads to[1], to[2] and from[0]
// first and subtracts y and z into registers before x's store, then the 16-byte mask and the
// zero (`vmovaps xmm2`, `vxorps xmm1`) after the lanes' stores, where this build stores each
// lane as it is subtracted and hoists the mask and the zero to the top.
int FUN_002a49d0(const float *min, const float *max, const float *from, const float *to)
{
    const Lanes002a49d0 direction = {{to[0] - from[0], to[1] - from[1], to[2] - from[2], to[3]}};
    float enter = 0.0f;
    float leave = 3.40282347e+38f;
    for (unsigned long i = 0; i < 3; ++i) {
        if (from[i] < min[i] && to[i] < min[i])
            return 0;
        if (from[i] > max[i] && to[i] > max[i])
            return 0;
        if (fabsf(direction[i]) < 1e-5f) {
            if (from[i] < min[i] || from[i] > max[i])
                return 0;
        } else {
            const float inverse = 1.0f / direction[i];
            const float first = (min[i] - from[i]) * inverse;
            const float second = (max[i] - from[i]) * inverse;
            const float near = second < first ? second : first;
            const float far = first > second ? first : second;
            enter = near > enter ? near : enter;
            leave = far < leave ? far : leave;
            if (enter > leave)
                return 0;
        }
    }
    return 1;
}
