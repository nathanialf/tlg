/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: each lane's conversion to double: the base folds the load,
// `vcvtss2sd xmmN, xmm0, (mem)` behind one `vxorps xmm0` (0x86b9 to 0x86cc);
// this loads with `vmovss` first and converts by the register form
// (docs/NOTES.md, Rounds 32 and 33). The back end holds the base's form
// (X86InstrSSE.td 1866 to 1872, Int_VCVTSS2SDrm: the conversion intrinsic
// with a real first operand and a folded load); what is missing is a text
// that reaches that intrinsic: the compiler's own emmintrin.h writes
// `_mm_cvtss_sd` as a plain lane conversion. No rowed library function
// holds the form (round 2464X: 0 of 3015; four unrowed hold its 24 sites:
// this one, FUN_00008810, FUN_00008880 and the function at 0xadd80).
hkOstream &hkOstream::FUN_000086b0(const Vec4 &v)
{
    FUN_000086f0("[%g,%g,%g,%g]", lane(v, 0), lane(v, 1), lane(v, 2), lane(v, 3));
    return *this;
}

// NONMATCHING: FUN_000086b0's residual, thirteen times: each lane's
// conversion to double is `vcvtss2sd (mem)` after one `vxorps` in the base,
// a `vmovss` load and the register form here (docs/NOTES.md, Rounds 32 and 33).
hkOstream &hkOstream::FUN_00008880(const hkTransform &t)
{
    for (int i = 0; i < 3; i++) {
        FUN_000086f0("|%f,%f,%f|\n", lane(t.rotation.col0, i), lane(t.rotation.col1, i),
                     lane(t.rotation.col2, i));
    }
    return FUN_000086b0(t.translation);
}
