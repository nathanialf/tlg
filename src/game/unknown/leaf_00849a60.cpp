/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016aeff0.h"

/* derived names: the object's teardown, the first thing its destructor
 * does: the script global "EnvMgr_Startup" cleared, the references at +0xb0
 * and +0xc0 emptied, every link of the object at +0xe0 taken out, last
 * first, each as many times as it is counted, under a reference of its own
 * (the object read once, `mov rbx, [rbp-0x48]` at the top of the outer
 * loop; the links at +0xd0 of the game read before the count), the pointer
 * cleared, the references at +0x98 released with their block kept, and
 * +0xe8 cleared */
// NONMATCHING: 890 bytes for 890; 143/222 single-unit, 213/222 in a module with FUN_00c63970's
// draft (func_00c633b0.cpp; round 1413C, 1 compile): with that body known the release takes the
// pointer read first and the frame is the base's 0x38. Left: `this` lives in r15 in the base (r13
// here) and its spill to [rbp-0x50] sits before the null test of +0xe0 (0x849bcb), so the null
// path joins at the reload (0x849cd4); here the spill is inside the branch
void Object016aeff0::FUN_00849a60()
{
    FUN_00c89a10(D_5938c40->functions, "EnvMgr_Startup");
    heldb0.clear();
    heldc0.clear();
    if (Object016bdb18 *linked = linkede0) {
        Dispatcher00c644d0 *links = D_5938c40->links;
        AtomicRef0045c470<Object016bdb18> reference(linked);
        if (linked->links.size() != 0) {
            for (int i = linked->links.size() - 1; i >= 0; --i) {
                const Link00c63970 &link = linked->links.at(i);
                for (unsigned n = link.count; n != 0; --n)
                    FUN_00c63970(links, link.first, link.second, reference);
            }
        }
    }
    linkede0 = 0;
    refs98.removeAll();
    unknowne8 = 0;
}
