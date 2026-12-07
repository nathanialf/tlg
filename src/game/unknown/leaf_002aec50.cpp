/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7ea8.h"

/* FUN_002aec50, the destructor (tlg_game_object016a7ea8.h): no body of its
 * own; the members' destructors run last first and the base's follows */
Object016a7ea8::~Object016a7ea8() {}

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* FUN_002afe60 (tlg_game_object016a7ea8.h): the event's object found as the
 * mode says, its entry copied and taken out of the array; when no other
 * entry is the object's and the volume has no name at +0x29c or the flag
 * 0x20, the entry is told under the name at +0x2b0 */
// NONMATCHING: 755 bytes for 771 in a mini with func_00cbb000.cpp (3 compiles, rounds 1397B and
// 1402B): the mode's tests now run 3, 1, 0 as the base's (case 0 and 3 written first, cookbook 3702);
// the mini reads the thread's flag through __tls_get_addr (a call; the whole module adds fs:0 to a
// GOT offset, as leaf_00a927d0.cpp's), which moves the registers and the frame (0x18 for 0x28): next,
// the whole module's object
void Object016a7ea8::FUN_002afe60(const Event002afe60 *event)
{
    if (!event || (unknown24 & 0x80))
        return;
    Object016b9108 *object;
    switch (mode280) {
    case 0:
    case 3:
        if (!event->holder)
            return;
        object = event->holder->object;
        break;
    case 1:
        object = findNamed<Object016b9108>(event->name14, D_5939080);
        break;
    default:
        return;
    }
    if (!object)
        return;
    for (unsigned i = 0; i < entries268.size(); ++i) {
        if (entries268.at(i).second == object->name && entries268.at(i).object == object) {
            Entry entry = entries268.at(i);
            entries268.removeAt(i);
            for (unsigned j = 0; j < entries268.size(); ++j)
                if (entries268.at(j).second == object->name && entries268.at(j).object == object)
                    return;
            if (!name29c.index || (flags288 & 0x20))
                FUN_002af640(name2b0, &entry);
            return;
        }
    }
}
