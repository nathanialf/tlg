/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_subcharacterproxyext.h"
#include "tlg_game_links00c63970.h"

/* derived name: with an object held at +0xe8, its links taken out of the
 * list at 0x59396d0 (last first, each as many times as it is counted, as
 * Object016acbe8's slot 15 does) and the reference emptied */
void FUN_007b2c00(SubCharacterProxyExt *self)
{
    if (const Object016bdb18 *linked = self->unknowne8.get()) {
        if (linked->links.size() != 0) {
            Dispatcher00c644d0 *links = D_59396d0;
            for (int i = linked->links.size() - 1; i >= 0; --i) {
                const Link00c63970 &link = self->unknowne8.get()->links.at(i);
                for (unsigned n = link.count; n != 0; --n)
                    FUN_00c63970(links, link.first, link.second, self->unknowne8);
            }
        }
        self->unknowne8.clear();
    }
}
