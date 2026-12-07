/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0408.h"

/* the destructor is the class's key function: this file emits the vtable
 * and the deleting destructor FUN_008e4580 */
Object016b0408::~Object016b0408()
{
    pool.shutdown();
}

/* the constructor (0x8e3e00, C1; called by the creator FUN_008e3ca0): the
 * base built from the name, the vptr, the pool empty, the arrays empty;
 * then the body: the words from +0x30 cleared, each array made four
 * elements long and every word of the four cleared, the first three arrays
 * element by element (the two element arrays word by word in turn, then
 * the third's), the fourth after them */
Object016b0408::Object016b0408(const Name &name) : Object016b9108(name)
{
    rigidBodyA = 0;
    rigidBodyB = 0;
    attributeA = 0;
    attributeB = 0;
    isNewManifold = 0;
    numContacts = 0;
    contactPoints.resize(4);
    contactNormals.resize(4);
    overlap.resize(4);
    impulses.resize(4);
    for (unsigned i = 0; i < 4; ++i) {
        contactPoints[i].x = 0;
        contactNormals[i].x = 0;
        contactPoints[i].y = 0;
        contactNormals[i].y = 0;
        contactPoints[i].z = 0;
        contactNormals[i].z = 0;
        overlap[i] = 0;
    }
    for (unsigned i = 0; i < 4; ++i)
        impulses[i] = 0;
}
