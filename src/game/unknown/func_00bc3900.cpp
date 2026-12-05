/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016b7670.h"

/* derived names: FUN_00bc3900 is this file's static initializer. Its one
 * object is the lock the file's functions take and give with `lock cmpxchg`
 * (0xbc365d, 0xbc3702, 0xbc374e, 0xbc37b9, 0xbc3861, 0xbc38a9): the engine's
 * spin lock (tlg_game_creation.h), whose constructor clears the word, a
 * store the optimizer keeps because the word is volatile (other threads
 * change it). It guards the list of every Object016b7670, whose head is the
 * pointer at 0x58b6230. */
Lock059458a4 D_58b6238;

/* derived name: the first entry of the list, or null */
static Object016b7670 *D_58b6230;

/* derived name: the constructor: the int at +0x8 set to 1, then the object
 * entered at the head of the list under its lock */
// NONMATCHING: the lock's wait loop: the base's `pushfq; pop rax; push rax; popfq` after the exchange (docs/DECISIONS.md D88); the rest equal
Object016b7670::Object016b7670() : unknown8(1)
{
    D_58b6238.lock();
    if (D_58b6230)
        D_58b6230->link10 = &next18;
    next18 = D_58b6230;
    link10 = &D_58b6230;
    D_58b6230 = this;
    D_58b6238.unlock();
}

/* derived name: the complete destructor: the object taken out of the list
 * under its lock (FUN_00bc38e0, slot 1, is the deleting one) */
// NONMATCHING: the lock's wait loop: the base's `pushfq; pop rax; push rax; popfq` after the exchange (docs/DECISIONS.md D88); the rest equal
Object016b7670::~Object016b7670()
{
    D_58b6238.lock();
    if (next18)
        next18->link10 = link10;
    if (link10)
        *link10 = next18;
    link10 = 0;
    next18 = 0;
    D_58b6238.unlock();
}
