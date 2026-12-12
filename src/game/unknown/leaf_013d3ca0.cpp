/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_selector013d3ca0.h"

/* FUN_013d3ca0: Selector013d3ca0<float>::select (tlg_game_selector013d3ca0.h),
 * out of line for FUN_00f602f0's two calls (0xf60bfc, 0xf60c93); FUN_00f602f0
 * is not written: the instance is made here */
// NONMATCHING: 526 bytes against 518 (6 compiles): the two copies, the iterator loops and the
// transitions' compare (`cmp ecx, [rax-8]`, the key selected last first) are the base's; left:
// the lookup's result kept as "not found" in the base (`mov r13b, 1` hoisted before the third
// table's loop, cleared after the call; here "found", set after the call) and `missing`'s null
// test (base `je` to the shared bad call, here `jne`); FUN_00f320c0's inlined copy has the
// same residual. The flag's sense is not the source's (round 1820C): apply returning 0 / -1 with
// `!= 0`, and apply defined in the class, both give these bytes; stage 1 keeps the call and its
// `xor i1 %call, true` (not inlined there), the link inlines it and its InstCombine leaves the
// phi in the found sense, where the base's phi is in the missing sense
template void Selector013d3ca0<float>::select(int key, std::function<void(float)> found,
                                              std::function<void()> missing);
