/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16a8e80 (stored by FUN_0039a4e0 at +0x30 of FUN_00d680b0's job, with
 * the job's function FUN_003a71e0): slot 0 the complete destructor, slot 1
 * the deleting one (operator delete of the object). The job stores a
 * word at +0x8, the condor at +0x10 and the path generator's member function
 * at +0x18 (0x39d484 to 0x39d4b6). FUN_0039a4e0 hands the same condor to
 * Object016a8e30::fitPath (0x39ac6b) and calls the three member functions
 * itself when it does not split the work (0x39d432, 0x39d43d, 0x39d448) */
class Object003a72d0 /* derived name */
{
  public:
    virtual ~Object003a72d0();

    static void run(Object003a72d0 *task); /* derived name */

  private:
    u64 unknown8;
    Object016a8430 *condor;                                 /* +0x10 */
    void (Holder00301740::*method)(Object016a8430 *condor); /* +0x18 */
};

Object003a72d0::~Object003a72d0() {}

/* derived name: FUN_003a71e0, the job's function: a member function of the
 * condor's path generator run with the condor, the generator held by a copy
 * of its reference meanwhile: the copied pointer is tested again behind the
 * call (0x3a722a) though the virtual way read through it (0x3a7219). The
 * member function is read before the count is raised (0x3a71eb), the condor
 * again for the call (0x3a7221) */
void Object003a72d0::run(Object003a72d0 *task)
{
    void (Holder00301740::*method)(Object016a8430 *condor) = task->method;
    Ref00503fb0<Holder00301740> generator(task->condor->CondorPathGen);
    (generator.get()->*method)(task->condor);
}
