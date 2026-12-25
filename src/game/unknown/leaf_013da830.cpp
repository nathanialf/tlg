/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query013da830.h"

/* derived name: not written (0x778 bytes); it reads the first value lane by lane (0xf91aa4 to
 * 0xf91ab1) and copies both whole (0xf91bc4, 0xf91bd2) */
void FUN_00f91500(Results013da830 *results, const Result013685a0 *hit, const Float4A *from,
                  const Float4A *to, int mode); /* derived name */

/* derived names: a query from the description's component or its second one,
 * made into a hit as FUN_013685a0 makes one and run into the results
 * (called by FUN_00f8d0c0, FUN_010532f0 and FUN_010a2e90 with two vectors on
 * their stack); mode 2 from a first component, else 1 */
void Results013da830::run(const QuerySource013da830 &source, const Vector4 &from, const Vector4 &to)
{
    clear();
    Result013685a0 hit;
    hit.clear(); /* the pair one quad, 0x13da897 */
    if (source.component) {
        hit.found = 1;
        hit.object = source.component;
        hit.point = source.point;
        hit.unknown40 = source.unknown30;
        hit.unknown50 = source.unknown40;
        hit.pair60.unknown0 = source.unknown50;
        hit.pair60.unknown4 = source.unknown54;
        hit.unknown68 = source.unknown58;
    } else if (source.component8) {
        hit.found = 1;
        hit.object = source.component8;
        hit.point = source.point;
        hit.unknown40 = source.unknown30;
        hit.range18 = source.range;
        hit.pair60.unknown0 = source.unknown50;
        hit.pair60.unknown4 = source.unknown54;
        hit.unknown68 = source.unknown58;
    }
    hit.setKind();
    FUN_00f91500(this, &hit, &from.floats(), &to.floats(), source.component ? 2 : 1);
}
