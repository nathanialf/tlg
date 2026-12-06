/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7108.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_shared.h"

/* derived name: a shared object's reference dropped and the pointer
 * cleared, nothing done for a null one (`test rdi, rdi; je` around the
 * release, then the pointer's `mov qword [rbx+off], 0`) */
static inline void dropShared(Shared00901550 *&shared)
{
    if (shared) {
        shared->release();
        shared = 0;
    }
}

Object016b7108::~Object016b7108()
{
    unknown38 = 0;
    unknown40 = 0;
    dropShared(shared28);
    dropShared(shared30);
    dropShared(shared20);
}

Object016b7840::~Object016b7840()
{
    unknown28 = 0;
    dropShared(shared48);
    dropShared(shared50);
    dropShared(shared40);
}

/* derived names: the class whose vtable is at 0x16b7690
 * (config/vtables.derived.base.txt), over Object016b7840 with one more
 * shared object at +0x60. Its complete destructor (0xbc3910; the deleting
 * one 0xbc3a10) drops it, then the base's destructor is inlined.
 * NONMATCHING (0xbc3a10): the base inlines the 245-byte complete destructor
 * into the deleting one; the build calls it. */
class Object016b7690 : public Object016b7840 /* derived name */
{
  public:
    virtual ~Object016b7690();

  private:
    Shared00901550 *shared60; /* +0x60 */
};

Object016b7690::~Object016b7690()
{
    dropShared(shared60);
}
