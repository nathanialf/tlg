/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc6c0.h"

/* derived names: the session an entry of the table holds: the pointer at
 * +0x10 handed to FUN_00951740, which releases it, and cleared with the 8
 * bytes after it (leaf_009530f0.cpp's Session009530f0) */
struct Object00951740; /* derived name */

void FUN_00951740(Object00951740 *object); /* derived name */

struct Session00953730 : Counted00c14bc0 /* derived name */
{
    void close() /* derived name */
    {
        if (unknown10) {
            FUN_00951740(unknown10);
            unknown10 = 0;
            unknown18 = 0;
        }
    }

    Object00951740 *unknown10; /* +0x10 */
    u64 unknown18;             /* +0x18 */
};

/* derived names: an entry of the table: two keys, the session, the next
 * entry of its bucket */
struct SessionEntry00953730 {   /* derived name */
    const void *key0;           /* +0x0 */
    const void *key8;           /* +0x8 */
    Session00953730 *session;   /* +0x10 */
    SessionEntry00953730 *next; /* +0x18 */
};

/* derived names: the table at +0x20 of Object016cc6c0: 1024 buckets from
 * +0x38, picked by the low 10 bits of the first key's address */
struct Sessions00953730 : Object016b9108 { /* derived name */

    SessionEntry00953730 *find(const void *key0, const void *key8) const /* derived name */
    {
        for (SessionEntry00953730 *entry = buckets[reinterpret_cast<u64>(key0) & 0x3ff]; entry;
             entry = entry->next)
            if (entry->key0 == key0 && entry->key8 == key8)
                return entry;
        return 0;
    }

    u8 unknown24[0x14];
    SessionEntry00953730 *buckets[1024]; /* +0x38 */
};

/* derived names: slot 6 of the vtable at 0x16c7ae8 (and of the twelve
 * other classes' vtables that hold it), the second of RefHolder013974c0's
 * functions: this object's session in the table at +0x20 closed, then the
 * reference at +0x30 emptied */
void Object016c7ae8::slot1()
{
    const Sessions00953730 *sessions = static_cast<Sessions00953730 *>(unknown20.get());
    if (SessionEntry00953730 *entry = sessions->find(this, this))
        entry->session->close();
    held.set(0);
}
