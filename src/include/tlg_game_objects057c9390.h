/* src/include/tlg_game_objects057c9390.h: the record at +0x18 of the game
 * record at 0x57c9390 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECTS057C9390_H
#define TLG_GAME_OBJECTS057C9390_H

#include "tlg_sce_kernel.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

class Object016b0b80;

/* derived names: the lock of the record's list at +0xb0: its mutex and a
 * word set while it is held (as leaf_00cb5f90.cpp's) */
struct Lock00911230 { /* derived name */

    void lock() /* derived name */
    {
        scePthreadMutexLock(&mutex);
        busy = 1;
    }

    void unlock() /* derived name */
    {
        busy = 0;
        scePthreadMutexUnlock(&mutex);
    }

    pthread_mutex_t mutex; /* +0x0 */
    int busy;              /* +0x8 */
};

/* derived names: the record: the objects of Object016b0b80's class at +0x98
 * (whose destructor takes its own out), a list of counted references at
 * +0xb0 (FUN_00911230 adds to it, FUN_00482180 hands it its objects) and
 * that list's lock at +0x118 */
struct Objects057c9390 { /* derived name */
    u8 unknown0[0x98];
    Array05943280<Object016b0b80 *> objects98;            /* +0x98 */
    Array05943280<Ref00503fb0<Object016b9108>> objectsb0; /* +0xb0 */
    u8 unknownc8[0x50];
    Lock00911230 *lock118; /* +0x118 */
};

static_assert(__builtin_offsetof(Objects057c9390, objectsb0) == 0xb0, "the field's offset");
static_assert(__builtin_offsetof(Objects057c9390, lock118) == 0x118, "the field's offset");

struct Game057c9390_18 { /* derived name */
    u8 unknown0[0x18];
    Objects057c9390 *unknown18; /* +0x18 */
};

extern Game057c9390_18 *D_57c9390;

#endif
