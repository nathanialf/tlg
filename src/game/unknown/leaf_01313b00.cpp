/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include <immintrin.h>

#include "tlg_game_assert.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_jsshaderresourceview.h"

/* The device context's source file, as the check names it (0x15ccaa1). */
#define JS_DEVICE_CONTEXT_CPP /* derived name */                                                   \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDeviceContext.cpp"

/* derived name: the lowest set bit of a 128-bit mask (the low word's when it
 * has one, else 64 and the high word's) */
static inline u32 lowestBit128(unsigned __int128 mask)
{
    const u64 high = static_cast<u64>(mask >> 64);
    const u64 low = static_cast<u64>(mask);
    const u32 highBit = static_cast<u32>(__tzcnt_u64(high));
    const u32 lowBit = static_cast<u32>(__tzcnt_u64(low));
    return low != 0 ? lowBit : highBit + 64;
}

/* PrepareDispatch, named by its check (JsDeviceContext.cpp:3052): with the
 * current compute shader, the resource of each bound unordered access view
 * and shader resource view in the shader's slots made ready, lowest slot
 * first; the state registers cleared (0x8000), the shader's code given to the
 * member at +0x6d50 when it is another and to the member at +0x4aa8, the
 * shader stamped with +0x47ac and its constant buffers bound (FUN_0131cdb0,
 * a tail call). */
// NONMATCHING: same size in a probe with the report's units (s1106/probe.sh), registers only (rounds 1118S and
// 1126S). The two counts are now in the base's order (high word's tzcnt first, both before the +64, the test
// apart: `tzcnt; tzcnt; add; test; cmov`; with the +64 on the high count before the low count's tzcnt the compare
// folded into tzcnt's carry, `cmovb`). Left: the select's tie, `cmovne` into the high word's register (ebx) where
// the base keeps the low word's count in ebx and moves the high one in on zero (`cmove ebx, eax`); `low != 0 ?
// lowBit : highBit + 64` gives the same object as the `== 0` form. The two members' addresses are in r15/r12 for
// the base's r12/r15. The probe's TLS read of the report's handler is a call where the base reads fs:0.
void JsDeviceContext::PrepareDispatch()
{
    // clang-format off: the report spells the condition with no space after the operator
    ANZU_ASSERT(JS_DEVICE_CONTEXT_CPP, 3052, m_pCurrentComputeShader !=nullptr);
    // clang-format on

    for (u32 slots = m_pCurrentComputeShader->uavSlots; slots != 0;) {
        const u32 slot = __builtin_ctz(slots);
        if (JsUnorderedAccessView *view = m_unorderedAccessViews[slot])
            FUN_01496c10(view->resource);
        slots -= 1u << slot;
    }

    for (unsigned __int128 slots = m_pCurrentComputeShader->resourceSlots; slots != 0;) {
        const u32 slot = lowestBit128(slots);
        if (JsShaderResourceView *view = m_shaderResources[JS_SHADER_STAGE_CS][slot])
            FUN_01496c10(view->resource);
        slots -= static_cast<unsigned __int128>(1) << slot;
    }

    FUN_01498620(0x8000);

    setShader0132bd70(&member4aa8, m_pCurrentComputeShader->shader, &member4aa8.stages[0]);

    m_pCurrentComputeShader->unknown2c = unknown47ac;
    FUN_0131cdb0(0, 5, &m_pCurrentComputeShader->usage);
}
