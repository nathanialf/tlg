/* src/include/tlg_game_object013bb3f0.h: a count waited on under a mutex
 * (FUN_013baf50 waits for it to reach zero, FUN_013bb3f0 takes one off).
 * The including unit defines RENDER_UTIL_DIR (tlg_game_render_mutex.h).
 * derived names throughout. */
#ifndef TLG_GAME_OBJECT013BB3F0_H
#define TLG_GAME_OBJECT013BB3F0_H

#include "tlg_types.h"

#include "tlg_game_render_mutex.h"

/* derived names: a condition variable with its mutex, given back together,
 * the condition variable first (0xd688e7, 0xd68984); the members' own
 * destructors ask again after it (0xd68a1e). One address of the condition
 * variable serves its two calls (made at 0xd688eb, handed on at 0xd688f5
 * and 0xd68a28), and it is not the one FUN_013baf50 is handed (0xd688de).
 * Inferred: that the pair is a class of its own, held by the count's as its
 * first member; as a base class it gives the same bytes at 0xd687e0. The
 * pair has no vtable: +0x0 is what scePthreadCondInit is handed (0xd685c0). */
struct ConditionMutex013bb3f0 { /* derived name */

    ~ConditionMutex013bb3f0()
    {
        conditionVariable.Destory();
        mutex.Destory();
    }

    ConditionVariable conditionVariable; /* +0x0 */
    Mutex mutex;                         /* +0x10 */
};

struct Object013bb3f0 { /* derived name */

    Object013bb3f0() : count(0) {}

    /* both made under the one name (0xd685c4 and 0xd68711 pass the same
     * string) */
    void create() /* derived name */
    {
        condition.conditionVariable.Create("JobBarrierCond");
        condition.mutex.Create("JobBarrierCond");
    }

    ConditionMutex013bb3f0 condition; /* +0x0 */
    /* +0x20: taken down atomically by other threads; volatile: the
     * destructor of Object016c81c0 spins on it (0xd687e0) */
    volatile int count;
};

void FUN_013baf50(Object013bb3f0 *self); /* derived name */
void FUN_013bb3f0(Object013bb3f0 *self); /* derived name */

#endif
