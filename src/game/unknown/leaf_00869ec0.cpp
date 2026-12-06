/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016cc130.h"

/* derived names: the argument of slot 5 of Object016cc130's family: its
 * first quad handed on to the children (FUN_00869ec0). */
struct Argument016cc130 { /* derived name */
    u64 unknown0;         /* +0x0 */
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0x1a8];
    int unknown1a8; /* +0x1a8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: the objects Object016cc130 holds counted references to,
 * seen from FUN_00869ec0: slot 5 takes an int and a quad, the int at
 * +0x48 is read after it. */
class Child00869ec0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(int value, u64 argument); /* derived name */

    u8 unknown24[0x24];
    int unknown48; /* +0x48 */
};

/* derived names: the class whose vtable is at 0x16af078
 * (config/vtables.derived.base.txt, stored by FUN_0085e360, FUN_0085e950
 * and its complete destructor FUN_01370f10): an Object016cc130 with a
 * locked array of counted references at +0x58 (its destructor runs
 * FUN_0134f620 on it), each an Object016cc130. */
class Object016af078 : public Object016cc130 /* derived name */
{
  public:
    virtual ~Object016af078();
    virtual int slot5(Argument016cc130 *argument);

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> children58; /* +0x58 */
};

/* slot 5: for each child, its children's slot 5 run with the int at +0x1a8
 * of the object at 0x5938c40 and the argument's first quad, noting whether
 * any of them is on (the int at +0x48) and whether any is off; a child
 * none of whose children is on, or whose children are mixed while its bit 1
 * is set, gives 0; otherwise 1 when its bit 0 is set, else its own slot 5.
 * The results ORed. */
int Object016af078::slot5(Argument016cc130 *argument)
{
    int result = 0;
    const unsigned count = children58.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016cc130 *child = static_cast<Object016cc130 *>(children58.at(i).get());
        Array01343a80<Ref00503fb0<Object016b9108>> &references = child->references();
        const unsigned number = references.size();
        int on = 0;
        int off = 0;
        for (unsigned j = 0; j < number; ++j) {
            static_cast<Child00869ec0 *>(references.at(j).get())
                ->slot5(D_5938c40->unknown1a8, argument->unknown0);
            if (static_cast<Child00869ec0 *>(references.at(j).get())->unknown48)
                on = 1;
            else
                off = 1;
        }
        const int flags = child->flags();
        int value = 0;
        if (number == 0 || (on && !(off && (flags & 2))))
            value = (flags & 1) ? 1 : child->slot5(argument);
        result |= value;
    }
    return result;
}
