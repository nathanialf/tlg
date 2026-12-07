/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted007262a0.h"
#include "tlg_game_object016aa8e0.h"
#include "tlg_game_string01331840.h"

/* derived name: the class's name in the events' names ("GameObject.%s";
 * func_004fe0b0.cpp defines it) */
extern Name D_57d9b3c;
/* derived name: the name of the kind of sender the volume counts
 * (func_004fe0b0.cpp defines it) */
extern Name D_57d9b40;
extern const Type00503fb0 *D_581cb60; /* derived name: the senders' type */

/* derived names: slot 25 of the vtable at 0x16aa8e0 (its pointer at
 * 0x16aa9b8), Object016aa6e0's slot 25 (leaf_004e82d0.cpp) over this
 * class's names at +0x258: a message named "GameObject.<class>.enterVolume"
 * from a sender of the type D_581cb60 points to whose slot 16 names the
 * kind D_57d9b40 adds the sender's name once; one named "...leaveVolume"
 * from such a sender takes it out. */
// NONMATCHING: FUN_004e82e0's residual (leaf_004e82d0.cpp): the base calls slot 16 through a
// null object on each miss of the sender's lookup; here the misses are dropped as undefined.
void Object016aa8e0::slot25(Message016aaa40 *const *message)
{
    String01331840 enter;
    FUN_01331840(&enter, "GameObject.%s.enterVolume", D_17ac870[D_57d9b3c.index].string0);
    if ((*message)->name == Name(enter)) {
        Counted007262a0 *sender = findNamed<Counted007262a0>((*message)->sender, D_581cb60);
        if (sender->slot16() == D_57d9b40)
            names258.addUnique((*message)->sender);
    }
    String01331840 leave;
    FUN_01331840(&leave, "GameObject.%s.leaveVolume", D_17ac870[D_57d9b3c.index].string0);
    if ((*message)->name == Name(leave)) {
        Counted007262a0 *sender = findNamed<Counted007262a0>((*message)->sender, D_581cb60);
        if (sender->slot16() == D_57d9b40) {
            int index = names258.indexOf((*message)->sender);
            if (index >= 0)
                names258.removeAt(index);
        }
    }
}
