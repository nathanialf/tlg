/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_object016c7268.h"
#include "tlg_game_string01331840.h"

/* func_00c64800.cpp's name the script's text is posted under */
extern Name D_59396f8;

/* derived name: what a volume's events end in, by slot 46's kind (named by
 * 0x83e3bf alone) */
static const char *const D_16aeec0[2] = {"enter", "leave"};

/* derived names: the volume's event and the object's, each with the sender's
 * name first. Each keeps the event's name in a local of its own: the
 * dispatcher is read behind it (0x83e434, 0x83e61e), post() takes a copy, and
 * the local is given up last, ahead of the next text (0x83e5a5, 0x83e7b1).
 * That these are two functions is inferred: one function for both stays a
 * call here, where the base has both in line */
static void postVolumeEvent(const String01331840 &text, const Object016aed28 *volume,
                            const Object016b85e0 *node)
{
    Name event(text);
    D_5938c40->links->post(event, volume->name, node->name);
}

static void postObjectEvent(const String01331840 &text, const Object016b85e0 *node,
                            const Object016aed28 *volume)
{
    Name event(text);
    D_5938c40->links->post(event, node->name, volume->name);
}

/* derived names: slot 46 of the class at 0x16aed28 (FUN_0083e370): an object
 * has entered the volume (kind 0) or left it (1). With bit 2 of its flags
 * the volume posts "Volume.<Tag>.enter" (or leave) with its own name and the
 * node's, and "GameObject.<Filter>.enter" with the two the other way round;
 * then the script's function "OnEnter" or "OnLeave" names, when there is
 * one, is called with both names' strings, posted as a text message under
 * the name at 0x59396f8 (as FUN_002af640 posts its own). Nothing without the
 * object or its node */
// NONMATCHING: 1711 bytes of 1712, 379 instructions of 379, every block and call the base's (mini of
// 60 units, round 2510C, 2 compiles). Left, in the two event messages alone: the name table's address
// is read from r13 at 0x83e465 and 0x83e473, from rcx here; the shifts and the message's move to rsi
// stand ahead of the first member's `lock inc` (0x83e4c3, 0x83e4c7) and here behind it, and in the
// second message the event's index is loaded behind it (0x83e6bb), here ahead of its store
void Object016aed28::slot46(int kind, GameObjectExt *object)
{
    if (!object)
        return;
    Object016b85e0 *node = object->node;
    if (!node)
        return;
    if (unknown4f8 & 4) {
        const char *action = D_16aeec0[kind];
        postVolumeEvent(String01331840("Volume.%s.%s", name54c.string(), action), this, node);
        postObjectEvent(String01331840("GameObject.%s.%s", name540.string(), action), node, this);
    }
    const Name &function = kind == 0 ? name544 : name548;
    if (function.index) {
        String01331840 call("%s(\"%s\",\"%s\")\n", function.string(), name.string(),
                            node->name.string());
        Object016c7268 message(D_59396f8, Name(), Name(), call.text);
        D_5938c40->links->sendCopy(message);
    }
}
