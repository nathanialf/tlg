/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component0043c0c0.h"

/* derived names: the position the soldier (tlg_game_component0043c0c0.h)
 * keeps at +0x280: its target's (+0x40 of its record at +0x350) while that
 * target is shown (Target0043c0c0::shown), its own at +0x50 otherwise.
 * Called by FUN_00ac0fe0 and FUN_00ac8170. */
// NONMATCHING: the flag tests. The base reads +0x5c before +0x58, tests
// bit 0 of +0x58 in a block of its own and the rest as one value,
// `(recognitionFlags & 0x100) | (aiRecognitionFlags & 3)` (too many instructions for SimplifyCFG
// to fold into the bit 0 test's branch); this build folds bit 0 and bit 8
// into one test (`and 0x101; cmp 1`). The copy's target is formed once
// (`lea rax, [r14+0x280]`) in the base; 176 bytes against 175. Round 1216E: the bit 8 / bits 0-1
// test as an inline `suppressed()` of its own gives 190 bytes (21/64); not the form.
void FUN_00430580(Component0043c0c0 *soldier) /* derived name */
{
    TargetInfo0043c0c0 *record = soldier->targetInfo;
    if (record->target40 && record->target40->shown() && record->target40)
        soldier->shownPosition = record->target40->worldPosition();
    else
        soldier->shownPosition = soldier->pos;
}
