/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted007262a0.h"
#include "tlg_game_object016aa6e0.h"
#include "tlg_game_string01331840.h"

/* derived name: slot 8 of the vtable at 0x16aa6e0 (stored by FUN_004e7e20
 * FUN_004e8070): nothing of its own, the base's slot 8
 * (Object016aaa40's, 0x5016d0) as a tail call */
void Object016aa6e0::slot8()
{
    Object016aaa40::slot8();
}

/* derived name: the class's name in the events' names ("GameObject.%s";
 * func_004eb0a0.cpp defines it) */
extern Name D_57d94ec;
/* derived name: the name of the kind of sender the volume counts
 * (func_004eb0a0.cpp defines it) */
extern Name D_57d94f0;
extern const Type00503fb0 *D_581cb60; /* derived name: the senders' type */

/* derived names: slot 25 of the vtable at 0x16aa6e0 (its pointer at
 * 0x16aa7b8): a message named "GameObject.<class>.enterVolume" from a
 * sender of the type D_581cb60 points to whose slot 16 names the kind
 * D_57d94f0 adds the sender's name to the names at +0x1a8 once; one named
 * "...leaveVolume" from such a sender takes it out. The two texts are
 * locals of the function, the names temporaries (as slot 29's,
 * leaf_004eadf0.cpp). */
// NONMATCHING: a mini with func_00503fb0.cpp: 30/278, 1009 bytes for 1079. The base keeps the
// sender's lookup whole (the type's null test, the record's, the thread flag) and calls slot 16
// through a null object on each miss (`xor edi, edi` at 0x4e83b1, 0x4e83c5, 0x4e83ea); here the
// misses pass null to the slot's load and SimplifyCFG drops them as undefined, so the lookup is
// the type walk alone. Which source keeps the misses is not known. The texts' frame is 0x2028
// (base 0x2018).
void Object016aa6e0::slot25(Message016aaa40 *const *message)
{
    String01331840 enter;
    FUN_01331840(&enter, "GameObject.%s.enterVolume", D_17ac870[D_57d94ec.index].string0);
    if ((*message)->name == Name(enter)) {
        Counted007262a0 *sender = findNamed<Counted007262a0>((*message)->sender, D_581cb60);
        if (sender->slot16() == D_57d94f0)
            names1a8.addUnique((*message)->sender);
    }
    String01331840 leave;
    FUN_01331840(&leave, "GameObject.%s.leaveVolume", D_17ac870[D_57d94ec.index].string0);
    if ((*message)->name == Name(leave)) {
        Counted007262a0 *sender = findNamed<Counted007262a0>((*message)->sender, D_581cb60);
        if (sender->slot16() == D_57d94f0) {
            int index = names1a8.indexOf((*message)->sender);
            if (index >= 0)
                names1a8.removeAt(index);
        }
    }
}
