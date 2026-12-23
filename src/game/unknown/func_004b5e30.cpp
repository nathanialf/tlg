/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_rotation.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004b5e30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d8250(D_15cb5dd, false);
Name D_57d8254(D_15cb5e6, false);

/* derived names: the constructor of SoldierTargetInfo (FUN_004b4ea0, called by
 * its creator FUN_004b4d40): the reference and the flags cleared in one
 * 16-byte store, the float at +0x64 and the four flags at +0x84 cleared; then the body empties the
 * reference by compare-and-swap and sets the fields in the base's order,
 * the vector at +0x40 set lane by lane from this file's VECTOR_Z (two
 * 64-bit loads of 0x57d8120, four 32-bit stores). */
SoldierTargetInfo::SoldierTargetInfo(const Name &name)
    : Object016b9108(name), recognitionFlags(0), aiRecognitionFlags(0), value64(0.0f),
      unknown84(false), unknown85(false), unknown86(false), taken87(false)
{
    soldierTarget.clear();
    unknown70 = 0;
    unknown78 = 0;
    unknown74 = -HUGE_VALF;
    unknown60 = -HUGE_VALF;
    unknown68 = 0;
    unknown6c = 0;
    precedingCount = 0;
    unknown80 = 0;
    place88.x = 0.0f;
    place88.y = 0.0f;
    position = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    setLanes(unknown40, VECTOR_Z);
}

/* The link inlines both into every caller and drops them (config/inlined.base.txt). They are no
 * inline functions: FUN_0043c7b0's inner loop is split on its node (0x43cd00, 0x43cf40), which the
 * unit's passes do while it is small, with calls in it, and it chooses between the two positions
 * again at each use (0x43cd93, 0x43ceb1). */
const Float4A &SoldierTargetInfo::worldPosition() const /* derived name */
{
    if (recognitionFlags & 0x80)
        return position;
    return soldierTarget.get()->position;
}

bool SoldierTargetInfoManager::takes(const Object016b85e0 *node) const /* derived name */
{
    bool same;
    if (unknown88 < 0.0f) {
        same = false;
    } else if (!nodeTakenIs(node, &same)) {
        const bool found = targetTakenIs(node, &same);
        same &= found;
    }
    return same;
}
