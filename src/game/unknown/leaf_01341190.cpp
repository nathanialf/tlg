/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7cb8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_types.h"

/* derived names: a message of the queue at 0x5827650 (over the three-name
 * message, its first name at +0xc): an argument at +0x20, a key at +0x28
 * and three ints from +0x2c, each handed to the key's handler by address
 * (`lea rdx, [rsi+0x2c]; lea rcx, [rsi+0x30]; lea r8, [rsi+0x34]` at
 * 0x134125a). Its maker is not traced. */
class Message01341190 : public Object016a7620 /* derived name */
{
  public:
    u8 unknown18[0x8];
    void *argument; /* +0x20 */
    u32 key;        /* +0x28 */
    int unknown2c;  /* +0x2c */
    int unknown30;  /* +0x30 */
    int unknown34;  /* +0x34 */
};

/* derived names: a handler of a key in the table at +0x870 of the object
 * 0x59396d0 points at (16 buckets by the key's low four bits): the key, the
 * function, the next handler of the bucket */
struct Handler01341190 { /* derived name */
    u32 key;             /* +0x0 */
    void (*function)(void *argument, Message01341190 *message, int *a, int *b, int *c); /* +0x8 */
    Handler01341190 *next;                                                              /* +0x10 */
};

struct Handlers059396d0 { /* derived name: the object 0x59396d0 points at, seen from here */

    /* the handler of a key, null for none */
    Handler01341190 *find(u32 key) const /* derived name */
    {
        for (Handler01341190 *handler = handlers[key & 0xf]; handler; handler = handler->next)
            if (handler->key == key)
                return handler;
        return 0;
    }

    u8 unknown0[0x870];
    Handler01341190 *handlers[16]; /* +0x870 */
};

extern Handlers059396d0 *D_59396d0;

/* derived names: the object at +0x40 of the record 0x5938c40 points at
 * (the script functions' registry): its recursive lock at +0x8 */
struct Functions05938c40 { /* derived name */
    u8 unknown0[0x8];
    RecursiveLock05945a38 lock; /* +0x8 */
};

/* derived names: the record the pointer at 0x5938c40 holds, seen from here */
struct Object05938c40 {
    u8 unknown0[0x40];
    Functions05938c40 *functions; /* +0x40 */
    u8 unknown48[0x14c];
    int unknown194; /* +0x194 */
    u8 unknown198[0x4];
    int unknown19c; /* +0x19c */
};

extern Object05938c40 *D_5938c40;

/* derived name: the queue of messages (func_00a2f210.cpp) */
extern AtomicRef0045c470<Object016b9108> D_5827650;

extern Name D_59396fc; /* func_00c64800.cpp */

/* derived names: a script call's argument, 16 bytes: a 32-bit type code and
 * its value at +0x8 (the stores at rbp-0x40 and rbp-0x38) */
struct ScriptArgument00a2efa0 {
    void set(int type_, int value_) /* derived name */
    {
        type = type_;
        value = value_;
    }

    int type;
    u8 unknown4[4];
    int value;
    u8 unknownc[4];
};

/* calls the script function its name gives with count arguments, its int
 * result through the last pointer; nonzero on success */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

/* derived names: under the registry's lock, every message the queue gives
 * up whose first name is the one at 0x59396fc handed to its key's handler;
 * then the script function "behindPhysicsTick" with the record's ints at
 * +0x19c and +0x194 (type 4) */
void FUN_01341190() /* derived name */
{
    if (D_5827650.get()) {
        D_5938c40->functions->lock.lock();
        Ref00503fb0<Object016b9108> item;
        while (FUN_0134d990(D_5827650.get(), &item)) {
            Message01341190 *message =
                static_cast<Message01341190 *>(static_cast<Counted00c14bc0 *>(item.get()));
            if (message->first() == D_59396fc) {
                Handler01341190 *handler = D_59396d0->find(message->key);
                if (handler && handler->function)
                    handler->function(message->argument, message, &message->unknown2c,
                                      &message->unknown30, &message->unknown34);
            }
        }
        D_5938c40->functions->lock.unlock();
    }
    ScriptArgument00a2efa0 arguments[2];
    arguments[0].set(4, D_5938c40->unknown19c);
    arguments[1].set(4, D_5938c40->unknown194);
    FUN_00a2efa0("behindPhysicsTick", 2, arguments, 0);
}
