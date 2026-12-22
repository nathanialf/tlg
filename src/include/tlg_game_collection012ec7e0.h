/* src/include/tlg_game_collection012ec7e0.h: a member of the classes whose
 * vtables are at 0x16c0ed8 and 0x16c3600 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_COLLECTION012EC7E0_H
#define TLG_GAME_COLLECTION012EC7E0_H

#include "tlg_game_collection00214e10.h"
#include "tlg_game_frame.h"

/* derived names: the 0x330-byte member of the classes whose destructors are
 * 0x12ec7e0 (four from +0x5e0) and 0x10351b0 (two from +0x1190): its
 * destructor clears the count at +0x0 and resets the object at +0x10 before
 * that object's destructor runs (0x12ecb21: `mov dword [r14+0xf70], 0`, then
 * FUN_00214e10 and FUN_002150c0 on +0xf80), as Collection013f9340's
 * (leaf_013f9340.cpp). */
struct Collection012ec7e0 { /* derived name */

    /* inlined four times in FUN_012ec160: the member, the frames, then the
     * collection emptied (the count, then the call: 0x12ec417, 0x12ec421) */
    Collection012ec7e0() : unknown10(0, 0)
    {
        clear();
    }

    ~Collection012ec7e0()
    {
        clear();
    }

    void clear() /* derived name */
    {
        count0 = 0;
        FUN_00214e10(&unknown10);
    }

    int count0; /* +0x0 */
    u8 unknown4[0xc];
    Object00214e10 unknown10; /* +0x10 */
    Frame016c1128 frames[3];  /* +0x2d0 */
};

#endif
