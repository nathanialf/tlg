/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016c7c78.h"
#include "tlg_game_string01331840.h"

/* derived names: a message's three names held by value: the event, its
 * sender and its value */
struct Event00a2a410 { /* derived name */

    Event00a2a410(const Name &event, const Name &sender, const Name &value)
        : event(event), sender(sender), value(value)
    {
    }

    Name event;
    Name sender;
    Name value;
};

/* FUN_00a2a410: the state given, inverted with bit 0 of +0x28; when it is
 * the state held the time is cleared, else the frame's time (+0x19c of the
 * object at 0x5938c40) is counted and once it reaches the delay of the new
 * state that state is taken and, with bit 2, "Condition.<name>.enter" (or
 * ".leave") posted with the owner's name and the empty name */
// NONMATCHING: 578 bytes for 600, every block and call the base's in its order (the three copies,
// the event's own release before the dispatcher is read, the message, the two releases after);
// left: registers and spills from the event's interning on (the base keeps the event's index in
// r12 and its count's address in r15, spills the dispatcher to [rbp-0x1058] and the sender's index
// to [rbp-0x104c], frame 0x1038 for 0x1028). Posted as three local names (postMessage with the
// event a local) the event is released last, after the message. 2 compiles (round 1475B).
void Object016c7c78::update(int active, const Object016b9108 *owner) /* derived name */
{
    const int target = (unknown28 & 1) ? active == 0 : active;
    if (state == target) {
        time = 0.0f;
        return;
    }
    time += D_5938c40->unknown19c;
    if (target ? time >= enterTime : time >= leaveTime) {
        state = target;
        if (unknown28 & 4) {
            String01331840 text;
            FUN_01331840(&text, "Condition.%s.%s", name24.string(), target ? "enter" : "leave");
            const Event00a2a410 message(Name(text), owner->name, Name());
            D_5938c40->links->send(message.event, message.sender, message.value);
        }
    }
}
