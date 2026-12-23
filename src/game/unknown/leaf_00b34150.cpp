/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"

/* The constructor: the members in order (the lock's byte cleared, the record
 * pointer cleared, the names, the context and its pointer), the settings'
 * defaults, the three counts and the half extents, then the record and the nine
 * objects made through the hook, the state at +0xe0 reset and the lock made,
 * unnamed. */
Object016b5608::Object016b5608() : table(0), contextUsed(&context)
{
    settings.reset();
    unknownc8 = 128;
    unknowncc = 1024;
    unknownd0 = 128;
    halfExtents[0] = 2000.0f;
    halfExtents[1] = 1000.0f;
    halfExtents[2] = 2000.0f;
    table = Table016b5608::create();
    for (int i = 0; i < 9; ++i)
        objects[i] = Object009066d0::create();
    unknowne0 = 0;
    unknowne4 = -1;
    unknowne8 = 0;
    unknownec = false;
    lock.create("");
}

Object016b5608::~Object016b5608()
{
    FUN_00b342b0();
}

void FUN_009066d0(Object009066d0 *object); /* derived name */

/* derived name: the objects and the table given back (the release guard,
 * leaf_00b25420.cpp's, is in line at the link) */
void Object016b5608::FUN_00b342b0()
{
    for (int i = 0; i < 9; ++i) {
        if (objects[i]) {
            FUN_009066d0(objects[i]);
            objects[i] = 0;
        }
    }
    if (Table016b5608 *released = table) {
        for (int i = 0; i < released->capacity; ++i) {
            if (released->entries[i].flags & 1) {
                releaseNavigationBlock(released->entries[i].block);
                released->entries[i].block = 0;
                released->entries[i].unknown58 = 0;
            }
        }
        releaseNavigationBlock(released->unknown40);
        releaseNavigationBlock(released->entries);
        D_17ac730(released);
        table = 0;
    }
}
