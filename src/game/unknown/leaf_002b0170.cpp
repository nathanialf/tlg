/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_string01331840.h"

/* FUN_002b0170: with a reference and a name at +0x29c, the events
 * "Marker.<name>.enter" and "Marker.<name>.leave" linked to the reference
 * (the two texts formatted first), then the name kept at +0x2a0 */
// NONMATCHING: single-unit and in a mini with func_00503fb0.cpp and func_00c633b0.cpp 54/157,
// 715 bytes against 592, the rest the base's order: each text's name is read back after the
// call and the empty second name released (the base keeps the index in ebx and drops the
// empty name's release: FUN_00c633b0 takes the names nocapture in the base's link, as
// leaf_004eadf0.cpp's note finds in the whole module); registers r12/r15 exchanged
void Object016a7ea8::linkMarker(AtomicRef0045c470<Object016bdb18> &reference)
{
    if (!reference.get() || !name29c.index)
        return;
    String01331840 enter;
    FUN_01331840(&enter, "Marker.%s.enter", name29c.string());
    String01331840 leave;
    FUN_01331840(&leave, "Marker.%s.leave", name29c.string());
    FUN_00c633b0(D_5938c40->links, Name(enter), Name(), reference);
    FUN_00c633b0(D_5938c40->links, Name(leave), Name(), reference);
    name2a0 = name29c;
}

/* FUN_002b03c0: with a reference and a name kept at +0x2a0, the events
 * "Marker.<name>.enter" and "Marker.<name>.leave" taken out of the
 * reference's links, then the name emptied */
// NONMATCHING: single-unit 27/152, 702 bytes against 580: the base releases each event's name right
// after its call, before the next is made (temporaries: FUN_00c63970 taking `const Name &`
// would give it, a signature change over its 13 callers), keeps each index in ebx across the
// call and drops no reference for the empty second names (readonly arguments, inferable once
// FUN_00c63970's body is in the module, as leaf_00b48ef0.cpp); here the locals live to the end
void Object016a7ea8::unlinkMarker(AtomicRef0045c470<Object016bdb18> &reference)
{
    if (!reference.get() || !name2a0.index)
        return;
    String01331840 enter;
    FUN_01331840(&enter, "Marker.%s.enter", name2a0.string());
    String01331840 leave;
    FUN_01331840(&leave, "Marker.%s.leave", name2a0.string());
    Name enterEvent(enter);
    Name none;
    FUN_00c63970(D_5938c40->links, &enterEvent, &none, &reference);
    Name leaveEvent(leave);
    Name none2;
    FUN_00c63970(D_5938c40->links, &leaveEvent, &none2, &reference);
    name2a0 = Name();
}
