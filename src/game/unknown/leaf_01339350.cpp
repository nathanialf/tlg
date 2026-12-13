/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the objects the manager below hands its time each tick:
 * components (Object01343880, the node that holds one at +0x28), slot 13
 * taking the time (`call [rax+0x68]` with xmm0 at 0x1339512); slots 9 to
 * 12 not traced */
class Proxy01339350 : public Object01343880 /* derived name */
{
  public:
    virtual void slot9();            /* derived name; not traced */
    virtual void slot10();           /* derived name; not traced */
    virtual void slot11();           /* derived name; not traced */
    virtual void slot12();           /* derived name; not traced */
    virtual void slot13(float time); /* derived name */
};

/* derived names: the object at +0x98 of the one at 0x57c9390, as far as
 * FUN_01339350 reads it: a time at +0x24, a lock at +0x38, the proxies at
 * +0x70 and a delay in milliseconds at +0x140 */
struct Manager01339350 { /* derived name */
    u8 unknown0[0x24];
    float time24; /* +0x24 */
    u8 unknown28[0x10];
    Lock059458a4 lock; /* +0x38 */
    u8 unknown3c[0x34];
    Array05943280<Proxy01339350 *> proxies70; /* +0x70 */
    u8 unknown88[0xb8];
    unsigned delay140; /* +0x140: milliseconds */
};

struct Game057c9390_98 { /* derived name */
    u8 unknown0[0x98];
    Manager01339350 *manager98; /* +0x98 */
};

extern Game057c9390_98 *D_57c9390;

/* slot 5 (FUN_01339350): under the manager's lock, the delay slept when it
 * is set, then the time handed to each proxy whose node has bit 0 of its
 * +0x24 set; the time read before the sleep (0x1339444) */
void Object016c6610::slot5()
{
    Manager01339350 *manager = D_57c9390->manager98;
    manager->lock.lock();
    const unsigned delay = manager->delay140;
    const float time = manager->time24;
    if (delay != 0)
        sleepMicroseconds(delay * 1000);
    for (unsigned i = 0; i < manager->proxies70.size(); ++i) {
        Proxy01339350 *proxy = manager->proxies70.at(i);
        Object016b85e0 *node = static_cast<Object016b85e0 *>(proxy->unknown28);
        if (node && (node->unknown24 & 1))
            proxy->slot13(time);
    }
    manager->lock.unlock();
}
