/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collection00214e10.h"
#include "tlg_game_result013685a0.h"
#include "tlg_game_vector.h"

/* derived names: the caller's description of the hit a query starts from:
 * a component, or a second one that comes with a range */
struct QuerySource013da830 {    /* derived name */
    Object01343880 *component;  /* +0x0: preferred */
    Object01343880 *component8; /* +0x8: used when there is no first */
    Range013da830 range;        /* +0x10: taken with the second */
    Float4A point;              /* +0x20 */
    Float4A unknown30;          /* +0x30 */
    Float4A unknown40;          /* +0x40: taken with the first */
    int unknown50;              /* +0x50 */
    int unknown54;              /* +0x54 */
    float unknown58;            /* +0x58 */
};

/* derived name: the results, the mode of the query and the set FUN_00214e10
 * empties */
struct Results013da830 { /* derived name */

    void clear()
    {
        mode = 0;
        FUN_00214e10(&set);
    }

    void run(const QuerySource013da830 &source, const Vector4 &from, const Vector4 &to);

    int mode; /* +0x0: FUN_00f91500 stores its last argument (0xf91532) */
    u8 unknown4[0xc];
    Object00214e10 set; /* +0x10 */
};

/* derived name: not written (0x778 bytes) */
void FUN_00f91500(Results013da830 *results, const Result013685a0 *hit, const Vector4 *from,
                  const Vector4 *to, int mode); /* derived name */

/* derived names: a query from the description's component or its second one,
 * made into a hit as FUN_013685a0 makes one and run into the results
 * (called by FUN_00f8d0c0, FUN_010532f0 and FUN_010a2e90 with two vectors on
 * their stack); mode 2 from a first component, else 1 */
void Results013da830::run(const QuerySource013da830 &source, const Vector4 &from, const Vector4 &to)
{
    clear();
    Result013685a0 hit;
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
    FUN_00f91500(this, &hit, &from, &to, source.component ? 2 : 1);
}
