/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7948.h"

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the scene node's destructor FUN_00c55550
 * runs as a tail call. FUN_00822ad0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016c7948::~Object016c7948() {}

/* derived names: the record at +0x68 of the object the pointer at 0x57c9390
 * holds and the object at its +0xc8, as slot 11 reads them (leaf_00822740.cpp
 * reads the object's name at +0xc4) */
struct Current00822e90 { /* derived name */
    u8 unknown0[0x68];
    unsigned flags68; /* +0x68: bit 0 tested */
};

struct Record00822e90 { /* derived name */
    u8 unknown0[0xc8];
    Current00822e90 *current; /* +0xc8 */
};

struct Game00822e90 { /* derived name */
    u8 unknown0[0x68];
    Record00822e90 *unknown68; /* +0x68 */
};

extern Game00822e90 *D_57c9390;

/* derived names: slot 11 (FUN_00822e90; the classes over it call it with
 * the elapsed time, which it does not read): +0x28c set to 1 and the
 * graph's pool's word at +0x48 reset; then, when the record at +0x68 of
 * 0x57c9390 has a current object with bit 0 of its +0x68 set, every node's
 * and edge's pool made when missing and reset and slot 11 run on the
 * active ones, else every pool there is reset */
void Object016c7948::slot11()
{
    unknown28c = 1;
    if (Object016b9108 *geometry = held290.get())
        static_cast<Object016a76f8 *>(geometry)->resetLayer();
    Record00822e90 *record = D_57c9390->unknown68;
    Current00822e90 *current = record ? record->current : 0;
    if (current && (current->flags68 & 1)) {
        for (unsigned i = 0; i < PathNode.size(); ++i)
            if (Object016aea40 *node = PathNode.at(i).get())
                node->refreshPool();
        for (unsigned i = 0; i < PathEdge.size(); ++i)
            if (Object016aeab0 *edge = PathEdge.at(i).get())
                edge->refreshPool();
    } else {
        for (unsigned i = 0; i < PathNode.size(); ++i)
            if (Object016aea40 *node = PathNode.at(i).get())
                node->resetPool();
        for (unsigned i = 0; i < PathEdge.size(); ++i)
            if (Object016aeab0 *edge = PathEdge.at(i).get())
                edge->resetPool();
    }
}
