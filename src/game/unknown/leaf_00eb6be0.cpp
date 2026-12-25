/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_object00eb3c90.h"
#include "tlg_game_object00f0e560.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ba7c0.h"
#include "tlg_game_object016ba7f8.h"
#include "tlg_game_object016d3628.h"
#include "tlg_game_soundlistenerext.h"
#include "tlg_sndx.h"

/* derived names: one emitter's turn in the sound manager's pass over its
 * emitters' list (called once, 0xebd4a2 in FUN_00ebbba0). An emitter that
 * has been given up (+0x68 set) or whose state at +0x6c is past 2 (an
 * unsigned compare, `jb` at 0xeb6c1f) is put on the ended list under the
 * name "standalone" (FUN_00eb6660, 0xeb6c5f) and handed to FUN_00c5a160
 * (0xeb6c9a); nothing is given back (eax is not set ahead of the one `ret`,
 * 0xeb6cbf).
 * An emitter with a sound whose owner holds a handle of the runtime
 * (0xeb6cc0 to 0xeb6cd7) keeps one entry of the manager's list at +0x2a8 for
 * that owner: an entry made for another owner is marked and deleted
 * (0xeb6ce3 to 0xeb6d04), a new one built in line (0xeb6d07 to 0xeb6d95: the
 * list entry's constructor and Object016beae0's). An entry whose handle is
 * -5 ends the turn (0xeb6d9e). The listener is the emitter's own, else the
 * manager's, else the world's (0xeb6da7 to 0xeb6dd5); one without the word
 * at +0x48 ends the turn (0xeb6dea). The three are typed members, not
 * look-ups, and meet in one load with no adjustment (0xeb6ddb): each is a
 * SoundListenerExt at its declaration (the emitter's +0x50, the manager's
 * +0x160, the world's +0x2d8).
 * An entry with no handle (`js 0xeb7039` at 0xeb6dfa) starts the sound:
 * request 3 of the owner's resource played, by the emitter's soundFx when
 * it names one (FUN_00ed6c20, 0xeb7062) and by its place otherwise
 * (FUN_00ed6a80, 0xeb7076); the instance's handle is stored in the entry at
 * once (0xeb707d) and, when it is none, the emitter is put on the ended
 * list under its own name (slot 11, 0xeb726b; FUN_00eb6660, 0xeb7277) and
 * the turn ends (0xeb72be). Else the handle is stored again with the second
 * handle's -1 and the three stores of +0x34 (0xeb7089 to 0xeb70a1), and an
 * emitter with an xfade has the instance's crossfader set by name
 * (sceSndxInstanceSetXfaderByName in line, 0xeb70b4 to 0xeb74b6), the
 * entry's second handle then the emitter's xfadeIdx (0xeb74bb, 0xeb74c0).
 * The instance of the entry's handle, read again (0xeb74c4), is then given
 * the runtime's callback FUN_00eb6840 with the emitter as its argument
 * (sceSndxInstanceSetCallbackHandler in line, 0xeb74c4 to 0xeb75ea).
 * An entry with
 * a handle whose instance has state bit 8 set (FUN_00ed8100, 0xeb6e08, `test
 * ah, 1`) gives its sound back (0xeb6e16 to 0xeb6e59); a looping emitter
 * then posts "LoopEnd" (0xeb6e75 to 0xeb6f4a), the entry's +0x2c cleared
 * and the emitter's request set while the message lives (0xeb6f5f,
 * 0xeb6f67). One that does not loop (`je 0xeb72c3` at 0xeb6e6f) is put on
 * the ended list under its own name (0xeb72d5, 0xeb72e1); when the entry's
 * +0x2c is 2 the emitter's function at +0x58 is called with 1 if there is
 * one (0xeb732c to 0xeb7345), and the entry's +0x2c becomes 4 (0xeb7347).
 * Every arm that goes on meets at 0xeb75f2: an emitter with no node, or
 * whose node has bit 0 of its +0x24 clear (`test byte [r13+0x24], 1` at
 * 0xeb75fc), has its request cleared, the entry's handle handed to
 * FUN_00ed5e10 (0xeb7613) and the entry's +0x2c cleared (0xeb7618).
 * An emitter whose category_id is 0 gets it from the instance's category
 * flags (FUN_00ed7980, 0xeb7637): 1 with bit 15 (`test ah, 0x80` at
 * 0xeb7643), 2 with bit 17 or 18 (`test eax, 0x60000` at 0xeb7648), 3
 * otherwise. The request is read and cleared (0xeb76a7, 0xeb76af). With a
 * request other than 1, 2, 4 and 6 (`mov eax, 0x56; bt eax, ecx` at
 * 0xeb76c0) the entry's +0x2c decides: 0 or 5 ends the turn (`je 0xebba51`
 * at 0xeb76d4 and 0xeb76dd, the way out through 0xeb6c9f); 4 puts the
 * emitter on the ended list under its own name (slot 11 at 0xeb76fe,
 * FUN_00eb6660 at 0xeb770a), calls the function at +0x58 as above
 * (0xeb774d to 0xeb7766), makes the entry's +0x2c 5 (0xeb7768) and ends the
 * turn (0xeb7770). */
