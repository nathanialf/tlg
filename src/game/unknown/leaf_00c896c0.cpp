/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_libc.h"

/* derived names: a message of the log below, 0x104 bytes: the text (0xff
 * characters copied, `mov edx, 0xff` before strncpy) and a value */
struct LogMessage00c896c0 { /* derived name */
    char text[0x100];
    int value; /* +0x100 */
};

/* derived names: the object at +0x40 of the one at 0x5938c40 (FUN_013a3080
 * reads it at 0x13a354a, FUN_00c4fdb0 at 0xc515bb): a ring of sixteen
 * messages from +0x38, the counts read and written at +0x1078 and +0x107c,
 * its lock at +0x1080; the fields before the ring are not traced */
struct Log00c896c0 {                        /* derived name */
    void post(const char *text, int value); /* derived name */

    u8 unknown0[0x38];
    LogMessage00c896c0 messages[16]; /* +0x38 */
    /* +0x1078 and +0x107c: volatile, as the program treats them: the reader
     * FUN_00c36a80 drains the ring under the same lock (`lock cmpxchg` at
     * 0xc37101, released at 0xc3714f) one message at a time, each count read
     * again and the read one raised in memory on every pass (`inc dword
     * [rdx+0x1078]; mov eax, [rdx+0x1078]; cmp eax, [rdx+0x107c]` at
     * 0xc37120), and the post below reads the written count again after its
     * test (0xc897ce, 0xc897e1) */
    volatile int read;
    volatile int written; /* +0x107c: volatile for the same reason (0xc37120) */
    Lock059458a4 lock;    /* +0x1080 */
};

/* FUN_00c896c0: a message posted under the lock when the ring has room
 * (fewer than sixteen written and not read), copied into the next slot;
 * else dropped. Called with -5 by FUN_00c4fdb0 and with 0 by
 * FUN_013a3080. */
// NONMATCHING: single-unit, 90/93, 391 bytes for 391 (round 1830D, three compiles): left the schedule of
// the value's store: the base stores it right after strncpy (`mov [rbp-0x38], ebx` at 0xc896f8),
// before the lock's constants (`mov r13d, 1; xor eax, eax`); the build after them, before the exchange
void Log00c896c0::post(const char *text, int value)
{
    LogMessage00c896c0 message;
    strncpy(message.text, text, sizeof message.text - 1);
    message.value = value;
    lock.lock();
    if (written - read < 16)
        messages[written++ & 15] = message;
    lock.unlock();
}
