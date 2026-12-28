/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016b6b30.h"

extern AtomicRef0045c470<Object016b9108> D_5834440; /* derived name: func_00b654e0.cpp */

/* 0xb611a0: the spells stopped for good: ended, everything reset, the
 * pieces' lists given back, the receiver's links taken out of the list at
 * 0x59396d0 (last first, each as many times as it is counted, as
 * Object016acbe8's slot 15 does), then the parameters, the two effects and
 * the file's reference let go */
void Object016b6b30::FUN_00b611a0()
{
    end();
    reset();
    freePieces80.freeBlock();
    for (Array01343a80<Piece00b66bf0 *> &pieces : pieces98)
        pieces.freeBlock();
    const Object016bdb18 *linked = held1b8.get();
    if (linked && linked->links.size() != 0) {
        Dispatcher00c644d0 *links = D_59396d0;
        for (int i = linked->links.size() - 1; i >= 0; --i) {
            const Link00c63970 &link = held1b8.get()->links.at(i);
            for (unsigned n = link.count; n != 0; --n)
                FUN_00c63970(links, link.first, link.second, held1b8);
        }
    }
    held48e10.clear();
    held48df0.clear();
    held48de0.clear();
    D_5834440.clear();
}
