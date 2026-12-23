/* src/include/tlg_game_emitters05938c40.h: the game's list of emitters, the
 * object at +0xf0 of the one at 0x5938c40 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_EMITTERS05938C40_H
#define TLG_GAME_EMITTERS05938C40_H

#include "tlg_types.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_node.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_object016be130.h"

/* derived names: the holder of the emitters' list: a mutex at +0x8 (cleared
 * by the constructor, the flag at +0x14 with it, 0xc334b1 to 0xc334c7) held
 * around a change, the list of the Object016be130 at
 * +0x18 (its lock at +0x4c: 0xe873f5). The same shape as the holder at
 * +0x100 (Object016ba8e0, tlg_game_object013b9d70.h). The other fields are
 * not traced. */
struct Emitters05938c40 { /* derived name */
    /* in line in FUN_00c32940 (0xc334ae to 0xc3354f): the members, then the
     * command "particle" registered unless there is one */
    Emitters05938c40();

    /* an emitter put in the list (Object016be130's constructor, FUN_00e871f0):
     * the reference comes by value (raised before the mutex at 0xe873b2,
     * dropped behind a null test after it at 0xe87510), the list taking one
     * of its own (0xe873d7). No address of the executable holds it: the
     * link joined it to its one caller */
    void add(AtomicRef0045c470<Object016be130> emitter) /* derived name */
    {
        lock8.lock();
        emitters.add(emitter.get());
        lock8.unlock();
    }

    u8 unknown0[0x8];
    Mutex00bed400 lock8;                         /* +0x8 */
    ObjectList00ce2900<Object016be130> emitters; /* +0x18 */
};

static_assert(__builtin_offsetof(Emitters05938c40, emitters) == 0x18, "Emitters05938c40::emitters");

#endif
