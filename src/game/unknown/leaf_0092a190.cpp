/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016c79e0.h"

/* derived names: the key of an entry of the registry below, a name's index
 * held without a reference of its own (the entry's removal releases none) */
struct NameIndex0092a190 { /* derived name */
    unsigned index;        /* +0x0 */
};

/* derived names: an entry of the registry's table of 1024 buckets: the
 * hash, the name's index, the list of the nodes of that name (deleted with
 * the entry), the next entry */
struct Entry0092a190 { /* derived name */

    ~Entry0092a190()
    {
        delete nodes;
    }

    u32 hash;                               /* +0x0 */
    NameIndex0092a190 name;                 /* +0x4 */
    Array05943280<Object016c79e0 *> *nodes; /* +0x8 */
    Entry0092a190 *next;                    /* +0x10 */
};

/* derived names: the object at +0xa8 of the one the pointer at 0x57c9390
 * holds: the nodes of Object016c79e0 by the name at their +0x270 in a table
 * at +0x90 (FUN_009481a0 and FUN_009483a0 take the node; the rest is not
 * traced) */
struct Member057c9390_a8 { /* derived name */
    u8 unknown0[0x90];
    NameTable<Entry0092a190, 1024> nodes; /* +0x90 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0xa8];
    Member057c9390_a8 *unknowna8;
};

extern Object057c9390 *D_57c9390;

/* derived name: the complete destructor: the value at +0x284 cleared, the
 * node taken out of the registry's list of its name (the list's entry
 * removed with it once empty), then the members released, last first, and
 * Object016b85e0's destructor (`jmp 0xc55550`). FUN_0092ac10 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016c79e0::~Object016c79e0()
{
    unknown284 = 0;
    if (Member057c9390_a8 *registry = D_57c9390->unknowna8) {
        const unsigned key = name270.index;
        if (Entry0092a190 *entry = registry->nodes.find(key)) {
            Array05943280<Object016c79e0 *> *nodes = entry->nodes;
            const int index = nodes->indexOf(this);
            if (index >= 0) {
                nodes->removeAt(index);
                if (nodes->size() == 0)
                    registry->nodes.remove(key);
            }
        }
    }
}
