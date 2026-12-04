/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_003a71e0: the base keeps one call through a phi of the function pointer (`test cl, 1; je` past the vtable load, then `call rcx`); the build duplicates the call into the virtual arm (`call [rcx+rdx-1]`) and the release after it. */
#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: the counted object at +0x6d0 of the context a task hands
 * its member function; the member's class (FUN_0039d7e0's, FUN_003a7f50's
 * and FUN_003a8a90's this, which FUN_0039a4e0 calls directly when it does
 * not split the work) is not traced past its count */
class Target003a71e0 : public Counted00c14bc0 /* derived name */
{
};

/* derived names: FUN_0039a4e0's second argument, which the member functions
 * take; its object at +0x6d0 is the one they run on */
struct Context003a71e0 { /* derived name */
    u8 unknown0[0x6d0];
    Target003a71e0 *target; /* +0x6d0 */
};

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16a8e80 (stored by FUN_0039a4e0 at +0x30 of FUN_00d680b0's job, with
 * the job's function FUN_003a71e0): slot 0 the complete destructor, slot 1
 * the deleting one (operator delete of the object). The job stores a
 * word at +0x8, the context at +0x10 and the member function at +0x18
 * (0x39d484 to 0x39d4b6). */
class Object003a72d0 /* derived name */
{
  public:
    virtual ~Object003a72d0();

    static void run(Object003a72d0 *task); /* derived name */

  private:
    u64 unknown8;
    Context003a71e0 *context;                                 /* +0x10 */
    void (Target003a71e0::*method)(Context003a71e0 *context); /* +0x18 */
};

Object003a72d0::~Object003a72d0() {}

/* derived name: FUN_003a71e0, the job's function: the context's object held
 * by a counted reference while the member function runs on it with the
 * context; the member function read first (0x3a71eb, before the count is
 * raised), the context read again for the call */
void Object003a72d0::run(Object003a72d0 *task)
{
    void (Target003a71e0::*method)(Context003a71e0 *context) = task->method;
    Ref00503fb0<Target003a71e0> target(task->context->target);
    (target.get()->*method)(task->context);
}