// NONMATCHING: the head, the "LoopEnd" message and its other arm, the start through the callback handler's call, the join's first test, the category and the request's first tests (0xeb6be0 to 0xeb7775 of 20,362 bytes, round 2538E): the four cleared locals of 0xeb7677 to 0xeb769c and the text from 0xeb7775 are not written
void Object00eb3c90::FUN_00eb6be0(Object016ba7f8 *emitter) /* derived name */
{
    if (emitter->unknown68 != 0 || emitter->unknown6c >= 3) {
        FUN_00eb6660(emitter, Name("standalone"));
        FUN_00c5a160(emitter);
        return;
    }
    Object016ba7c0 *sound = emitter->Sound.get();
    if (!sound)
        return;
    Owner016beae0 *owner = sound->signal48;
    if (!owner || owner->handle < 0)
        return;
    Object016beae0 *entry = emitter->unknown48;
    if (!entry || entry->owner != owner) {
        if (entry) {
            emitter->unknown48 = 0;
            entry->unknown8 = 1;
            delete entry;
        }
        entry = new Object016beae0(&entries2a8, owner);
        emitter->unknown48 = entry;
    }
    const int handle = entry->handle();
    if (handle == -5)
        return;
    SoundListenerExt *listener = emitter->SoundListenerExt.get();
    if (!listener) {
        listener = unknown160;
        if (!listener) {
            listener = D_5938c40->world->camera2d8.get();
            if (!listener)
                return;
        }
    }
    if (!listener->unknown48)
        return;
    if (handle < 0) {
        const int instance = emitter->soundFx.index != 0
                                 ? FUN_00ed6c20(owner->handle, emitter->soundFx.string(), 3)
                                 : FUN_00ed6a80(owner->handle, 3);
        entry->sound.id = instance;
        if (instance < 0) {
            FUN_00eb6660(emitter, emitter->FUN_0057e840());
            return;
        }
        /* the handle stored a second time, with the reset of what goes with
         * it (`mov [r14+0xc], ebx` at 0xeb707d and again at 0xeb7089) */
        entry->sound.id = instance;
        entry->other28.id = -1;
        entry->unknown34 = -2;
        memset(entry->unknown35, -1, sizeof(entry->unknown35));
        entry->unknown37 = -1;
        if (emitter->xfade.index != 0) {
            if (sceSndxInstanceSetXfaderByName(instance, emitter->xfadeIdx, owner->handle,
                                               emitter->xfade.string()) >= 0)
                entry->other28.id = emitter->xfadeIdx;
        }
        sceSndxInstanceSetCallbackHandler(entry->handle(), FUN_00eb6840, emitter);
    } else if (FUN_00ed8100(handle) & 0x100) {
        entry->releaseSound();
        if (emitter->loop != 0) {
            Object016d3628 message(*emitter, "LoopEnd", 0);
            D_5938c40->links->sendCopy(message);
            entry->unknown2c = 0;
            emitter->unknownD0 = 1;
        } else {
            FUN_00eb6660(emitter, emitter->FUN_0057e840());
            if (entry->unknown2c == 2 && emitter->unknown58)
                emitter->unknown58(emitter, 1);
            entry->unknown2c = 4;
        }
    }
    Object016b85e0 *node = emitter->node;
    if (!node || !(node->unknown24 & 1)) {
        emitter->unknownD0 = 0;
        FUN_00ed5e10(entry->handle());
        entry->unknown2c = 0;
    }
    if (emitter->category_id == 0) {
        u32 flags;
        FUN_00ed7980(entry->handle(), &flags);
        if (flags & 0x8000)
            emitter->category_id = 1;
        else if (flags & 0x60000)
            emitter->category_id = 2;
        else
            emitter->category_id = 3;
    }
    const int request = emitter->unknownD0;
    emitter->unknownD0 = 0;
    switch (request) {
    case 1:
    case 2:
    case 4:
    case 6:
        break;
    default:
        if (entry->unknown2c == 0 || entry->unknown2c == 5)
            return;
        if (entry->unknown2c == 4) {
            FUN_00eb6660(emitter, emitter->FUN_0057e840());
            if (entry->unknown2c == 2 && emitter->unknown58)
                emitter->unknown58(emitter, 1);
            entry->unknown2c = 5;
            return;
        }
        break;
    }
}
