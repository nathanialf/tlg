/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016c1b78.h"
#include "tlg_sce_kernel.h"

/* derived names: an event flag deleted with its holder (0x11e59ad: `mov
 * rdi, [rbx]; test rdi, rdi; je; call sceKernelDeleteEventFlag`, then the
 * storage) */
struct EventFlag011e5830 { /* derived name */

    ~EventFlag011e5830()
    {
        if (handle)
            sceKernelDeleteEventFlag(handle);
    }

    SceKernelEventFlag handle;
};

/* derived names: what the pointer at +0x220 of the class below leads to:
 * the objects at +0xaf20 and +0xaf30 are deleted and their pointers cleared
 * by the class's destructor while it is active. The rest is not traced. */
struct World011e5830 { /* derived name */
    u8 unknown0[0xaf20];
    Owned00f71430 *ownedaf20; /* +0xaf20 */
    u8 unknownaf28[0x8];
    EventFlag011e5830 *flagaf30; /* +0xaf30 */
};

/* derived names: what the pointer at +0x218 of the class below leads to: the
 * five counted references its pointer at +0x270 leads to are emptied by
 * the class's destructor while it is active, the pointers read again for
 * each (0x11e5a50). The rest is not traced. */
struct RefsOwner011e5830 { /* derived name */
    u8 unknown0[0x270];
    AtomicRef0045c470<Object016b9108> *refs270; /* +0x270 */
};

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x1e8 and empties the reference at +0x290;
 * then the members are released, last first, and the base's destructor
 * FUN_00c1b7f0 runs as a tail call. FUN_011e5e30, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016c1b78::~Object016c1b78()
{
    if (registry)
        registry->remove(this);
    if (active1e8 != 0) {
        ref290.clear();
        /* the pointer read once: the base keeps it in r15 across both
         * deletes (0x11e5997 to 0x11e5a31) */
        World011e5830 *world = world220;
        delete world->flagaf30;
        world->flagaf30 = 0;
        delete world->ownedaf20;
        world->ownedaf20 = 0;
        for (int i = 0; i < 5; ++i)
            owner218->refs270[i].clear();
        active1e8 = 0;
    }
    held.clear();
}
