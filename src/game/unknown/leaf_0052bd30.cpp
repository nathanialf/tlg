/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016ab238.h"
#include "tlg_game_object016b7c98.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_string01331840.h"

/* slot 15 of the vtable at 0x16ab238 (0x16ab2c0), of the component the
 * executable registers as "CharacterAnimationExt" (FUN_00523080): the
 * markers ("AnimationMarker", tlg_game_object016b7c98.h) it posted last
 * against the ones its member holds now. Each one gone is posted as
 * "Marker.<marker>.leave", each new one as "Marker.<marker>.enter", with
 * the node's name and the marker's argument, to the dispatcher at +0xd0 of
 * the object at 0x5938c40, as a copy of a message made in the call (the
 * dispatcher read before the text's name is made, the three names copied
 * into the message after their addresses are read: 0x52be98 to 0x52bf2c);
 * while "isSoundMarkerOff" is set the markers named "Sound" are not posted.
 * Then, under the lock, the member's markers become the ones posted. */
// NONMATCHING: 1991 bytes of 1991, 427 of 463 (mini with leaf_00a7b920.cpp, func_00c14bc0.cpp;
// round 1848C, 4 compiles; 427 under D119 to D121, round 2012C): scheduling only, the same in both loops: the spills of the names'
// indexes (-0x1084, -0x1090) and of the object (-0x1068, before the lock's cmpxchg) placed before
// the lock-prefixed instructions in the base, after the next instruction here (class S,
// spills.md), and the second name's shifted index in rax there, rcx here
void Object016ab238::slot15()
{
    const Array01343a80<Ref00503fb0<Object016b9108>> &markers = member46a0.markers368;
    const unsigned leaving = references4dc0.size();
    for (unsigned i = 0; i < leaving; ++i) {
        const Ref00503fb0<Object016b9108> &reference = references4dc0.at(i);
        if (markers.indexOf(reference) >= 0)
            continue;
        if (isSoundMarkerOff &&
            static_cast<Object016b7c98 *>(reference.get())->marker == Name("Sound", false))
            continue;
        String01331840 text;
        FUN_01331840(&text, "Marker.%s.leave",
                     static_cast<Object016b7c98 *>(reference.get())->marker.string());
        D_5938c40->links->sendCopy(Object016a7620(
            Name(text), node->name, static_cast<Object016b7c98 *>(reference.get())->eventArg));
    }
    const unsigned entering = markers.size();
    for (unsigned i = 0; i < entering; ++i) {
        const Ref00503fb0<Object016b9108> &reference = markers.at(i);
        if (references4dc0.indexOf(reference) >= 0)
            continue;
        if (isSoundMarkerOff &&
            static_cast<Object016b7c98 *>(reference.get())->marker == Name("Sound", false))
            continue;
        String01331840 text;
        FUN_01331840(&text, "Marker.%s.enter",
                     static_cast<Object016b7c98 *>(reference.get())->marker.string());
        D_5938c40->links->sendCopy(Object016a7620(
            Name(text), node->name, static_cast<Object016b7c98 *>(reference.get())->eventArg));
    }
    references4dc0.lock.lock();
    references4dc0 = markers;
    references4dc0.lock.unlock();
}
