/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7108.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_shared.h"

Object016b7108::~Object016b7108()
{
    unknown38 = 0;
    unknown40 = 0;
    releaseAndClear(shaderResourceView);
    releaseAndClear(unorderedAccessView);
    releaseAndClear(shared20);
}

Object016b7840::~Object016b7840()
{
    unknown28 = 0;
    releaseAndClear(shared48);
    releaseAndClear(shared50);
    releaseAndClear(shared40);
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
    JsUnknown *shared60; /* +0x60 */
};

Object016b7690::~Object016b7690()
{
    releaseAndClear(shared60);
}
