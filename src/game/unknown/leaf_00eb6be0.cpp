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

/* The import behind the stub at 0x14b03c8 (`jmp [0x16d8308]`), under its
 * address: its name is NOT verified (config/imports.base.txt names an import
 * by its NID, and the stub's NID was not read in round 2540E), so no name is
 * given to it. Two floats go in xmm0 and xmm1 and a float is read from xmm0
 * behind the call (0xeb7898 to 0xeb78a9). It is declared here until
 * tools/nid_names.py names it; then it is its library header's. */
extern "C" float FUN_014b03c8(float, float);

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
 * turn (0xeb7770).
 * With a node whose bit 0 is set and an entry whose +0x2c is not 4 (0xeb7775
 * to 0xeb778e; the other way, 0xebb64f, is not written) the emitter's flags
 * are read (0xeb7794). With bit 2 clear (`test al, 4; jne 0xeb7995`; that
 * arm is not written) and bit 6 set with bit 1 clear (`and eax, 0x42; cmp
 * eax, 0x40` at 0xeb77ac) the emitter's direction is added to the three
 * floats at +0x60 of the listener's frame (0xeb77cb to 0xeb7807); slot 13 is
 * called and, when its answer is not below 0, called again (0xeb781a,
 * 0xeb782e): neither answer is read after 0xeb7831. The sums go through the
 * frame's rows, the first and the third float of each (0xeb7831 to
 * 0xeb7894), the second answer negated (`vxorps` with the sign mask at
 * 0x1548e90, 0xeb789c), both to the import at 0x14b03c8; its answer times
 * the float at 0x14da114 (bytes 83 f9 22 3e: 0.15915494, one turn's
 * reciprocal) is given to FUN_00ed73d0 with the entry's handle, read behind
 * the import's call (0xeb78b1), and 1.0 (0x14da0fc), at 0xeb78bd.
 * An owner whose +0x5c is not negative (`js 0xeb84b1` at 0xeb78c6) has the
 * emitter's named values searched for "ragdoll_hit" (0xeb78cc to 0xeb798a:
 * the index an int, `movsxd rcx, r13d` at 0xeb7902, compared unsigned with
 * the count, `jb` at 0xeb798a; the element taken ahead of the static's
 * guard, 0xeb790d and 0xeb7911; the guard 0x5a8dd48 tested in every turn,
 * the static 0x5a8dd50 its own); the value of the one so named is read
 * through the array again (0xeb83ed to 0xeb8401), 0 when none is (0xeb78d5).
 * Unless the instance's state has bit 7 (FUN_00ed8100, `test al, 0x80` at
 * 0xeb8428) the value is given to FUN_00ed7b50 with the entry's handle, the
 * owner's and the owner's +0x5c (0xeb8443); below 0 the emitter's +0x68
 * becomes 1 (0xeb8458). The prints behind that store (0xeb844c to 0xeb84a1:
 * eleven "%d " of the state's bits and two of the text at 0x14b3b19, through
 * FUN_00c831d0) are not written.
 * Both ways meet at 0xeb84b1: a word of the frame is cleared (`mov dword
 * [rsp+0x270], 0`) and handed to FUN_00ed7980 with the entry's handle
 * (0xeb84ce): the instance's category flags, read again. That the meeting
 * is inside the arm of bit 2 clear is INFERRED: the other arm (0xeb7995) is
 * not read to its end. */
// NONMATCHING: the head, the "LoopEnd" message and its other arm, the start through the callback handler's call, the join's first test, the category and the request's first tests, the direction's angle, the "ragdoll_hit" value, the category flags read again (0xeb6be0 to 0xeb7995 and 0xeb83ed to 0xeb84d3 of 20,362 bytes, round 2540E): the four cleared locals of 0xeb7677 to 0xeb769c, the prints of 0xeb844c to 0xeb84a1, the arms at 0xeb7995 and 0xebb64f and the text from 0xeb84d3 are not written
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
    if (node && (node->unknown24 & 1) && entry->unknown2c != 4) {
        const int flags = emitter->flags;
        if (!(flags & 4)) {
            if ((flags & 0x42) == 0x40) {
                const SoundListenerFrame *frame = listener->unknown48;
                const float x = frame->offset.x + emitter->direction.x;
                const float y = frame->offset.y + emitter->direction.y;
                const float z = frame->offset.z + emitter->direction.z;
                /* slot 13 asked, and asked again when its answer is not
                 * below 0 (0xeb781a to 0xeb782e); neither answer is read
                 * after 0xeb7831 */
                if (emitter->FUN_000790c0() >= 0.0f)
                    emitter->FUN_000790c0();
                const float side = x * frame->rows[0].x + y * frame->rows[1].x +
                                   z * frame->rows[2].x + frame->rows[3].x;
                const float front = x * frame->rows[0].z + y * frame->rows[1].z +
                                    z * frame->rows[2].z + frame->rows[3].z;
                const float turn = FUN_014b03c8(side, -front) * 0.15915494f;
                FUN_00ed73d0(entry->handle(), turn, 1.0f);
            }
            if (owner->unknown5c >= 0) {
                float value = 0.0f;
                for (int i = 0; i < emitter->arrayA0.size(); ++i) {
                    Counted00d5d040 *param = emitter->arrayA0.at(i).get();
                    /* its guard (0x5a8dd48) is tested in every turn of the
                     * loop (0xeb7911): the static stands in the loop's body */
                    static Name D_5a8dd50("ragdoll_hit");
                    if (param->name == D_5a8dd50) {
                        value = emitter->arrayA0.at(i).get()->value;
                        break;
                    }
                }
                if (!(FUN_00ed8100(entry->handle()) & 0x80)) {
                    if (FUN_00ed7b50(entry->handle(), owner->handle, owner->unknown5c, value) < 0)
                        emitter->unknown68 = 1;
                }
            }
            u32 categories = 0;
            FUN_00ed7980(entry->handle(), &categories);
        }
    }
}
