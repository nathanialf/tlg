/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_grid0097bb30.h"

/* derived name: the ratios of the neck and the head held up by the support's registered blend rates while it escapes;
 * whether they were. It has no address of its own. INFERRED as a member of the support's class, all of whose reads are of
 * its fields (0x112da8e to 0x112db38), and as a function of another unit, from its one call in FUN_0112bcd0: the caller
 * takes the two results back as words, on every way, and makes a pair of them behind the join alone (0x112da7c, 0x112da8a,
 * 0x112db49 to 0x112db58), as where its unit has not seen what writes them */
int Grid0097bb30::holdEscapeRatios(float &neck, float &head) const
{
    if (unknown910 != 1 || unknown914 != 1 || aiStatus != 4)
        return 0;
    if (adjustNeckCurrentTime > 0.0f || unknown884 > 0.0f) {
        neck = clampTo(neck, escapePositionBlendRate, 1.0f);
        head = clampTo(head, escapeRotationBlendRate, 1.0f);
        return 1;
    }
    return 0;
}
