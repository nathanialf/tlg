/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016acbe8.h"

/* slot 15 of 0x16acbe8: with an object held at +0x210, its links taken out
 * of the list at 0x59396d0 (last first, each as many times as it is
 * counted: unlinkAll()'s loop over another list) and the reference
 * emptied; then the body's int at +0x58fc cleared */
void Object016acbe8::slot15(Pose0077bac0 *)
{
    if (const Object016bdb18 *linked = held210.get()) {
        if (linked->links.size() != 0) {
            Dispatcher00c644d0 *links = D_59396d0;
            for (int i = linked->links.size() - 1; i >= 0; --i) {
                const Link00c63970 &link = held210.get()->links.at(i);
                for (unsigned n = link.count; n != 0; --n)
                    FUN_00c63970(links, link.first, link.second, held210);
            }
        }
        held210.clear();
    }
    unknown68->unknown58fc = 0;
}

float Follow016acbe8::value() const
{
    const float share = unknown10 <= 1e-5f ? 1.0f : clampBetween(unknown14 / unknown10, 0.0f, 1.0f);
    /* the two ends are read behind the curve (0x76d8cc, 0x76d8e0; 0x76da31) */
    return eased(share) * (unknown20 - unknown1c) + unknown1c;
}
