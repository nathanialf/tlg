/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"

/* the file statics of func_00b75ee0.cpp: the empty name and the name this
 * message is posted under */
extern Name D_5835620;
extern Name D_583561c;

/* derived names: the message whose vtable is at 0x16ce920 (stored at
 * 0xad7f9c; no row of config/vtables.derived.base.txt yet): a message of
 * three names (Object016a7620's) with an int at +0x18 and a cleared int at
 * +0x1c, 0x20 bytes (`mov edi, 0x20` before operator new). Its destructors
 * are not traced. */
class Object016ce920 : public Object016a7620 /* derived name */
{
  public:
    Object016ce920(const Name &a, const Name &b, const Name &c, int value)
        : Object016a7620(a, b, c), value(value), unknown1c(0)
    {
    }

    virtual ~Object016ce920();

  private:
    int value;     /* +0x18 */
    int unknown1c; /* +0x1c */
};

/* FUN_00ad7ec0: the two objects' names (the empty name for a null object)
 * posted under the file's name with the value, as postMessage does: both
 * objects' names chosen first (the two `cmove` at 0xad7eeb and 0xad7ef6), the
 * names copied next, then the dispatcher read, then the message made and
 * handed on, deleted when no receiver kept it, the copies released last
 * (derived name)
 * NONMATCHING (round 609C): the second and third copies' loads are placed
 * otherwise around the first copy's lock, the table address is in r13 (r12
 * in the base) and the message's vtable 0x16ce920 has no row, so its
 * address is loaded from the GOT. */
void FUN_00ad7ec0(const Object016b9108 *from, const Object016b9108 *to,
                  int value) /* derived name */
{
    const Name &first = from ? from->name : D_5835620;
    const Name &second = to ? to->name : D_5835620;
    Name a(D_583561c);
    Name b(first);
    Name c(second);
    Dispatcher00c644d0 *dispatcher = D_5938c40->links;
    Object016ce920 *message = new Object016ce920(a, b, c, value);
    FUN_00c644d0(dispatcher, message);
    if (message->references == 0 || message->references == RELEASED)
        delete message;
}
